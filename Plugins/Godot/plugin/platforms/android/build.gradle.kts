/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Android build for the Godot plugin.
 * It integrates with the Android SDK, NDK, and CMake, and manages dependencies and build outputs.
 */

// Apply Android library and Kotlin Android plugins.
plugins{
    id("com.android.library") version "7.4.2"
    id("org.jetbrains.kotlin.android") version "1.8.22"
}

// Ensure evaluation of related core and Godot-specific projects.
evaluationDependsOn(":AutomationCoreLibrary")
evaluationDependsOn(":AutomationCoreLibrary:android")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp:android")

// Define output directory and build types.
val outputDir = "${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/output/android"
val buildTypes = listOf("Debug", "RelWithDebInfo")

android {
    namespace = "com.qualcomm.qti.automation.godot"
    compileSdk = 33
    ndkVersion = "25.1.8937393"
    buildToolsVersion = "35.0.0"

    sourceSets["main"].java {
        // Kotlin source directory
        srcDirs("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/src/main/kotlin")
    }
    sourceSets["main"].assets {
        // Assets directory for the GDExtension file to be bundled in the AAR
        srcDirs("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/src/main/assets")
    }

    defaultConfig {
        setProperty("archivesBaseName", "UniversalAutomationPlugin") // Base name for generated AAR.
        ndk{
            abiFilters += listOf("arm64-v8a") // Only build for ARM64 v8a.
        }
        minSdk = 26
        targetSdk = 33
    }

    externalNativeBuild {
        cmake {
            version = "3.25.1"
            path = file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/CMakeLists.txt")
        }
    }

    packagingOptions {
        doNotStrip.add("**/*.so")
    }

    buildTypes {
        getByName("release") {
            isMinifyEnabled = true
            proguardFiles(getDefaultProguardFile("proguard-android.txt"), "proguard-rules.pro")
            multiDexKeepProguard = file("multidex-config.pro")
        }
    }
}

dependencies {
    implementation("androidx.startup:startup-runtime:1.1.1")
    // Godot Android library dependency for GodotPlugin base class
    implementation("org.godotengine:godot:4.4.1.stable") // Use the Godot version you are targeting
}

// Task to copy the gdextension template into the AAR's assets
tasks.register<Copy>("copyGDExtensionToAARAssets") {
    file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/src/main/assets/addons/universal-automation").mkdirs() // Ensure assets directory exists
    from("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/universal-automation.gdextension.template")
    into("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/src/main/assets/addons/universal-automation")
    rename { fileName -> "plugin.gdextension" }
}

// Register tasks to copy AutomationCoreLibrary dependencies for different build types.
for(currentBuildType in buildTypes){
    tasks.register<Copy>("copy${currentBuildType}Dependencies"){
        // Only execute if not running in CI.
        if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
            inputs.files(project(":AutomationCoreLibrary:android").tasks.getByName("build"))
        }

        into(file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/thirdparty/AutomationCoreLibrary/android/${currentBuildType}"))
        from(file("${project(":AutomationCoreLibrary").projectDir}/output/android/native/${currentBuildType}")){
            setIncludeEmptyDirs(false)
        }

        finalizedBy(project(":Plugins:Godot:UniversalAutomationPlugin").tasks.getByName("copyIncludeDependencies"))
    }
}

// Register a custom task to copy build outputs (AAR) to a designated directory.
tasks.register<Copy>("copyOutput"){
    group = "build"
    into("$outputDir")
    from("build/outputs/aar"){
        into("aar")
    }
    dependsOn("assemble") // Ensure 'assemble' task runs first.
}

// Register a custom task to clean generated build artifacts and directories.
tasks.register<Delete>("cleanOutput"){
    group = "build"
    description = "Deletes the build directory."
    delete(outputDir) // Delete custom output directory.
    delete(".cxx") // Delete CMake build intermediates.
}

// Configure task dependencies after the project has been evaluated.
afterEvaluate {
    tasks.named("build").configure {
        dependsOn("copyOutput")
    }
    tasks.named("clean").configure {
        dependsOn("cleanOutput")
    }
    // Configure pre-build tasks to depend on copying AutomationCoreLibrary and godot-cpp builds.
    tasks.named("preReleaseBuild").configure {
        dependsOn(tasks.getByName("copyRelWithDebInfoDependencies"))
        dependsOn(tasks.getByName("copyGDExtensionToAARAssets"))
    }
    tasks.named("preDebugBuild").configure {
        dependsOn(tasks.getByName("copyDebugDependencies"))
        dependsOn(tasks.getByName("copyGDExtensionToAARAssets"))
    }
    // Only execute godot-cpp builds if not running in CI.
    if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
        tasks.getByName("preReleaseBuild").dependsOn(project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp:android").tasks.getByName("buildRelWithDebInfo"))
        tasks.getByName("preDebugBuild").dependsOn(project(":Plugins:Godot:UniversalAutomationPlugin:godot-cpp:android").tasks.getByName("buildDebug"))
    }
}
