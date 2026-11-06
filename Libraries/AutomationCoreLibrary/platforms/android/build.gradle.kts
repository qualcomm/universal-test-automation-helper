/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Android library build for AutomationCoreLibrary.
 * It handles Android-specific settings, NDK, CMake integration, and build tasks.
 */

// Ensure this project's evaluation depends on the main AutomationCoreLibrary project.
evaluationDependsOn(":AutomationCoreLibrary")

plugins{
    id("com.android.library") version "7.4.2"
    id("org.jetbrains.kotlin.android") version "1.8.22"
}

// Define the output directory for built artifacts.
val outputDir = "${project(":AutomationCoreLibrary").projectDir}/output/android"

android {
    namespace = "com.qualcomm.qti.automation.qti.core"
    compileSdk = 33
    ndkVersion = "25.1.8937393"
    buildToolsVersion = "35.0.0"
    
    sourceSets {
        getByName("main") {
            manifest.srcFile("../../src/main/AndroidManifest.xml")
            java.srcDirs("../../src/main/java")
        }
    }
    
    defaultConfig {
        minSdk = 26
        targetSdk = 33
        setProperty("archivesBaseName", "AutomationCoreLibrary")
        ndk{
            abiFilters += listOf("arm64-v8a")
        }
    }

    externalNativeBuild {
        cmake {
            version = "3.25.1"
            path = file("CMakeLists.txt")
        }
    }

    // Prevent stripping of native libraries (e.g., .so files) to allow debugging.
    packagingOptions {
        doNotStrip.add("**/*.so")
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }

    buildTypes {
        getByName("release") {
            isMinifyEnabled = true
            proguardFiles(getDefaultProguardFile("proguard-android.txt"), "proguard-rules.pro")
            multiDexKeepProguard = file("multidex-config.pro")
        }
    }
}

// Register a custom task to copy build outputs to a designated directory.
tasks.register<Copy>("copyOutput"){
    group = "build"
    into("$outputDir")
    from("build/outputs/aar"){
        into("aar")
    }
    from(".cxx/out/"){
        into("native")
    }
    dependsOn("assemble")
}

// Register a custom task to clean generated build artifacts and directories.
tasks.register<Delete>("cleanOutput"){
    group = "build"
    description = "Deletes the build directory."
    delete(outputDir)
    delete(".cxx")
}

// Configure task dependencies after the project has been evaluated.
afterEvaluate {
    // Make the main 'build' task depend on 'copyOutput'.
    tasks.named("build").configure {
        dependsOn("copyOutput")
    }
    // Make the main 'clean' task depend on 'cleanOutput'.
    tasks.named("clean").configure {
        dependsOn("cleanOutput")
    }
    // Make 'copyOutput' depend on 'copyIncludes' from the main AutomationCoreLibrary project.
    tasks.named("copyOutput").configure {
        dependsOn(project(":AutomationCoreLibrary").tasks.getByName("copyIncludes"))
    }
}

dependencies {
    implementation("androidx.appcompat:appcompat:1.7.0")
    implementation("androidx.core:core:1.15.0")
    implementation("org.json:json:20250107")
    implementation("androidx.startup:startup-runtime:1.1.1")
}
