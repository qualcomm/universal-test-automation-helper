# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# CMake Toolchain File for Windows x86_64 target using MSVC compiler on Windows host.
# This file configures CMake for building Windows applications with the Microsoft Visual C++ compiler (MSVC).
# It assumes the environment (e.g., PATH, INCLUDE, LIB) is already set up by a Visual Studio command prompt
# or by running `vcvarsall.bat`.

# Informative message for debugging purposes, showing which toolchain file is being used.
MESSAGE(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")

# Target system definitions for Windows with AMD64 architecture.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64) # Specifies AMD64 for 64-bit applications with MSVC

# Define the compilers by resolving environment variables.
# These environment variables (CC, CXX, RC) are typically set by the Visual Studio `vcvarsall.bat` script.
file(TO_CMAKE_PATH "$ENV{CC}" CMAKE_C_COMPILER)     # C compiler (cl.exe)
file(TO_CMAKE_PATH "$ENV{CXX}" CMAKE_CXX_COMPILER)   # C++ compiler (cl.exe)
file(TO_CMAKE_PATH "$ENV{RC}" CMAKE_RC_COMPILER)     # Resource compiler (rc.exe)

# Append target flags to existing C and C++ flags.
# This ensures compilation for the specific Windows target architecture.
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -target x86_64-pc-windows-msvc")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -target x86_64-pc-windows-msvc")

# Set runtime library to MD (DLL runtime)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

# Force MD/MDd runtime for all configurations
foreach(flag_var
    CMAKE_C_FLAGS CMAKE_C_FLAGS_DEBUG CMAKE_C_FLAGS_RELEASE
    CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_DEBUG CMAKE_CXX_FLAGS_RELEASE)
    if(${flag_var} MATCHES "/MT")
        string(REGEX REPLACE "/MT" "/MD" ${flag_var} "${${flag_var}}")
    endif()
endforeach()

# Add common preprocessor definitions for Windows development with MSVC.
add_compile_definitions(
  _WIN32                # Defined for both 32-bit and 64-bit Windows applications.
  _WIN64                # Defined specifically for 64-bit Windows applications.
  _WINDOWS
  UNICODE               # Enables Unicode support for string literals and Windows API calls.
  _UNICODE              # Another definition for Unicode support.
  _CRT_SECURE_NO_WARNINGS # Suppresses warnings for potentially insecure C runtime functions (e.g., fopen, strcpy).
  _SCL_SECURE_NO_WARNINGS # Suppresses warnings related to the Standard C++ Library's security checks.
  NOMINMAX              # Prevents conflicts with `min` and `max` macros defined in Windows headers.
)

# Add configuration-specific compile definitions
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_compile_definitions(_ITERATOR_DEBUG_LEVEL=0) # Optimizes iterator debugging for Release builds.
endif()
