#include "TestUtil.hpp"

#include "dns/Constants.hpp"

using namespace dns;

int main()
{
    CHECK(typeName(RRType::A) == "A");
    CHECK(typeName(RRType::AAAA) == "AAAA");
    CHECK(typeName(65280) == "TYPE65280");
    CHECK(typeFromName("mx") == RRType::MX);
    CHECK(typeFromName("TYPE99") == 99);
    CHECK(typeFromName("bogus") == 0);
    CHECK(opcodeName(Opcode::Notify) == "NOTIFY");
    CHECK(opcodeName(static_cast<Opcode>(9)) == "OPCODE9");
    CHECK(rcodeName(Rcode::NXDomain) == "NXDOMAIN");
    CHECK(className(RRClass::Internet) == "IN");
    CHECK(static_cast<int>(Opcode::Dso) == 6);
    return testSummary("test_constants");
}
