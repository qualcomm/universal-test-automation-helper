# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# CMake Toolchain File for Linux x86_64 target on Linux host.
# This file is used by CMake to configure a build system for native Linux applications
# targeting the x86_64 architecture.

# Informative message for debugging purposes, showing which toolchain file is being used.
MESSAGE(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")

# Specifies the target system name as Linux.
set(CMAKE_SYSTEM_NAME Linux)
# Specifies the target system processor architecture.
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# For native compilation, we use the system's default compilers.
# These are typically provided by the system's package manager.
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)

# Set default compiler flags for better optimization and standards compliance.
# TODO(AS): Define better style guidelines to prevent type shadowing, ignoring warnings for now.
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -march=x86-64 -Wno-changes-meaning")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=x86-64 -Wno-changes-meaning")

# Add preprocessor definitions commonly used for Linux development.
add_compile_definitions(
  __linux__           # Defined for Linux operating system
  __x86_64__          # Defined for x86_64 architecture
  __LP64__            # Defined for 64-bit long pointer systems
  _POSIX_C_SOURCE=200809L  # POSIX.1-2008 compliance
  _GNU_SOURCE         # Enable GNU extensions
  _LARGEFILE64_SOURCE # Support for large files
  _FILE_OFFSET_BITS=64 # Use 64-bit file offsets by default
)

# Add configuration-specific compile definitions
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_compile_definitions(NDEBUG) # Disable assertions in Release builds
endif()
