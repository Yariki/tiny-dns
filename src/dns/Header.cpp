#include "dns/Header.hpp"

namespace dns
{

    Header readHeader(Reader &reader)
    {
        Header header;
        header.id = reader.readU16();

        uint16_t flags = reader.readU16();
        header.qr = (flags & 0x8000) != 0;
        header.opcode = static_cast<Opcode>((flags >> 11) & 0x0F);
        header.aa = (flags & 0x0400) != 0;
        header.tc = (flags & 0x0200) != 0;
        header.rd = (flags & 0x0100) != 0;
        header.ra = (flags & 0x0080) != 0;
        header.z = (flags & 0x0040) != 0;
        header.ad = (flags & 0x0020) != 0;
        header.cd = (flags & 0x0010) != 0;
        header.rcode = static_cast<Rcode>(flags & 0x000F);

        header.qdcount = reader.readU16();
        header.ancount = reader.readU16();
        header.nscount = reader.readU16();
        header.arcount = reader.readU16();
        return header;
    }

    void writeHeader(Writer &writer, const Header &header)
    {
        writer.writeU16(header.id);
        uint16_t flags = 0;

        if (header.qr)
            flags |= 0x8000;

        flags |= static_cast<uint16_t>((static_cast<uint16_t>(header.opcode) & 0x0F) << 11);

        if (header.aa)
            flags |= 0x0400;
        if (header.tc)
            flags |= 0x0200;
        if (header.rd)
            flags |= 0x0100;
        if (header.ra)
            flags |= 0x0080;
        if (header.z)
            flags |= 0x0040;
        if (header.ad)
            flags |= 0x0020;
        if (header.cd)
            flags |= 0x0010;

        flags |= static_cast<uint16_t>(static_cast<uint16_t>(header.rcode) & 0x0F);

        writer.writeU16(flags);
        writer.writeU16(header.qdcount);
        writer.writeU16(header.ancount);
        writer.writeU16(header.nscount);
        writer.writeU16(header.arcount);
    }

}
