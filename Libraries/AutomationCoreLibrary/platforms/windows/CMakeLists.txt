# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

cmake_minimum_required(VERSION 3.25.1)

project(AutomationCoreLibrary)

set(CMAKE_STATIC_LIBRARY_SUFFIX .lib)
set(CMAKE_STATIC_LIBRARY_PREFIX "")
set(CMAKE_SHARED_LIBRARY_SUFFIX .dll)
set(CMAKE_SHARED_LIBRARY_PREFIX "")

if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(TARGET_ARCHITECTURE x86_64)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(TARGET_ARCHITECTURE i686)
else()
    set(TARGET_ARCHITECTURE unkown)
endif()

set(LIBRARY_TYPE SHARED)

include(../../src/main/cpp/CMakeLists.txt NO_POLICY_SCOPE)

target_link_libraries(${PROJECT_NAME} -static-libgcc -static-libstdc++ -static)
