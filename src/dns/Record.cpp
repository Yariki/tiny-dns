#include "dns/Record.hpp"
#include "dns/Name.hpp"
#include "net/Socket.hpp"

#include <cstdio>
#include <stdexcept>

namespace dns
{

    namespace
    {

        uint32_t parseNumber(std::string &text, uint32_t maxValue)
        {
            try
            {
                std::size_t used = 0;
                unsigned long long value = std::stoull(text, &used);
                if (used != text.size())
                {
                    throw FormatError("number out of range: " + text);
                }
                return static_cast<uint32_t>(value);
            }
            catch (const std::logic_error &)
            {
                throw FormatError("not a number: " + text);
            }
        }

        void requireTokens(const std::vector<std::string> &tokens, std::size_t count, uint16_t type)
        {
            if (tokens.size() == count)
                return;
            throw FormatError(typeName(type) + " needs " + std::to_string(count) + " value(s)");
        }

        bool hasNamesInRdata(uint16_t type)
        {
            return type == RRType::NS || type == RRType::CNAME || type == RRType::PTR || type == RRType::MX || type == RRType::SOA || type == RRType::SRV;
        }

        std::vector<uint8_t> decompresRdata(Reader &reader, uint16_t type, uint16_t length)
        {
            std::size_t end = reader.position() + length;
            Writer out;

            switch (type)
            {
            case RRType::NS:
            case RRType::CNAME:
            case RRType::PTR:
                writeName(out, readName(reader), false);
                break;
            case RRType::MX:
                out.writeU16(reader.readU16());
                writeName(out, readName(reader), false);
                break;
            case RRType::SRV:
                out.writeU16(reader.readU16());
                out.writeU16(reader.readU16());
                out.writeU16(reader.readU16());
                writeName(out, readName(reader), false);
                break;
            case RRType::SOA:
                writeName(out, readName(reader), false);
                writeName(out, readName(reader), false);
                for (int i = 0; i < 5; i++)
                {
                    out.writeU32(reader.readU32());
                }
                break;
            default:
                break;
            }
            if (reader.position() != end)
            {
                throw FormatError("RDATA length mismatch");
            }

            return out.bytes();
        }

        std::string hexBytes(const std::vector<uint8_t> &bytes)
        {
            std::string result;
            char buffer[3];

            for (uint8_t byte : bytes)
            {
                std::snprintf(buffer, sizeof(buffer), "%02X", byte);
                result += buffer;
            }
            return result;
        }

    }
