
#include "core/Log.hpp"

#include <iostream>

int main(){

    dns::logInfo("Simple DNS server: project skeleton works!");
#ifdef DNS_DEBUG
    dns::logDebug("This is a DEBUG build (DNS_DEBUG  is defined)");
#else
    dns::logInfo("This is RELEASE build");
#endif

    std::cout << "__cplusplus = " << __cplusplus << "\n";
    return 0;
}

