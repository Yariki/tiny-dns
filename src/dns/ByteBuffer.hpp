#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cctype>
#include <climits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

namespace dns
{

    class FormatError : public std::runtime_error
    {
    public:
        using std::runtime_error::runtime_error;
    };

    class Reader
    {
    public:
        Reader(const uint8_t *data, std::size_t size) : data_(data), size_(size) {}
        explicit Reader(const std::vector<uint8_t> &bytes) : data_(bytes.data()), size_(bytes.size()) {}

        uint8_t readU8();
        uint16_t readU16();
        uint32_t readU32();
        std::vector<uint8_t> readBytes(std::size_t count);

        std::size_t position() const { return pos_; }
        std::size_t size() const { return size_; }
        std::size_t remaining() const { return size_ - pos_; }
        void seek(std::size_t position);

    private:
        void require(std::size_t count) const;
        std::size_t size_;
        std::size_t pos_ = 0;
        const uint8_t *data_;
    };

    class Writer
    {
    public:
        void writeU8(uint8_t value);
        void writeU16(uint16_t value);
        void writeU32(uint32_t value);
        void writeBytes(const uint8_t *data, std::size_t count);
        void writeBytes(const std::vector<uint8_t> &data);
        void patchU16(std::size_t offset, uint16_t value);

        std::size_t size() const { return bytes_.size(); }
        const std::vector<uint8_t> bytes() const { return bytes_; }

        int findName(const std::string &key) const;
        void rememberName(const std::string &key, std::size_t offset);

    private:
        std::vector<uint8_t> bytes_;
        std::map<std::string, uint16_t> nameOffsets_;
    };


}
