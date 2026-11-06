# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

cmake_minimum_required(VERSION 3.25.1)

project(AutomationCoreLibrary)

set(LIBRARY_TYPE SHARED)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/.cxx/out/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR})

include(../../src/main/cpp/CMakeLists.txt NO_POLICY_SCOPE)

find_library(log-lib
    log
)
target_link_libraries(${PROJECT_NAME}
    ${log-lib}
)