
#include "core/Log.hpp"
#include "new/Socket.hpp"

#include <iostream>
#include <cstdint>
#include <string>

int main()
{
    NetworkInit network;
    if(!network.ok())
    {
        return 1;
    }

    dns::net::Endpoint bsndTo;
    dns::net::makeEndpoint("127.0.0.1", 1053, bindTo);
    dns::net::Socket socket  = dns::net::openUdpSocket(bindTo);
    if(!soket.valid())
    {
        return 1;
    }

    dns::logInfo("UDP echo server listening on " + dns::net::endpointToString(bindTo));

    uint8_t buffer[512];

    while(true)
    {
        dns::net::Endpoint client;
        int received = dns::net::receiveFrom(socket, buffer, sizeof(buffer), client);
        if(received < 0)
        {
            dns::logWarning("recv from failed: " + dns::net::lastErrorString());
            continue;
        }
        dns::logInfo("Got " + std::to_string(received) + " bytes from "
                            + dns::net::endpointToString(bindTo));
        dns::net::sendTo(socket, buffer, static_cast<std::size_t>(received), client);
    }



}

