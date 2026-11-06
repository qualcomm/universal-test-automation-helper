/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Windows build for AutomationCoreLibrary.
 * It integrates CMake for C++ compilation and manages build artifacts.
 * 
 * Key features:
 * - Applies the custom CMake plugin for native code compilation
 * - Configures both Debug and Release build types
 * - Sets up proper output paths for compiled libraries
 * - Ensures header files are copied to the output directory
 * - Targets Windows x86_64 architecture
 */

// Apply the custom CMake plugin.
plugins{
    id("com.qualcomm.cmake")
}

// Ensure this project's evaluation depends on the main AutomationCoreLibrary project.
evaluationDependsOn(":AutomationCoreLibrary")

cmake{
    path = "${project.projectDir}/CMakeLists.txt"
    output = "${project(":AutomationCoreLibrary").projectDir}/output"
    source = "${project(":AutomationCoreLibrary").projectDir}/src/main/cpp"
    val buildTypes = listOf("Debug", "Release")
    for(currentBuildType in buildTypes){
        configuration(currentBuildType){
            buildType = currentBuildType
            targetSystem = "windows"
            targetSystemProcessor = "x86_64"
            arguments = "-DLIBRARY_TYPE:STRING=SHARED" // CMake argument to build shared library.
        }
    }
}

// Configure task dependencies after the project has been evaluated.
afterEvaluate {
    val buildTypes = listOf("Debug", "Release")
    for(currentBuildType in buildTypes){
        // Make build tasks depend on 'copyIncludes' from the main AutomationCoreLibrary project.
        tasks.getByName("buildCMake${currentBuildType}").finalizedBy(project(":AutomationCoreLibrary").tasks.getByName("copyIncludes"))
    }
}
