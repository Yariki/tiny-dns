#include "TestUtil.hpp"
#include "net/Socket.hpp"

#include <cstring>
#include <string.h>


using namespace dns::net;


int main()
{
    NetworkInit network;
    CHECK(network.ok());

    uint8_t v4[4];
    CHECK(parseIPv4("192.0.2.10", v4));
    CHECK(v4[0] == 192 && v4[3] == 10);
    CHECK(ipv4ToString(v4) == "192.0.2.10");
    CHECK(!parseIPv4("300.1.1.1", v4));

    uint8_t v6[16];
    CHECK(parseIPv6("2001:db8::1", v6));
    CHECK(ipv6ToString(v6) == "2001:db8::1");

    Endpoint loop;
    CHECK(makeEndpoint("127.0.0.1", 53, loop));
    CHECK(isLoopback(loop));
    CHECK(endpointToString(loop) == "127.0.0.1:53");

    // ---- UDP: send a datagram to ourselves (port 0 = "OS, pick a free port")
    Endpoint any;
    CHECK(makeEndpoint("127.0.0.1", 0, any));
    Socket udp = openUdpSocket(any);
    CHECK(udp.valid());
    Endpoint self;
    CHECK(makeEndpoint("127.0.0.1", localPort(udp), self));

    const char* text = "hello";
    CHECK(sendTo(udp, reinterpret_cast<const uint8_t*>(text), 5, self));
    CHECK(waitReadable({udp.handle()}, 1000).size() == 1);
    uint8_t buffer[64];
    Endpoint from;
    int received = receiveFrom(udp, buffer, sizeof(buffer), from);
    CHECK(received == 5);
    CHECK(std::memcmp(buffer, "hello", 5) == 0);

    // ---- TCP: listener + client + accepted connection
    Socket listener = openTcpListener(any);
    CHECK(listener.valid());
    Endpoint listenAt;
    CHECK(makeEndpoint("127.0.0.1", localPort(listener), listenAt));
    Socket client = connectTcp(listenAt);
    CHECK(client.valid());
    Endpoint peer;
    Socket accepted = acceptConnection(listener, peer);
    CHECK(accepted.valid());
    CHECK(sendAll(client, reinterpret_cast<const uint8_t*>("ping"), 4));
    CHECK(waitReadable({accepted.handle()}, 1000).size() == 1);
    CHECK(receiveSome(accepted, buffer, sizeof(buffer)) == 4);

    // ---- Move semantics: the handle moves, the old object becomes empty
    Socket moved = std::move(client);
    CHECK(moved.valid());
    CHECK(!client.valid());

    return testSummary("test_socket");

}

