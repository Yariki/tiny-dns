#include "TestUtil.hpp"
#include "dns/Name.hpp"


using namespace dns;



int main()
{
    CHECK(normalizeName("WWW.Example.com") == "www.example.com");
    CHECK(normalizeName("") == ".");
    CHECK(splitLabels("www.example.com").size() == 3);
    CHECK(splitLabels(".").empty());
    CHECK(isSubdomain("www.example.com", "example.com."));
    CHECK(!isSubdomain("www.example.com","example.com."));
    CHECK(makeAbsolute("@", "example.com") == "example.com.");
    CHECK(makeAbsolute("www", "example.com") == "www.example.com.");
    CHECK(makeAbsolute("mail.other.org", "example.com") == "mail.other.org.");


    Writer writer;
    writeName(writer, "www.example.com", false);
    const uint8_t expected[] = {3, 'w', 'w', 'w', 7, 'e', 'x', 'a', 'm', 'p', 'l', 'e',
                                3, 'c', 'o', 'm', 0};
    CHECK(writer.size() == sizeof(expected));
    CHECK(std::equal(writer.bytes().begin(), writer.bytes().end(), expected));

    // ---- Compression: the second name becomes "mail" + pointer to "example.com."
    Writer compressed;
    writeName(compressed, "www.example.com.");  // offsets 0..16
    writeName(compressed, "mail.example.com."); // 5 bytes "4mail" + 2-byte pointer
    CHECK(compressed.size() == 17 + 5 + 2);
    CHECK(compressed.bytes()[22] == 0xC0); // pointer high byte
    CHECK(compressed.bytes()[23] == 4);    // "example.com." starts at offset 4

    Reader reader(compressed.bytes());
    CHECK(readName(reader) == "www.example.com.");
    CHECK(readName(reader) == "mail.example.com.");
    CHECK(reader.remaining() == 0);

    // ---- Root name
    Writer root;
    writeName(root, ".");
    CHECK(root.size() == 1);
    Reader rootReader(root.bytes());
    CHECK(readName(rootReader) == ".");

    // ---- Attacks: a pointer that points to itself must not loop forever
    const uint8_t loop[] = {0xC0, 0x00};
    Reader loopReader(loop, sizeof(loop));
    CHECK_THROWS(readName(loopReader), FormatError);

    // ---- Label longer than 63 bytes
    Writer tooLong;
    CHECK_THROWS(writeName(tooLong, std::string(64, 'a') + ".com."), FormatError);

    return testSummary("test_name");

}
