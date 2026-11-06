# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# CMake Toolchain File for Android ARM64 (aarch64) target on Windows host.
# This file is used by CMake to configure a build system for Android applications
# targeting the ARM64 architecture, leveraging the Android NDK from a Windows environment.

# Informative message for debugging purposes, showing which toolchain file is being used.
MESSAGE(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")

# Specifies the Android Application Binary Interface (ABI) for the target.
# "arm64-v8a" refers to 64-bit ARMv8-A architecture.
set(ANDROID_ABI "arm64-v8a")

# Converts the NDK_ROOT environment variable (expected to be set by the user)
# to a CMake-compatible path. NDK_ROOT points to the Android NDK installation directory.
file(TO_CMAKE_PATH "$ENV{NDK_ROOT}" NDK_ROOT)

# Includes the official Android CMake toolchain file provided by the NDK.
# This file sets up all necessary compiler flags, paths, and build configurations
# for Android development.
include(${NDK_ROOT}/build/cmake/android.toolchain.cmake)

# Adds preprocessor definitions required for Android development and specific ARM architecture.
add_compile_definitions(
  ANDROID         # General Android platform definition
  __ANDROID__     # Another general Android platform definition
  __ARM_ARCH_8A__ # Targeting ARMv8-A architecture
  __aarch64__     # Targeting 64-bit ARM architecture
  __USE_POSIX     # For POSIX compatibility, ensuring standard C library functions are available
)
