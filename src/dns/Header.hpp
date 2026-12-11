#pragma once
#include "dns/Constants.hpp"
#include "dns/ByteBuffer.hpp"

#include <cstddef>
#include <cstdint>

namespace dns
{

    constexpr std::size_t kHeaderSize = 12;

    struct Header
    {
        uint16_t id = 0;
        bool qr = false;
        Opcode opcode = Opcode::Query;
        bool aa = false;
        bool tc = false;
        bool rd = false;
        bool ra = false;
        bool z = false;
        bool ad = false;
        bool cd = false;
        Rcode rcode = Rcode::NoError;
        uint16_t qdcount = 0;
        uint16_t ancount = 0;
        uint16_t nscount = 0;
        uint16_t arcount = 0;
    };

    Header readHeader(Reader &reader);
    void writeHeader(Writer &writer, const Header &header);

}
