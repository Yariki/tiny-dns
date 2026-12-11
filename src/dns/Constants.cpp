#include "dns/Constants.hpp"
#include <cctype>

namespace dns
{
    namespace
    {
        struct TypeEntry
        {
            uint16_t value;
            const char *name;
        };

        const TypeEntry kTypes[] = {
            {RRType::A, "A"},
            {RRType::NS, "NS"},
            {RRType::CNAME, "CNAME"},
            {RRType::SOA, "SOA"},
            {RRType::PTR, "PTR"},
            {RRType::MX, "MX"},
            {RRType::TXT, "TXT"},
            {RRType::AAAA, "AAAA"},
            {RRType::SRV, "SRV"},
            {RRType::OPT, "OPT"},
            {RRType::IXFR, "IXFR"},
            {RRType::AXFR, "AXFR"},
            {RRType::ANY, "ANY"},
        };

        std::string toUpper(std::string &text)
        {
            for (char &c : text)
            {
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }
            return text;
        }
    }

    std::string opcodeName(Opcode opcode)
    {
        switch (opcode)
        {
        case Opcode::Query:
            return "QUERY";
        case Opcode::IQuery:
            return "IQUERY";
        case Opcode::Status:
            return "STATUS";
        case Opcode::Notify:
            return "NOTIFY";
        case Opcode::Update:
            return "UPDATE";
        case Opcode::Dso:
            return "DSO";
        }
        return "OPCODE" + std::to_string(static_cast<int>(opcode));
    }

    std::string rcodeName(Rcode rcode)
    {
        switch (rcode)
        {
        case Rcode::NoError:
            return "NOERROR";
        case Rcode::FormErr:
            return "FORMERR";
        case Rcode::ServFail:
            return "SERVFAIL";
        case Rcode::NXDomain:
            return "NXDOMAIN";
        case Rcode::NotImp:
            return "NOTIMP";
        case Rcode::Refused:
            return "REFUSED";
        case Rcode::YXDomain:
            return "YXDOMAIN";
        case Rcode::YXRRSet:
            return "YXRRSET";
        case Rcode::NXRRset:
            return "NXRRSET";
        case Rcode::NotAuth:
            return "NOTAUTH";
        case Rcode::NotZone:
            return "NOTZONE";
        case Rcode::DcoTypeNI:
            return "DCO_TYPE_NI";
        }
        return "RCODE" + std::to_string(static_cast<uint16_t>(rcode));
    }

    std::string typeName(uint16_t type)
    {
        for (const TypeEntry &entry : kTypes)
        {
            if (entry.value == type)
            {
                return entry.name;
            }
        }

        return "TYPE" + std::to_string(type);
    }

    uint16_t typeFromName(std::string &name)
    {
        const std::string upper = toUpper(name);
        for (const TypeEntry &entry : kTypes)
        {
            if (upper == entry.name)
            {
                return entry.value;
            }
        }
        if (upper.size() > 4 && upper.compare(0, 4, "TYPE") == 0)
        {
            try
            {
                unsigned long value = std::stoul(upper.substr(4));
                if (value <= 0xFFFF)
                {
                    return static_cast<uint16_t>(value);
                }
            }
            catch (...)
            {
            }
        }
        return 0;
    }

    std::string className(uint16_t klass)
    {
        switch (klass)
        {
        case RRClass::Internet:
            return "IN";
        case RRClass::Chaos:
            return "CH";
        case RRClass::None:
            return "NONE";
        case RRClass::Any:
            return "ANY";
        default:
            return "CLASS" + std::to_string(klass);
        }
    }

}
