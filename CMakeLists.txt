# ---------------------------------------------------------------------------
# Simple DNS Server - learning project
# ---------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.25)

project(simple_dns_server VERSION 1.0.0 LANGUAGES CXX)

# ---- Language standard ------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)            # we write C++20
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # fail if the compiler cannot do C++20
set(CMAKE_CXX_EXTENSIONS OFF)         # -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # compile_commands.json for IntelliSense

# Single-config generators (Ninja, Makefiles) need a build type.
# Multi-config generators (Visual Studio) choose it at build time instead.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(DNS_ENABLE_SANITIZERS "Use AddressSanitizer/UBSan in Debug (GCC/Clang on Linux)" ON)

# ---- The core library: every .cpp in src/ except main.cpp --------------------
file(GLOB_RECURSE DNS_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM DNS_CORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(dnscore STATIC ${DNS_CORE_SOURCES})
target_include_directories(dnscore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ---- Compiler warnings and per-configuration settings ------------------------
if(MSVC)
    target_compile_options(dnscore PUBLIC
        /W4             # high warning level
        /permissive-    # strict standard conformance
        /utf-8          # source and execution charset are UTF-8
        /Zc:__cplusplus # report the real C++ version in __cplusplus
        /EHsc           # standard C++ exception handling
        /external:anglebrackets /external:W0) # no warnings from <system> headers
else()
    target_compile_options(dnscore PUBLIC -Wall -Wextra -Wpedantic -Wshadow)
endif()

# DNS_DEBUG is defined only in Debug builds. Our code uses it for extra logging.
target_compile_definitions(dnscore PUBLIC $<$<CONFIG:Debug>:DNS_DEBUG=1>)

if(DNS_ENABLE_SANITIZERS AND NOT MSVC AND NOT WIN32)
    target_compile_options(dnscore PUBLIC
        $<$<CONFIG:Debug>:-fsanitize=address,undefined -fno-omit-frame-pointer>)
    target_link_options(dnscore PUBLIC
        $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
endif()

# ---- Platform specifics -------------------------------------------------------
if(WIN32)
    target_compile_definitions(dnscore PUBLIC
        WIN32_LEAN_AND_MEAN  # smaller <windows.h>
        NOMINMAX             # do not define min()/max() macros
        _WIN32_WINNT=0x0A00) # target Windows 10+ (inet_pton, inet_ntop)
    target_link_libraries(dnscore PUBLIC ws2_32) # Winsock library
endif()

# ---- Executables --------------------------------------------------------------
add_executable(dns_server src/main.cpp)
target_link_libraries(dns_server PRIVATE dnscore)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tools/dns_client.cpp)
    add_executable(dns_client tools/dns_client.cpp)
    target_link_libraries(dns_client PRIVATE dnscore)
endif()

# ---- Tests: every tests/test_*.cpp becomes its own small program --------------
enable_testing()
file(GLOB DNS_TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp)
foreach(test_source ${DNS_TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} PRIVATE dnscore)
    add_test(NAME ${test_name} COMMAND ${test_name}
             WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endforeach()