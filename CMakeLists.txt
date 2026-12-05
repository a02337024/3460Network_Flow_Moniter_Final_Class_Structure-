cmake_minimum_required(VERSION 3.16)
project(NetworkFlowMoniter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
	pkg_check_module(PCAP QUIET libpcap)
endif()

add_library(
FlowMoniter.cpp
FlowAggregator.cpp
FlowMoniter.cpp
PacketCapture.cpp
Reporter.cpp
)

target_include_directorires(flow_moniter_core
	Public
		${CMAKE_CURRENT_SOURCE_DIR}



