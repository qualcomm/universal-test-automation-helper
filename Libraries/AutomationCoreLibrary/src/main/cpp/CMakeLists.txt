# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# AutomationCoreLibrary CMake Configuration
# This file defines the core build configuration for the AutomationCoreLibrary,
# including source files, headers, and compilation settings.

# Set the C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Recursively gather all source (.cpp) and header (.h) files
file(GLOB_RECURSE SOURCES LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/*.cpp)
file(GLOB_RECURSE HEADERS LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/*.h)

# Configure include paths for the library
# Public headers are exposed to library users, while private headers are for internal use only
include_directories(${CMAKE_CURRENT_LIST_DIR}/public)
include_directories(${CMAKE_CURRENT_LIST_DIR}/private)

# Create the automationcore library with the specified library type (SHARED or STATIC)
# This is determined by the LIBRARY_TYPE variable passed from the platform-specific build
add_library(${PROJECT_NAME} ${LIBRARY_TYPE}
    ${SOURCES}
    ${HEADERS}
)

# Define compiler preprocessor definitions
# - LOGGING_ENABLED: Enables the logging system for debugging and diagnostics
# - ACL_COMPILING_DLL: Indicates that we're building the library as a DLL/shared library
target_compile_definitions(${PROJECT_NAME} PRIVATE
        LOGGING_ENABLED ACL_COMPILING_DLL
)
