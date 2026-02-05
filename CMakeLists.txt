cmake_minimum_required(VERSION 3.14)
project(AdaptiveExecutionEngine VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR})

# Collect all source files
file(GLOB_RECURSE CORE_SOURCES "src/core/*.cpp")
file(GLOB_RECURSE DATA_SOURCES "src/data/*.cpp")
file(GLOB_RECURSE STRATEGY_SOURCES "src/strategy/*.cpp")
file(GLOB_RECURSE MICRO_SOURCES "src/micro/*.cpp")
file(GLOB_RECURSE EXEC_SOURCES "src/exec/*.cpp")
file(GLOB_RECURSE REPORT_SOURCES "src/report/*.cpp")
file(GLOB_RECURSE SIM_SOURCES "src/sim/*.cpp")

set(LIB_SOURCES
    ${CORE_SOURCES}
    ${DATA_SOURCES}
    ${STRATEGY_SOURCES}
    ${MICRO_SOURCES}
    ${EXEC_SOURCES}
    ${REPORT_SOURCES}
    ${SIM_SOURCES}
)

# Create executable
add_executable(adaptive_exec_engine
    src/main.cpp
    ${LIB_SOURCES}
)

# On Windows, copy data directory to build directory at build time
if(WIN32)
    add_custom_command(TARGET adaptive_exec_engine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data
        ${CMAKE_BINARY_DIR}/data
    )
endif()

# On Unix, create symlink or copy
if(UNIX)
    add_custom_command(TARGET adaptive_exec_engine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E create_symlink
        ${CMAKE_SOURCE_DIR}/data
        ${CMAKE_BINARY_DIR}/data
    )
endif()

# Installation rules (optional)
install(TARGETS adaptive_exec_engine DESTINATION bin)
install(DIRECTORY data/ DESTINATION share/adaptive_exec_engine/data)

# Display configuration info
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
