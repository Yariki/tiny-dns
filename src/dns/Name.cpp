#include "dns/Name.hpp"

#include <cctype>

namespace dns
{
    namespace
    {
        std::string toLower(const std::string &str)
        {
            std::string result = str;
            for (char &c : result)
            {
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
            return result;
        }
    }

    std::vector<std::string> splitlabels(const std::string &name)
    {
        std::vector<std::string> labels;
        std::string current;
        for (char c : name)
        {
            if (c == '.')
            {
                if (current.empty())
                {
                    if (name != ".")
                    {
                        throw std::runtime_error("Empty label in domain name");
                    }
                }
                labels.push_back(current);
                current.clear();
            }
            else
            {
                current += c;
            }
        }
        if (!current.empty())
        {
            labels.push_back(current);
        }
        return labels;
    }

    std::string normalizeName(const std::string &name)
    {
        if (name.empty() || name == ".")
        {
            return ".";
        }

        std::string result = toLower(name);
        if (result.back() != '.')
        {
            result += '.';
        }
        return result;
    }

    bool namesEqual(const std::string &name1, const std::string &name2)
    {
        return normalizeName(name1) == normalizeName(name2);
    }

    bool isSubdomain(const std::string &name, const std::string &zone)
    {
        if (zone == ".")
        {
            return true;
        }

        if (name.size() < zone.size())
        {
            return false;
        }

        if (name.size() == zone.size())
        {
            return name == zone;
        }

        std::size_t start = name.size() - zone.size();
        return name.compare(start, zone.size(), zone) == 0 && name[start - 1] == '.';
    }

    std::string makeAbsolute(const std::string &name, const std::string &origin)
    {
        if (name == "@")
        {
            return origin;
        }
        if (!name.empty() && name.back() == '.')
        {
            return name;
        }
        if (origin == ".")
        {
            return name + ".";
        }

        return name + "." + origin;
    }

    std::string readName(Reader &reader)
    {
        std::string result;
        std::size_t wireLenght = 0;
        std::size_t returnPosition = 0;
        bool jumped = false;
        std::size_t lowestPosition = reader.position();

        while (true)
        {
            uint8_t length = reader.readU8();

            if ((length & 0xC0) == 0xC0)
            {
                uint8_t low = reader.readU8();
                std::size_t target = (static_cast<std::size_t>(length & 0x3F) << 8) | low;
                if (target >= lowestPosition)
                {
                    throw FormatError("comression pointer dose not point  backwards");
                }
                if (!jumped)
                {
                    returnPosition = reader.position();
                    jumped = true;
                }
                lowestPosition = target;
                reader.seek(target);
                continue;
            }
            if ((length & 0xC0) != 0)
            {
                throw FormatError("unsupported label type");
            }
            if (length == 0)
            {
                break;
            }
            wireLenght += 1u + length;

            if (wireLenght + 1 > kMaxNameLength)
            {
                throw FormatError("name too long");
            }

            std::vector<uint8_t> label = reader.readBytes(length);
            for (uint8_t byte : label)
            {
                if (byte == '.')
                {
                    throw FormatError("label cannot end with '.'");
                }
                result += static_cast<char>(byte);
            }
            result += '.';
        }
        if (jumped)
        {
            reader.seek(returnPosition);
        }
        return result.empty() ? "." : result;
    }

    void writeName(Writer &writer, const std::string& name, bool compress)
    {
        std::vector<std::string> labels = splitLabels(name);
        std::size_t wireLength = 1;

        for (const std::string& label: labels)
        {
            if(label.size() > kMaxLabelLength)
            {
                throw FormatError("label too long: " + label);
            }
            wireLength += 1 + label.size();
        }

        if(wireLength > kMaxNameLength)
        {
            throw FormatError("name too long: " + name);
        }
        for(std::size_t i = 0; i < labels.size(); i++)
        {
            std::string suffix;
            for(std::size_t j = i; j < labels.size(); ++j)
            {
                suffix += labels[j] + ".";
            }
            const std::string key  = normalizeName(suffix);
            if(compress)
            {
                int offset = writer.findName(key);
                if(offset >= 0)
                {
                    writer.writeU16(static_cast<uint16_t>(0xC000 | offset));
                    return;
                }
                writer.rememberName(key, writer.size());
            }
            writer.writeU8(static_cast<uint8_t>(labels[i].size()));
            writer.writeBytes(reinterpret_cast<const uint8_t*>(labels[i].data()), labels[i].size());
        }
        writer.writeU8(0);
    }


}
