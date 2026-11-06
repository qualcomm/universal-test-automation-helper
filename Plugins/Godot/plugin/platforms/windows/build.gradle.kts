/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Windows build for the Godot plugin.
 * It integrates CMake for C++ compilation and manages build dependencies.
 */

// Apply the custom CMake plugin.
plugins{
    id("com.qualcomm.cmake")
}

// Ensure evaluation of related core and Godot-specific projects for Windows.
evaluationDependsOn(":AutomationCoreLibrary")
evaluationDependsOn(":AutomationCoreLibrary:windows")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp:windows")

val buildTypes = listOf("Debug", "Release") // Define build types.

cmake{
    source = "${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/src/main/cpp"
    path = "${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/CMakeLists.txt"
    output = "${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/output"
    for(currentBuildType in buildTypes){
        configuration(currentBuildType){
            buildType = currentBuildType
            targetSystem = "windows"
            targetSystemProcessor = "x86_64"
        }
    }
}

// Register tasks to copy AutomationCoreLibrary dependencies for each build type.
for(currentBuildType in buildTypes){
    tasks.register<Copy>("copy${currentBuildType}Dependencies"){
        // Only execute if not running in CI.
        if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
            inputs.files(project(":AutomationCoreLibrary:windows").tasks.getByName("build${currentBuildType}"))
        }

        into(file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/thirdparty/AutomationCoreLibrary/windows/${currentBuildType}"))
        from(file("${project(":AutomationCoreLibrary").projectDir}/output/windows/${currentBuildType}")){
            setIncludeEmptyDirs(false)
        }

        finalizedBy(project(":Plugins:Godot:UniversalAutomationPlugin").tasks.getByName("copyIncludeDependencies"))
    }

    // Configure task dependencies after the project has been evaluated.
    afterEvaluate {
        // Make 'configureCMake' tasks for each build type depend on copying AutomationCoreLibrary and godot-cpp builds.
        tasks.getByName("configureCMake${currentBuildType}").dependsOn(tasks.getByName("copy${currentBuildType}Dependencies"))
        // Only execute godot-cpp builds if not running in CI.
        if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
            tasks.getByName("configureCMake${currentBuildType}").dependsOn(project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp:windows").tasks.getByName("build${currentBuildType}"))
        }
    }
}
