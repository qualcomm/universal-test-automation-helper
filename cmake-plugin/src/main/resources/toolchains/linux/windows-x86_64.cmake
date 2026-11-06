# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# CMake Toolchain File for Windows x86_64 target using MinGW-w64 on Linux host.
# This file configures CMake for cross-compilation of Windows applications from a Linux environment,
# utilizing the MinGW-w64 toolchain.

# Informative message for debugging purposes, showing which toolchain file is being used.
MESSAGE(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")

# Specifies the target system name as Windows.
set(CMAKE_SYSTEM_NAME Windows)
# Specifies the target system processor architecture.
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Define the cross-compilers for C, C++, and Resource files.
# These are typically provided by a MinGW-w64 cross-toolchain installation.
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc-posix)
set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++-posix)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)

# Define the root path where CMake should search for target environment dependencies (libraries, headers).
# It first checks the MINGW64_ROOT environment variable, falling back to a common system-wide path.
# Users should set MINGW64_ROOT to their MinGW-w64 installation directory if it differs from the default.
if(NOT DEFINED ENV{MINGW64_ROOT})
    set(MINGW_INSTALL_ROOT "/usr/x86_64-w64-mingw32")
    message(STATUS "MINGW64_ROOT environment variable not set. Using default: ${MINGW_INSTALL_ROOT}")
else()
    file(TO_CMAKE_PATH "$ENV{MINGW64_ROOT}" MINGW_INSTALL_ROOT)
    message(STATUS "Using MINGW64_ROOT from environment: ${MINGW_INSTALL_ROOT}")
endif()
set(CMAKE_FIND_ROOT_PATH ${MINGW_INSTALL_ROOT})

# Configure CMake's find modes for cross-compilation:
# - PROGRAMS: Never search for executables in the target directories (only host executables are relevant).
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
# - LIBRARY/INCLUDE: Only search for libraries and headers in the target directories specified by CMAKE_FIND_ROOT_PATH.
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# Add preprocessor definitions commonly used for Windows development with MinGW-w64.
add_compile_definitions(
  _WIN32                # Defined for 32-bit and 64-bit Windows applications
  _WIN64                # Defined specifically for 64-bit Windows applications
  _WINDOWS
  UNICODE               # Enables Unicode support in Windows API calls
  _UNICODE              # Another definition for Unicode support
  _CRT_SECURE_NO_WARNINGS # Suppresses warnings about insecure CRT functions (e.g., fopen, strcpy)
  _SCL_SECURE_NO_WARNINGS # Suppresses warnings about insecure STL functions
  NOMINMAX              # Prevents min/max macros from conflicting with std::min/std::max in Windows headers
  __MINGW32__           # Defined when compiling with MinGW (both 32-bit and 64-bit)
  __MINGW64__           # Defined when compiling with MinGW-w64
)

# Add configuration-specific compile definitions
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_compile_definitions(_ITERATOR_DEBUG_LEVEL=0) # Optimizes iterator debugging for Release builds.
endif()
