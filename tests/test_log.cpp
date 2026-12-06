#include "TestUtil.hpp"
#include "core/Log.hpp"


int main() {
    dns::setLogLevel(dns::LogLevel::Warning);
    CHECK(dns::logLevel() == dns::LogLevel::Warning);

    dns::setLogLevel(dns::LogLevel::Debug);
    CHECK(dns::logLevel() == dns::LogLevel::Debug);

    dns::logDebug("debug message is visible");

    return testSummary("test_log");
}

