#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

namespace dns::net
{

#ifdef _WIN32
    using SocketHandle = SOCKET;
    constexpr SocketHandle kInvalidSocket = INVALID_SOCKET;
#else
    using SocketHandle = int;
    constexpr SocketHandle kInvalidSocket = -1;
#endif

    class NetworkInit
    {
    public:
        NetworkInit();
        ~NetworkInit();
        NetworkInit(const NetworkInit &) = delete;
        NetworkInit &operator=(const NetworkInit &) = delete;
        bool ok() const { return ok_; }

    private:
        bool ok_ = false;
    };

    struct Endpoint
    {
        sockaddr_storage addr{};
        socklen_t length = 0;
    };

    bool makeEndpoint(const std::string &ip, std::string &port, Endpoint &endpoint);
    std::string endpointToString(const Endpoint &endpoint);
    bool isLoopback(const Endpoint &endpoint);

    bool parseIPv4(const std::string &text, uint8_t out[4]);
    bool parseIPv6(const std::string &text, uint8_t out[16]);
    std::string ipv4ToString(const uint8_t ip[4]);
    std::string ipv6ToString(const uint8_t ip[16]);

    class Socket
    {
    public:
        Socket() = default;
        explicit Socket(SocketHandle handle) : handle_(handle) {}
        ~Socket() { close(); }

        Socket(const Socket &) = delete;
        Socket &operator=(const Socket &) = delete;
        Socket(Socket &&other) noexcept;
        Socket &operator=(Socket &&other) noexcept;

        SocketHandle handle() const { return handle_; }
        bool valid() const { return handle_ != kInvalidSocket; }
        void close();

    private:
        SocketHandle handle_ = kInvalidSocket;
    };

    Socket openUdpSocket(const Endpoint &bindTo);
    Socket openTcpListener(const Endpoint &bindTo);
    Socket acceptrConnection(const Socket &listener, Endpoint &peer);
    Socket connectTcp(const Endpoint &server);

    uint16_t localPort(const Socket &socket);

    int receiveFrom(const Socket &socket, uint8_t *buffer, std::size_t capacity, Endpoint &from);
    bool sendTo(const Socket &socket, const uint8_t *data, std::size_t size, const Endpoint &to);

    int receiveSome(const Socket &socket, uint8_t *buffer, std::size_t capacity);
    bool sendAll(const Socket &socket, const uint8_t *data, std::size_t size);

    std::vector<SocketHandle> waitReadable(const std::vector<SocketHandle> &handles, int timeoutMs);

    std::string lastErrorString();

}
