# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# CMake configuration for building AutomationCoreLibrary on Linux platforms.
# This file includes the main library CMake configuration and adds Linux-specific settings.

cmake_minimum_required(VERSION 3.25.1)

project(AutomationCoreLibrary)

set(LIBRARY_TYPE SHARED)

include(../../src/main/cpp/CMakeLists.txt NO_POLICY_SCOPE)

target_link_libraries(${PROJECT_NAME} -static-libgcc -static-libstdc++)

# Configure RPATH settings for the library to make it relocatable
set_target_properties(${PROJECT_NAME} PROPERTIES
    BUILD_WITH_INSTALL_RPATH TRUE
    SKIP_BUILD_RPATH FALSE
    INSTALL_RPATH "$ORIGIN"
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH_USE_LINK_PATH FALSE
)
