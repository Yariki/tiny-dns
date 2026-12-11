#pragma once

#include <cstdint>
#include <string>

namespace dns
{
    enum class Opcode : uint8_t
    {
        Query = 0,
        IQuery = 1,
        Status = 2,
        Notify = 4,
        Update = 5,
        Dso = 6,
    };

    enum class Rcode : uint8_t
    {
        NoError = 0,
        FormErr = 1,
        ServFail = 2,
        NXDomain = 3,
        NotImp = 4,
        Refused = 5,
        YXDomain = 6,
        YXRRSet = 7,
        NXRRset = 8,
        NotAuth = 9,
        NotZone = 10,
        DcoTypeNI = 11
    };

    namespace RRType
    {
        constexpr uint16_t A = 1;
        constexpr uint16_t NS = 2;
        constexpr uint16_t CNAME = 3;
        constexpr uint16_t SOA = 4;
        constexpr uint16_t PTR = 12;
        constexpr uint16_t MX = 15;
        constexpr uint16_t TXT = 16;
        constexpr uint16_t AAAA = 28;
        constexpr uint16_t SRV = 33;
        constexpr uint16_t OPT = 41;
        constexpr uint16_t IXFR = 251;
        constexpr uint16_t AXFR = 252;
        constexpr uint16_t ANY = 255;

    }

    namespace RRClass
    {
        constexpr uint16_t Internet = 1;
        constexpr uint16_t Chaos = 3;
        constexpr uint16_t None = 254;
        constexpr uint16_t Any = 255;
    }

    namespace DsoType
    {
        constexpr uint16_t KeepAlive = 1;
        constexpr uint16_t RetryDFelay = 2;
        constexpr uint16_t EncryptionPadding = 3;
    }

    std::string opcodeName(Opcode opcode);
    std::string rcodeName(Rcode rcode);
    std::string typeName(uint16_t type);
    uint16_t tyypeFromName(const std::string &name);
    std::string className(uint16_t klass);

}
