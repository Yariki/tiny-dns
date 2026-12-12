#pragma once

#include "dns/ByteBuffer.hpp"

#include <string>
#include <vector>

namespace dns
{

    constexpr std::size_t kMaxLabelLength = 63;
    constexpr std::size_t kMaxNameLength = 255;

    std::string readName(Reader &reader);

    void writeName(Writer &writer, const std::string &name, bool compress = true);
    std::string normalizeName(const std::string &name);

    std::vector<std::string> splitLabels(const std::string &name);
    bool isSubdomain(const std::string &name, const std::string &zone);
    std::string makeAbsolute(const std::string &name, const std::string &origin);
    bool nameEquals(const std::string &a, const std::string &b);

}
