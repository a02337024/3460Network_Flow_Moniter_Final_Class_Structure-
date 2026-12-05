cmake_minimum_required(VERSION 3.14)
project(NetworkFlowMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(flow_monitor_core
    ArgumentParser.cpp
    FlowAggregator.cpp
    FlowMoniter.cpp
    PacketCapture.cpp
    PacketParser.cpp
    Reporter.cpp
)
target_include_directories(flow_monitor_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Npcap / libpcap setup
if(WIN32)
    set(NPCAP_SDK_DIR "C:/Users/water/Downloads/npcap-sdk-1.16" CACHE PATH "Path to Npcap SDK")
    target_include_directories(flow_monitor_core PUBLIC "${NPCAP_SDK_DIR}/Include")
    target_link_libraries(flow_monitor_core PUBLIC
        "${NPCAP_SDK_DIR}/Lib/x64/wpcap.lib"
        ws2_32
    )
else()
    target_link_libraries(flow_monitor_core PUBLIC pcap)
endif()


add_executable(flow_monitor main.cpp)
target_link_libraries(flow_monitor PRIVATE flow_monitor_core)

# GoogleTest setup
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)
# Prevent overriding the parent project's compiler/linker settings on Windows (MSVC)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(unit_tests tests/unit_tests.cpp)
target_link_libraries(unit_tests PRIVATE flow_monitor_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
