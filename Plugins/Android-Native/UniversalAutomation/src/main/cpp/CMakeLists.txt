# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# Universal Automation Android Library CMake Configuration

cmake_minimum_required(VERSION 3.25.1)

project(UniversalAutomationWrapper)

# Set the C++ standard to C++17, ensure it's strictly required, and disable compiler extensions.
# Matches AutomationCoreLibrary to ensure consistent cross-project standard.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set the output directory for the compiled library
# This places the output in a platform and build-type specific subdirectory
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/.cxx/out/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR})

# Recursively gather all source (.cpp) and header (.h) files from the source directories
file(GLOB_RECURSE SOURCES LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/private/*.cpp)
file(GLOB_RECURSE HEADERS LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/public/*.h)

# Create the universal automation library with the specified source and header files
# This library provides a platform-specific interface to the core automation functionality for android native
add_library(${CMAKE_PROJECT_NAME} SHARED
    ${SOURCES}
    ${HEADERS}
)

# Include public headers for the universal automation library
include_directories(
    ${CMAKE_CURRENT_LIST_DIR}/public
)

# Import the AutomationCoreLibrary as a shared library dependency
# This allows the wrapper to call into the core automation functionality
add_library(AutomationCoreLibrary 
    SHARED 
    IMPORTED
)

# Set the location of the imported AutomationCoreLibrary
# This points to the pre-built library file for the current build configuration
set_target_properties(AutomationCoreLibrary 
    PROPERTIES IMPORTED_LOCATION 
    ${CMAKE_CURRENT_LIST_DIR}/libraries/AutomationCoreLibrary/native/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/libAutomationCoreLibrary.so
)

# Include the AutomationCoreLibrary headers
include_directories(${CMAKE_CURRENT_LIST_DIR}/libraries/AutomationCoreLibrary/include)

# Link the Universal automation library with the AutomationCoreLibrary
# This ensures that all required symbols are resolved at link time
target_link_libraries(${CMAKE_PROJECT_NAME}
    # Link the AutomationCoreLibrary
    AutomationCoreLibrary
    # Link Android log library for logging
    log
)
