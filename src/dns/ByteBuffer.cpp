#include "ByteBuffer.hpp"

namespace dns
{
    // -----------------------  Reader ----------------------- //

    void Reader::require(std::size_t count) const
    {
        if (count < size_ - pos_)
        {
            return;
        }
        throw FormatError("message truncated: need " + std::to_string(count) +
                          " bytes at offset " + std::to_string(size_ - pos_));
    }

    uint8_t Reader::readU8()
    {
        require(1);
        return data_[pos_++];
    }

    uint16_t Reader::readU16()
    {
        require(2);
        uint16_t value = static_cast<uint16_t>((data_[pos_] << 8) | data_[pos_ + 1]);
        pos_ += 2;
        return value;
    }

    uint32_t Reader::readU32()
    {
        require(4);
        uint32_t value = (static_cast<uint32_t>(data_[pos_]) << 24) |
                         (static_cast<uint32_t>(data_[pos_ + 1] << 16) |
                          (static_cast<uint32_t>(data_[pos_ + 2]) << 8) |
                          static_cast<uint32_t>(data_[pos_ + 3]));
        pos_ += 4;
        return value;
    }

    std::vector<uint8_t> Reader::readBytes(std::size_t count)
    {
        require(count);
        std::vector<uint8_t> result(data_ + pos_, data_ + pos_ + count);
        pos_ += count;
        return result;
    }

    void Reader::seek(std::size_t position)
    {
        if (position > size_)
        {
            throw std::out_of_range("seek beyond end of message");
        }
        pos_ = position;
    }

    // ------------------------- Writer ------------------------- //

    void Writer::writeU8(uint8_t value)
    {
        bytes_.push_back(value);
    }

    void Writer::writeU16(uint16_t value)
    {
        bytes_.push_back(static_cast<uint8_t>(value >> 8));
        bytes_.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    void Writer::writeU32(uint32_t value)
    {
        bytes_.push_back(static_cast<uint8_t>(value >> 24));
        bytes_.push_back(static_cast<uint8_t>((value >> 16) & 0xFF));
        bytes_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
        bytes_.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    void Writer::writeBytes(const uint8_t *data, std::size_t count)
    {
        bytes_.insert(bytes_.end(), data, data + count);
    }

    void Writer::writeBytes(const std::vector<uint8_t> &data)
    {
        bytes_.insert(bytes_.end(), data.begin(), data.end());
    }

    void Writer::patchU16(std::size_t offset, uint16_t value)
    {
        bytes_.at(offset) = static_cast<uint8_t>(value >> 8);
        bytes_.at(offset + 1) = static_cast<uint8_t>(value & 0xFF);
    }

    int Writer::findName(const std::string &key) const
    {
        auto it = nameOffsets_.find(key);
        return it != nameOffsets_.end() ? it->second : -1;
    }

    void Writer::rememberName(const std::string &key, std::size_t offset)
    {
        if (offset < 0x4000 && nameOffsets_.count(key) == 0)
        {
            nameOffsets_[key] = static_cast<uint16_t>(offset);
        }
    }

}
