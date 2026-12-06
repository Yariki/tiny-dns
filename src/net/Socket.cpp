#include "net/Socket.hpp"

#include "core/Log.hpp"
#include <cerrno>
#include <cstring>

#ifdef _WIN32

#include <sys/select.h>
#include <unistd.h>

#endif

namespace dns::net {

namespace {

#ifdef _WIN32

constexpr int kSendFlags = 0;
void closeHandle(SocketHandle handle) {
    ::closesocket(handle);
};

#else
constexpr int  SendFlags = MSG_NOSIGNAL;
void closeHandle(SocketHandle handle){
    ::close(handle);
}

#endif

const sockaddr* asSocketaddr(const Endpoint& endpoint) {
    return reinterpret_cast<const sockaddr*>(&endpoint.arrd);
}

void allowDupStack(const Socket& socket){
    int off = 0;
    ::setsockopt(socket.handle(), IPPROTO_IPV6, IPV6_V6ONLY,
                reinterpret_cast<const char*>(&off), sizeof(off));
}

}


}
