#pragma once


#include "dns/ByteBuffer.hpp"
#include "dns/Constants.hpp"

#include <cstdint>
#include <string>
#include <vector>


namespace dns {


struct Question {
    std::string name; // "example.com"
    uint16_t type = RRType::A; // A, AAAA, MX, NS, CNAME ...
    uint16_t klass = RRClass::Internet; // IN, CH, HS, ...
};


// One resource record: "name TTL class type RDATA".
// RDATA is kept in wire format. Names inside RDATA are stored uncompressed,
// so the bytes can be copied into any message.
struct ResourceRecord
{
    std::string name;
    uint16_t type = RRType::A;
    uint16_t klass = RRClass::Internet;
    uint32_t ttl = 0;
    std::vector<uint8_t> rdata;
};

// SOA record fields (RFC 1035 3.3.13).
struct SoaData
{
    std::string name; // primary name server
    std::string rname; // admin mailkbox, "hostmas.example.com"
    uint32_t serial = 0; // version of zone
    uint32_t refresh = 0;
    uint32_t retry = 0;
    uint32_t expire = 0;
    uint32_t minimum = 0; // TTL for negative answers
};

Question readQuestion(Reader&  reader);
void writeQuestion(Writer& writer, const Question& question);

ResourceRecord readRecord(Reader& reader);
void writeRecord(Writer& writer, const ResourceRecord&  record);

std::vector<uint8_t> rdataFromText(uint16_t type, const std::vector<std::string>& tokens,
                                    const std::string& origin);

std::string  rdataToText(uint16_t type, const std::vector<uint8_t>& rdata);

std::string  recordToText(const ResourceRecord& record);

SoaData parseSoa(const std::vector<uint8_t>& rdata);
std::vector<uint8_t> buildSoa(const SoaData& soa);

std::string rdataTargetName(uint16_t type, const std::vector<uint8_t>& rdata);

}

