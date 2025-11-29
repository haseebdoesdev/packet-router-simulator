# CMakeLists.txt
# Network Packet Routing Simulator
# Cross-platform build configuration

cmake_minimum_required(VERSION 3.10)
project(NetworkPacketRoutingSimulator VERSION 2.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-specific flags
if(MSVC)
    # Microsoft Visual C++ compiler
    # Use different flags for Debug vs Release to avoid /O2 and /RTC1 conflict
    add_compile_options(/W4 /WX-)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    
    # Set optimization flags per configuration
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od")
else()
    # GCC/Clang
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Simulator.cpp
    src/Graph.cpp
    src/Node.cpp
    src/Link.cpp
    src/Packet.cpp
    src/Event.cpp
    src/ComparePacket.cpp
    src/MenuHandler.cpp
    src/TopologySetup.cpp
    src/EventSetup.cpp
    src/PacketSetup.cpp
)

# Header files (for IDE project generation)
set(HEADERS
    include/Simulator.h
    include/Graph.h
    include/Node.h
    include/Link.h
    include/Packet.h
    include/Event.h
    include/ComparePacket.h
    include/Constants.h
    include/InputUtils.h
    include/MenuHandler.h
    include/TopologySetup.h
    include/EventSetup.h
    include/PacketSetup.h
)

# Main executable
add_executable(network_simulator ${SOURCES} ${HEADERS})

# Set output directory
set_target_properties(network_simulator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin
)

# Install target
install(TARGETS network_simulator
    RUNTIME DESTINATION bin
)

# ============================================
# Testing Configuration
# ============================================

# Enable testing
enable_testing()

# Test source files
set(TEST_SOURCES
    tests/test_main.cpp
    tests/test_packet.cpp
    tests/test_link.cpp
    tests/test_node.cpp
    tests/test_graph.cpp
    tests/test_routing.cpp
    src/Simulator.cpp
    src/Graph.cpp
    src/Node.cpp
    src/Link.cpp
    src/Packet.cpp
    src/Event.cpp
    src/ComparePacket.cpp
    src/MenuHandler.cpp
    src/TopologySetup.cpp
    src/EventSetup.cpp
    src/PacketSetup.cpp
)

# Check if test directory exists
if(EXISTS ${CMAKE_SOURCE_DIR}/tests)
    add_executable(run_tests ${TEST_SOURCES})
    
    set_target_properties(run_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    
    add_test(NAME AllTests COMMAND run_tests)
endif()

# ============================================
# Build Information
# ============================================

message(STATUS "")
message(STATUS "====================================")
message(STATUS "Network Packet Routing Simulator")
message(STATUS "====================================")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "")
message(STATUS "Build Instructions:")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake ..")
message(STATUS "  cmake --build .")
message(STATUS "")
message(STATUS "Run: ./bin/network_simulator")
message(STATUS "====================================")
message(STATUS "")

