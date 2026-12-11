#include "net/Socket.hpp"

#include "core/Log.hpp"
#include <cerrno>
#include <cstring>
#include <string>

#ifdef _WIN32

#include <sys/select.h>
#include <unistd.h>

#endif

namespace dns::net
{

    namespace
    {

#ifdef _WIN32

        constexpr int kSendFlags = 0;
        void closeHandle(SocketHandle handle)
        {
            ::closesocket(handle);
        };

#else
        constexpr int kSendFlags = MSG_NOSIGNAL;
        void closeHandle(SocketHandle handle)
        {
            ::close(handle);
        }

#endif

        const sockaddr *asSocketaddr(const Endpoint &endpoint)
        {
            return reinterpret_cast<const sockaddr *>(&endpoint.addr);
        }

        void allowDupStack(const Socket &socket)
        {
            int off = 0;
            ::setsockopt(socket.handle(), IPPROTO_IPV6, IPV6_V6ONLY,
                         reinterpret_cast<const char *>(&off), sizeof(off));
        }

    }

    NetworkInit::NetworkInit()
    {
#ifdef _WIN32
        WSDATA wsaData{};
        ok_ = (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0);
        if (!ok_)
        {
            logError("WSAStartup failed.");
        }
#else
        ok_ = true;
#endif
    }

    NetworkInit::~NetworkInit()
    {
#ifdef _WIN32
        if (!ok_)
        {
            return;
        }
        WSACleanup();
#endif
    }

    Socket::Socket(Socket &&other) noexcept : handle_(other.handle_)
    {
        other.handle_ = kInvalidSocket;
    }

    Socket &Socket::operator=(Socket &&other) noexcept
    {
        if (this != &other)
        {
            close();
            handle_ = other.handle_;
            other.handle_ = kInvalidSocket;
        }

        return *this;
    }

    void Socket::close()
    {
        if (!valid())
        {
            return;
        }
        closeHandle(handle_);
        handle_ = kInvalidSocket;
    }

    std::string lastErrorString()
    {
#ifdef _WIN32
        return "WSA error" + std::to_string(WSAGetLastError());
#else
        int code = errno;
        return std::string("errno") + std::to_string(code) + " (" + std::strerror(code) + ")";
#endif
    }

    bool parseIPv4(const std::string &text, uint8_t out[4])
    {
        in_addr ip{};
        if (inet_pton(AF_INET, text.c_str(), &ip) != 1)
        {
            return false;
        }
        std::memcpy(out, &ip, 4);
        return true;
    }

    bool parseIPv6(const std::string &text, uint8_t out[16])
    {
        in_addr ip{};
        if (inet_pton(AF_INET6, text.c_str(), &ip) != 1)
        {
            return false;
        }
        std::memcpy(out, &ip, 16);
        return true;
    }

    std::string ipv4ToString(const uint8_t bytes[4])
    {
        char buffer[INET_ADDRSTRLEN] = {};
        inet_ntop(AF_INET, bytes, buffer, sizeof(buffer));
        return buffer;
    }

    std::string ipv6ToString(const uint8_t bytes[16])
    {
        char buffer[INET6_ADDRSTRLEN] = {};
        inet_ntop(AF_INET6, bytes, buffer, sizeof(buffer));
        return buffer;
    }

    bool makeEndpoint(const std::string &ip, uint16_t port, Endpoint &out)
    {
        out = Endpoint{};

        sockaddr_in v4{};
        if (inet_pton(AF_INET, ip.c_str(), &v4.sin_addr) == 1)
        {
            v4.sin_family = AF_INET;
            v4.sin_port = htons(port);
            std::memcpy(&out.addr, &v4, sizeof(v4));
            out.length = static_cast<socklen_t>(sizeof(v4));
            return true;
        }

        sockaddr_in6 v6 = {};
        if (inet_pton(AF_INET6, ip.c_str(), &v6.sin6_addr) == 1)
        {
            v6.sin6_family = AF_INET6;
            v6.sin6_port = htons(port);
            std::memcpy(&out.addr, &v6, sizeof(v6));
            out.length = static_cast<socklen_t>(sizeof(v6));
            return true;
        }

        return false;
    }

    std::string endpointToString(const Endpoint& endpoint)
    {
        char buffer[INET6_ADDRSTRLEN] = {};
        if(endpoint.addr.ss_family  == AF_INET)
        {
            const auto* v4 = reinterpret_cast<const sockaddr_in*>(&endpoint.addr);
            inet_ntop(AF_INET, &v4->sin_addr, buffer, sizeof(buffer));
            return std::string(buffer) + ":" + std::to_string(ntohs(v4->sin_port));
        }
        if(endpoint.addr.ss_family == AF_INET6)
        {
            const auto* v6 = reinterpret_cast<const sockaddr_in6*>(&endpoint.addr);
            inet_ntop(AF_INET6, &v6->sin6_addr, buffer, sizeof(buffer));
            return "[" + std::string(buffer) + "]: " + std::to_string(ntohs(v6->sin6_port));
        }
        return "unknown";
    }

    bool isLoopback(const Endpoint& endpoint)
    {
        if(endpoint.addr.ss_family == AF_INET)
        {
            const auto* v4 = reinterpret_cast<const sockaddr_in*>(&endpoint.addr);
            const auto* bytes = reinterpret_cast<const uint8_t*>(&v4->sin_addr);
            return bytes[0] == 127;
        }
        if(endpoint.addr.ss_family == AF_INET6)
        {
            const auto* v6 =  reinterpret_cast<const sockaddr_in6*>(&endpoint.addr);
            const auto* bytes = reinterpret_cast<const uint8_t*>(&v6->sin6_addr);
            static const uint8_t loopback[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
            static const uint8_t mappedPrefix[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF};
            if(std::memcmp(bytes, loopback, 16) == 0)
            {
                return true;
            }
            return std::memcmp(bytes, mappedPrefix, 12) == 0 && bytes[12] ==127;
        }
        return false;
    }

    Socket opneUdpSocket(const  Endpoint& bindTo)
    {
        Socket socket(::socket(bindTo.addr.ss_family, SOCK_DGRAM, IPPROTO_UDP));
        if(!socket.valid())
        {
            logError("socket{UDP} "+ lastErrorString());
            return Socket{};
        }
        if(bindTo.addr.ss_family == AF_INET6)
        {
            allowDupStack(socket);
        }
        if(::bind(socket.handle(), asSocketaddr(bindTo), bindTo.length) != 0)
        {
            logError("bind(UP " + endpointToString(bindTo) + ") failed: " + lastErrorString());
            return Socket{};
        }
        if(::listen(socket.handle(), SOMAXCONN) != 0)
        {
            logError("listen() failed: " + lastErrorString());
            return  Socket{};
        }
        return socket;
    }

    Socket acceptConnection(const Socket& listener, Endpoint& peer)
    {
        peer = Endpoint{};
        socklen_t length = static_cast<socklen_t>(sizeof(peer.addr));
        SocketHandle handle = ::accept(listener.handle(), reinterpret_cast<sockaddr*>(&peer.addr),
                                        &length);
        if(handle == kInvalidSocket)
        {
            logWarning("accept() failedL " + lastErrorString());
            return Socket{};
        }
        peer.length = length;
        return Socket(handle);
    }

    Socket connectTcp(const Endpoint& server)
    {
        Socket socket(::socket(server.addr.ss_family, SOCK_STREAM, IPPROTO_TCP));
        if(!socket.valid())
        {
            logError("socket(TCP) failed: " +  lastErrorString());
            return Socket{};
        }
        if(::connect(socket.handle(), asSocketaddr(server), server.length) != 0)
        {
            logError("connect( " + endpointToString(server) + ") failed: " + lastErrorString()) ;
            return Socket{};
        }
        return socket;
    }

    uint16_t localPort(const Socket& socket)
    {
        Endpoint local;
        socklen_t length = static_cast<socklen_t>(sizeof(local.addr));
        if(::getsockname(socket.handle(), reinterpret_cast<sockaddr*>(&local.addr), &length) != 0)
        {
            return 0;
        }
        if(local.addr.ss_family != AF_INET)
        {
            return ntohs(reinterpret_cast<const sockaddr_in*>(&local.addr)->sin_port);
        }

        return ntohs(reinterpret_cast<const sockaddr_in6*>(&local.addr)->sin6_port);
    }

    int  receiveFrom(const Socket& socket, uint8_t* buffer, std::size_t capacity,  Endpoint& from)
    {
        from = Endpoint {};
        socklen_t length = static_cast<socklen_t>(sizeof(&from.addr));
        #ifdef _WIN32

        int received = ::recvfrom(socket.handle(),
                                    reinterpret_cast<char*>(buffer),
                                    static_cast<int>(capacity), 0,
                                    reinterpret_cast<sockaddr*>(&from.addr), &length);

        #else
        int received = ::recvfrom(socket.handle(), buffer, capacity, 0,
                            reinterpret_cast<sockaddr*>(&from.addr), &length);
        #endif
        if(received < 0)
        {
            return -1;
        }
        from.length = length;
        return static_cast<int>(received);
    }

    bool sendTo(const Socket& socket, const uint8_t* data, std::size_t size, const  Endpoint& to)
    {
        #ifdef _WIN32
        int sent = ::sendto(socket.handle(), reinterpret_cast<const char*>(data),
                                            static_cast<int>(size), 0,
                                        asSocketaddr(to), to.length);
        #else
        ssize_t sent = ::sendto(socket.handle(), data, size, kSendFlags, asSocketaddr(to), to.length);
        #endif

        return sent == static_cast<decltype(sent)>(size);
    }

    int receiveSome(Socket& socket, uint8_t* buffer, std::size_t capacity )
    {
#ifdef _WIN32
        int received = ::recv(socket.handle(), reinterpret_cast<char*>(buffer),
                        static_cast<int>(capacity), 0);
#else
        ssize_t received = ::recv(socket.handle(), buffer, capacity, 0);
#endif
        if(received < 0)
        {
            return -1;
        }

        return static_cast<int>(received);
    }


    bool sendAll(const Socket& socket, const uint8_t* data, std::size_t size)
    {
        std::size_t total = 0;
        while(total < size)
        {
#ifdef _WIN32
            int sent = ::send(socket.handle(), reinterpret_cast<const char*>(data + total),
                            static_cast<int>(size - total), kSendFlags);
#else
            ssize_t sent = ::send(socket.handle(), data + total, size - total, kSendFlags);
#endif
            if(sent < 0)
            {
                return false;
            }
            total += static_cast<std::size_t>(sent);
        }

        return true;
    }

    std::vector<SocketHandle> waitReadable(const std::vector<SocketHandle>& handles, int timeoutMs)
    {
        fd_set readSet;
        FD_ZERO(&readSet);
        SocketHandle maxHandle = 0;
        for (SocketHandle  handle : handles)
        {
            FD_SET(handle, &readSet);
            if(handle > maxHandle)
            {
                maxHandle = handle;
            }
        }

        timeval timeout {};
        timeout.tv_sec = timeoutMs / 1000;
        timeout.tv_usec = (timeoutMs % 1000) / 1000;
        #ifdef _WIN32
        (void)maxHandle;
        int ready = ::select(0, &readSet, nullptr, nullptr, &timeout);
        #else
        int ready = ::select(maxHandle + 1, &readSet, nullptr, nullptr, &timeout);
        #endif

        std::vector<SocketHandle> result;
        if(ready < 0)
        {
#ifdef _WIN32
            if(errno == EINTR)
            {
                return result;
            }
#endif
            logError("select() failed: " + lastErrorString());
            return result;
        }
    }

    for(SocketHandle handle: handlers)
    {
        if(FD_ISSET(handle, &readSet))
        {
            result.push_back(handle);
        }
    }

    return result;
}
