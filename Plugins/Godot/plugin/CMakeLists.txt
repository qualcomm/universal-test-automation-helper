# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

# This CMake file configures the build system for the UniversalAutomationPlugin,
# a Godot plugin designed to provide automation functionalities.
# It defines project settings, manages dependencies, and specifies build rules
# for different platforms (Windows, Android).

cmake_minimum_required(VERSION 3.25.1)

project(UniversalAutomationPlugin LANGUAGES CXX)

# Set the C++ standard to C++17, ensure it's strictly required, and disable compiler extensions.
# CXX standard to C++17 to match AutomationCoreLibrary and ensure consistent cross-project standard.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Platform-specific settings for Windows.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # Define suffixes and prefixes for static and shared libraries on Windows.
    set(CMAKE_STATIC_LIBRARY_SUFFIX .lib)
    set(CMAKE_STATIC_LIBRARY_PREFIX "")
    set(CMAKE_SHARED_LIBRARY_SUFFIX .dll)
    set(CMAKE_SHARED_LIBRARY_PREFIX "")

    # Determine the system processor architecture (x86_64 or i686).
    if (CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(CMAKE_SYSTEM_PROCESSOR x86_64)
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(CMAKE_SYSTEM_PROCESSOR i686)
    else()
        # Fallback for unknown processor types.
        set(CMAKE_SYSTEM_PROCESSOR unkown)
    endif()
endif()

# Recursively gather all source (.cpp) and header (.h) files from the 'src' directory.
# These files will be compiled into the plugin.
file(GLOB_RECURSE SOURCES LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)
file(GLOB_RECURSE HEADERS LIST_DIRECTORIES NO CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/src/*.h)

# Include the AutomationCoreLibrary as an imported shared library.
add_library(AutomationCoreLibrary 
    SHARED
    IMPORTED
)

# Set properties for AutomationCoreLibrary based on the target platform.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # Windows-specific library paths.
    set_target_properties(AutomationCoreLibrary PROPERTIES
        IMPORTED_IMPLIB   ${CMAKE_CURRENT_LIST_DIR}/thirdparty/AutomationCoreLibrary/windows/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/AutomationCoreLibrary.lib
        IMPORTED_LOCATION ${CMAKE_CURRENT_LIST_DIR}/thirdparty/AutomationCoreLibrary/windows/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/AutomationCoreLibrary.dll
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Android")
    # Android-specific library paths.
    set_target_properties(AutomationCoreLibrary PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_LIST_DIR}/thirdparty/AutomationCoreLibrary/android/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/libAutomationCoreLibrary.so
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Linux-specific library paths.
    set_target_properties(AutomationCoreLibrary PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_LIST_DIR}/thirdparty/AutomationCoreLibrary/linux/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/libAutomationCoreLibrary.so
    )
endif()

# Add include directories for AutomationCoreLibrary.
# This makes its headers available for compilation.
target_include_directories(AutomationCoreLibrary INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/thirdparty/AutomationCoreLibrary/include
)

# Include godot_cpp as an imported static library.
# This is the Godot C++ binding library.
add_library(godot_cpp 
    STATIC
    IMPORTED
)

# Set properties for godot_cpp based on the target platform.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # Windows-specific library paths.
    file(GLOB IMPORTED_LIB_PATH "${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/windows/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/godot-cpp*.lib")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Android")
    # Android-specific library paths.
    file(GLOB IMPORTED_LIB_PATH "${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/android/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/libgodot-cpp*.a")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Linux-specific library paths.
    file(GLOB IMPORTED_LIB_PATH "${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/linux/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/libgodot-cpp*.a")
endif()

list(GET IMPORTED_LIB_PATH 0 IMPORTED_LIB)
set_target_properties(godot_cpp  PROPERTIES
    IMPORTED_LOCATION   ${IMPORTED_LIB}
)

# Add interface include directories for godot_cpp.
# These paths are necessary for compiling against the Godot C++ bindings.
target_include_directories(godot_cpp  INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/remote/gdextension
    ${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/remote/include
)

# Add platform-specific include directories for godot_cpp.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_include_directories(godot_cpp  INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/windows/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/gen/include
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Android")
    target_include_directories(godot_cpp  INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/android/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/gen/include
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_include_directories(godot_cpp  INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/thirdparty/godot-cpp/output/linux/${CMAKE_BUILD_TYPE}/${CMAKE_SYSTEM_PROCESSOR}/gen/include
    )
endif()

# Create the main Universal Automation Godot Plugin library as a shared library.
add_library(${PROJECT_NAME} SHARED
    ${SOURCES}
    ${HEADERS}
)

# Add private include directories for the plugin.
# These are headers used internally by the plugin.
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_LIST_DIR}/src/main/cpp/private
)

# Add public include directories for the plugin.
# These are headers exposed to users of the plugin.
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/src/main/cpp/public
)

# Windows-specific linker settings for static linking of standard libraries.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
target_link_libraries(${PROJECT_NAME} PRIVATE 
    -static
    -static-libgcc
    -static-libstdc++
)
endif()

# Link the Godot C++ binding library and AutomationCoreLibrary to the plugin.
target_link_libraries(${PROJECT_NAME} PRIVATE
    godot_cpp
    AutomationCoreLibrary
)

# Add platform-specific compile definitions for Windows.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
target_compile_definitions(${PROJECT_NAME} PUBLIC
    TYPED_METHOD_BIND # Define this macro for Godot's method binding system on Windows.
)
endif()

# Configure RPATH settings for Linux to find dependencies in the same directory
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        BUILD_WITH_INSTALL_RPATH TRUE
        SKIP_BUILD_RPATH FALSE
        INSTALL_RPATH "$ORIGIN"
        BUILD_RPATH "$ORIGIN"
        INSTALL_RPATH_USE_LINK_PATH FALSE
    )
endif()
