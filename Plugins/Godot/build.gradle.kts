/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

// Main build file for the Godot plugin.
// This file defines tasks for packaging and preparing the Godot addon.

evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:windows")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:linux")
evaluationDependsOn(":Plugins:Godot:UniversalAutomationPlugin:android")

tasks.register<Zip>("package"){
    inputs.files(tasks["prepareAddon"])
    group = "build"
    description = "Packages the Godot addon into a zip file."
    from("Sample Project/addons/universal-automation") {
        into("universal-automation")
    }
    destinationDir = file("output")
    archiveName = "UniversalAutomation.zip"
    exclude(".gitignore")
}

// Task to copy the gdextension template to the Godot Sample Project for editor/Windows use
tasks.register<Copy>("copyGDExtensionToSampleProject") {
    group = "build"
    description = "Copies the universal-automation.gdextension.template to the Godot Sample Project's addons folder"
    from(project(":Plugins:Godot:UniversalAutomationPlugin").file("universal-automation.gdextension.template"))
    into(file("Sample Project/addons/universal-automation"))
    rename { fileName -> "plugin.gdextension" }
}

tasks.register<Copy>("prepareAddon"){
    description = "Prepares the Godot addon by copying necessary files."
    if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
        inputs.files(project(":AutomationCoreLibrary:windows").tasks["buildRelease"])
        inputs.files(project(":AutomationCoreLibrary:windows").tasks["buildDebug"])
        inputs.files(project(":Plugins:Godot:UniversalAutomationPlugin:windows").tasks["buildRelease"])
        inputs.files(project(":Plugins:Godot:UniversalAutomationPlugin:windows").tasks["buildDebug"])
        //TODO(AS): Implement Windows -> Linux crosscompile or properly implement a check for preventing crosscompilation from windows
        if (!System.getProperty("os.name").toLowerCase().contains("windows")) {
            inputs.files(project(":AutomationCoreLibrary:linux").tasks["buildRelease"])
            inputs.files(project(":AutomationCoreLibrary:linux").tasks["buildDebug"])
            inputs.files(project(":Plugins:Godot:UniversalAutomationPlugin:linux").tasks["buildRelease"])
            inputs.files(project(":Plugins:Godot:UniversalAutomationPlugin:linux").tasks["buildDebug"])
        }
        inputs.files(project(":AutomationCoreLibrary:android").tasks["build"])
        inputs.files(project(":Plugins:Godot:UniversalAutomationPlugin:android").tasks["build"])
    }

    into("Sample Project/addons/universal-automation/.bin")
    from(file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/output/android/aar")){
        into("android")
    }
    from(file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/output/windows")){
        into("windows")
    }
    from(file("${project(":Plugins:Godot:UniversalAutomationPlugin").projectDir}/output/linux")){
        into("linux")
    }
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/aar"){
        into("android")
    }
    from(file("${project(":AutomationCoreLibrary").projectDir}/output/windows")){
        into("windows")
    }
    from(file("${project(":AutomationCoreLibrary").projectDir}/output/linux")){
        into("linux")
    }
    setIncludeEmptyDirs(false)
    dependsOn("copyGDExtensionToSampleProject")
}

// Load local.properties to allow per-developer overrides of properties like godotEditorPath.
val localProperties = java.util.Properties()
val localPropertiesFile = file("local.properties")
if (localPropertiesFile.exists()) {
    localPropertiesFile.inputStream().use { localProperties.load(it) }
}

tasks.register<Exec>("packageSample") {
    group = "build"
    description = "Exports the Godot sample project as an Android APK using the Godot editor CLI."
    dependsOn("copyGDExtensionToSampleProject")
    val godotPath = localProperties.getProperty("godotEditorPath")
    if (godotPath == null || godotPath.isEmpty()) {
        throw GradleException("'godotEditorPath' is not set. Define it in local.properties.")
    }
    val androidSdkPath  = localProperties.getProperty("godotAndroidSdkPath")
    val javaHomePath    = localProperties.getProperty("godotJavaHomePath")
    // Override APPDATA so Godot reads its editor settings from the project-local
    // appdata_settings/Godot/ directory instead of %APPDATA%\Godot\.
    // That settings file has no java_sdk_path / android_sdk_path entries, so Godot
    // falls back to JAVA_HOME and ANDROID_HOME which we set explicitly below.
    val godotAppDataPath = localProperties.getProperty("godotAppDataPath") ?: file("local/appdata_settings").absolutePath
    if (godotAppDataPath != null) { environment("APPDATA", godotAppDataPath) }
    if (androidSdkPath  != null) { environment("ANDROID_SDK_ROOT", androidSdkPath); environment("ANDROID_HOME", androidSdkPath) }
    if (javaHomePath    != null) { environment("JAVA_HOME", javaHomePath) }
    val outputApk = file("output/sample/UniversalAutomationSample.apk")
    doFirst {
        outputApk.parentFile.mkdirs()
        // Ensure the fake APPDATA/Godot directory exists so Godot can write its settings there.
        if (godotAppDataPath != null) { file("$godotAppDataPath/Godot").mkdirs() }
    }
    commandLine(
        godotPath,
        "--headless",
        "--verbose",
        "--debug-methods",
        "--install-android-build-template",
        "--path", file("Sample Project").absolutePath,
        "--export-debug", "Android",
        outputApk.absolutePath
    )
}

tasks.register<Delete>("clean"){
    group = "build"
    description = "Deletes the build directory."
    delete("output")
    delete("local")
    delete("Sample Project/addons/universal-automation/.bin")
}
