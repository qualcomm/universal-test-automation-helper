/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

// Top-level build file for the CMake Gradle Plugin.
// This file configures the build for the plugin itself.

plugins {
    `kotlin-dsl` // Enables Kotlin DSL support
    `java-gradle-plugin` // Marks this as a Gradle plugin project
    kotlin("jvm") version "1.6.21" // Match Kotlin version with Gradle 7.5 compatibility
    kotlin("plugin.serialization") version "1.6.21"
}

repositories {
    gradlePluginPortal()
    mavenCentral()
}

gradlePlugin {
    plugins {
        create("cmake") {
            // The unique ID of the plugin. This is how users apply the plugin: `id("com.qualcomm.cmake")`.
            id = "com.qualcomm.cmake"
            // The main class that implements the Gradle Plugin interface (`org.gradle.api.Plugin`).
            // This class contains the plugin's logic and task registration.
            implementationClass = "cmake.CMakePlugin"
        }
    }
}


dependencies {
    implementation("org.jetbrains.kotlinx:kotlinx-serialization-json:1.3.3")
}
