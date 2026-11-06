/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/* Universal Automation Plugin - Gradle Settings Configuration
 * 
 * This settings file configures the multi-project build structure for the Universal Automation Plugin,
 * which provides automation capabilities across multiple platforms and game engines.
 * 
 * The build includes:
 * - Core automation libraries for Android and Windows platforms
 * - Game engine plugins for Godot, Unreal Engine, and Unity
 * - Platform-specific components and native code integration
 * 
 * For more information on multi-project builds, see:
 * https://docs.gradle.org/8.13/userguide/multi_project_builds.html
 */

// Configure plugin repositories for build script dependencies
pluginManagement {
    repositories {
        gradlePluginPortal()  // Official Gradle plugin repository
        google()              // Google's Maven repository (Android plugins)
        mavenCentral()        // Maven Central repository
    }
}

// Configure dependency resolution strategy and repositories
dependencyResolutionManagement {
    // Enforce centralized repository management - fail if projects declare their own repositories
    repositoriesMode.set(RepositoriesMode.FAIL_ON_PROJECT_REPOS)
    repositories {
        google()        // Google's Maven repository (Android dependencies)
        mavenCentral()  // Maven Central repository (general dependencies)
    }
}

/**
 * Include the CMake plugin as a composite build.
 * This enables native code compilation using CMake for cross-platform C/C++ components.
 * The CMake plugin handles the build configuration for native libraries used across platforms.
 */
includeBuild("./cmake-plugin")

rootProject.name = "Universal Automation Plugin"

/**
 * Helper function to include a multi-platform subproject in the build.
 * 
 * This function simplifies the inclusion of projects that support multiple platforms
 * by automatically setting up the main project and its platform-specific variants.
 * 
 * Expected project structure:
 * ```
 * root/
 * ├── build.gradle.kts          # Main project build script
 * └── platforms/
 *     ├── android/
 *     │   └── build.gradle.kts   # Android-specific build script
 *     └── windows/
 *         └── build.gradle.kts   # Windows-specific build script
 * ```
 * 
 * @param path The relative path to the project directory from the root project
 * @param name The base name of the project (creates subprojects as "name:platform")
 * @param platforms List of platform names to include (e.g., ["android", "windows"])
 */
fun includeProject(path: String, name: String, platforms: List<String> = listOf()) {
    include("${name}")
    project("${name}").projectDir = file("$path")
    platforms.forEach { 
        include("${name}:${it}") 
        project("${name}:${it}").projectDir = file("$path/platforms/${it}")
    }
}

// ================================================================================================
// PROJECT INCLUSIONS
// ================================================================================================

// Core Libraries
// --------------
// Main automation library with cross-platform implementations for Android and Windows
includeProject("Libraries/AutomationCoreLibrary", ":AutomationCoreLibrary", listOf("android", "windows", "linux"))

// Game Engine Plugins
// -------------------
// Android Native integration
includeProject("Plugins/Android-Native", ":Plugins:Android-Native")

// Godot Engine integration
includeProject("Plugins/Godot", ":Plugins:Godot")
// Main Godot plugin with platform-specific builds for Android and Windows
includeProject("Plugins/Godot/plugin", ":Plugins:Godot:UniversalAutomationPlugin", listOf("android", "windows", "linux"))
// Godot C++ bindings for native code integration
includeProject("Plugins/Godot/plugin/thirdparty/godot-cpp", ":Plugins:Godot:UniversalAutomationPlugin:godot-cpp", listOf("android", "windows", "linux"))

// Unreal Engine integration plugin
includeProject("Plugins/Unreal", ":Plugins:Unreal")

// Unity Engine integration plugin
includeProject("Plugins/Unity", ":Plugins:Unity")
