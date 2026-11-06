/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Android build for godot-cpp,
 * the C++ bindings for Godot Engine. It uses CMake for native compilation.
 */

// Apply the custom CMake plugin.
plugins{
    id("com.qualcomm.cmake")
}

// Ensure evaluation depends on the main godot-cpp project.
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp")

val buildTypes = listOf("Debug", "RelWithDebInfo") // Define build types.

cmake{
    path = "${project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp").projectDir}/remote/CMakeLists.txt"
    source = "${project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp").projectDir}/remote/src"
    output = "${project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp").projectDir}/output"
    for(currentBuildType in buildTypes){
        configuration(currentBuildType){
            buildType = currentBuildType
            targetSystem = "android"
            targetSystemProcessor = "aarch64"
            val devBuild = listOf("Debug", "RelWithDebInfo").contains(buildType) // Check if it's a development build.
            arguments = "-DGODOTCPP_TARGET:STRING=template_${buildType.toLowerCase()} -DGODOTCPP_DEV_BUILD:BOOL=${devBuild} -DGODOTCPP_DEBUG_CRT:BOOL=${devBuild} -DANDROID_PLATFORM=26 -DANDROID_STL=c++_static"
            artifact("gen/include")
        }
    }
}

// Configure task dependencies after the project has been evaluated.
afterEvaluate{
    // Register tasks to copy built binaries and generated headers for each build type.
    for(currentBuildType in buildTypes){
        tasks.getByName("configureCMake${currentBuildType}").dependsOn(project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp").tasks.getByName("getSource"))
    }
}
