#include "TestUtil.hpp"

#include "dns/ByteBuffer.hpp"

int main() {
    Writer writer;
    writer.writeU8(0xAB);
    writer.writeU16(0x1234);
    writer.writeU32(0xDEADBEAF);

    CHECK(writer.size() == 7);
    CHECK(writer.bytes()[1] == 0x12);
    CHECK(writer.bytes()[2] == 0x34);

    writer.patchu16(1, 0xCAFE);
    CHECK(writer.bytes()[1] == 0xCA);

    Reader reader(writer.bytes());

    CHECK(reader.readU8() == 0xAB);
    CHECK(reader.readU16() == 0xCAFE);
    CHECK(reader.readU32() == 0xDEADBEAF);
    CHECK(reader.remaining() == 0);
    CHECK_THROWS(read.readU8(), FormatError);

    reader.seek(1);
    CHECK(reader.readBytes(2).size() == 2);
    CHECK_THROWS(reader.seek(100), FormatError);

    writer.rememberName("example.com", 12);
    CHECK(writer.findName("example.com") == 12);
    CHECK(writer.findName("other.") == -1);

    return testSummary("test_bytebuffer");

}

