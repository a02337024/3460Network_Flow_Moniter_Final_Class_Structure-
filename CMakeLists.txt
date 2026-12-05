cmake_minimum_required(VERSION 3.16)
project(NetworkFlowMoniter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(flow_moniter_core STATIC
	ArgumentParser.cpp
	FlowAggregator.cpp
	FlowMoniter.cpp
	PacketCapture.cpp
	PacketParser.cpp
	Reporter.cpp
)

target_include_directories(flow_moniter_core
	PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}
)

if(WIN32)
	# Npcap SDK: set NPCAP_SDK or place it in third_party/npcap-sdk
	if(DEFINED ENV{NPCAP_SDK})
		set(NPCAP_SDK_DIR "$ENV{NPCAP_SDK}")
	else()
		set(NPCAP_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/npcap-sdk")
	endif()
	if(NOT EXISTS "${NPCAP_SDK_DIR}/Include/pcap.h")
		message(FATAL_ERROR "Npcap SDK not found at ${NPCAP_SDK_DIR}. Set NPCAP_SDK or use third_party/npcap-sdk.")
	endif()
	target_include_directories(flow_moniter_core PUBLIC "${NPCAP_SDK_DIR}/Include")
	target_link_directories(flow_moniter_core PUBLIC "${NPCAP_SDK_DIR}/Lib/x64")
	target_link_libraries(flow_moniter_core PUBLIC wpcap ws2_32)
else()
	find_package(PkgConfig QUIET)
	if(PkgConfig_FOUND)
		pkg_check_modules(PCAP QUIET IMPORTED_TARGET libpcap)
	endif()
	if(PCAP_FOUND)
		target_link_libraries(flow_moniter_core PUBLIC PkgConfig::PCAP)
	else()
		find_library(PCAP_LIBRARY pcap REQUIRED)
		target_link_libraries(flow_moniter_core PUBLIC ${PCAP_LIBRARY})
	endif()
endif()

add_executable(main main.cpp)
target_link_libraries(main PRIVATE flow_moniter_core)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")
	add_executable(run_tests tests/test_main.cpp)
	target_link_libraries(run_tests PRIVATE flow_moniter_core)
endif()
