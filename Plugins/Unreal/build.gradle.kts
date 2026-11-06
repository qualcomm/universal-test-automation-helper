/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

evaluationDependsOn(":AutomationCoreLibrary")
evaluationDependsOn(":AutomationCoreLibrary:windows")
evaluationDependsOn(":AutomationCoreLibrary:android")

tasks.register<Zip>("package"){
    inputs.files(tasks["copyDependencies"])
    group = "build"
    description = "Packages the Unreal plugin."
    from("Plugins/UniversalAutomation")
    destinationDir = file("output")
    archiveName = "UniversalAutomation.zip"
    exclude("Intermediate")
    exclude("DerivedDataCache")
    exclude("Binaries")
    exclude(".gitignore")

}

tasks.register<Copy>("copyDependencies"){
    description = "Copies dependencies for the Unreal plugin."
    if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
        inputs.files(project(":AutomationCoreLibrary:windows").tasks["buildRelease"])
        inputs.files(project(":AutomationCoreLibrary:android").tasks["build"])
    }
    into("Plugins/UniversalAutomation/Source/UniversalAutomation/ThirdParty")
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/aar"){
        include("*-release*")
        into("android")
    }
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/native"){
        setIncludeEmptyDirs(false)
        include("**/RelWithDebInfo/**")
        into("android")
    }
    from("${project(":AutomationCoreLibrary").projectDir}/output/windows/Release"){
        setIncludeEmptyDirs(false)
        into("windows/Release")
    }
    from("${project(":AutomationCoreLibrary").projectDir}/output/include"){
        into("include")
    }
}

// Load local.properties to allow per-developer overrides of properties like unrealEnginePath.
val localProperties = java.util.Properties()
val localPropertiesFile = file("local.properties")
if (localPropertiesFile.exists()) {
    localPropertiesFile.inputStream().use { localProperties.load(it) }
}

fun unrealEnginePath(): String {
    val path = localProperties.getProperty("unrealEnginePath")
    if (path == null || path.isEmpty()) {
        throw GradleException("'unrealEnginePath' is not set. Define it in local.properties.")
    }
    return path
}

fun Exec.applyAndroidEnv() {
    val sdk = localProperties.getProperty("unrealAndroidSdkPath")
    val jdk = localProperties.getProperty("unrealJavaHomePath")
    val ndk = localProperties.getProperty("unrealNdkPath")
    if (sdk != null) {
        environment("ANDROID_HOME", sdk)
        environment("ANDROID_SDK_ROOT", sdk)
    }
    if (jdk != null) { environment("JAVA_HOME", jdk) }
    if (ndk != null) { environment("NDK_ROOT", ndk); environment("NDKROOT", ndk) }
}

tasks.register<Exec>("generateProjectFiles") {
    group = "build"
    description = "Generates Unreal project files."
    applyAndroidEnv()
    val buildBat = "${unrealEnginePath()}/Engine/Build/BatchFiles/Build.bat"
    commandLine(
        buildBat,
        "-project=${file("UniversalAutomationSample.uproject").absolutePath}",
        "-projectfiles", "-game", "-engine", "-progress"
    )
}

tasks.register<Exec>("buildEditorBinaries") {
    group = "build"
    description = "Builds Unreal editor binaries."
    dependsOn("generateProjectFiles")
    applyAndroidEnv()
    val buildBat = "${unrealEnginePath()}/Engine/Build/BatchFiles/Build.bat"
    commandLine(
        buildBat,
        file("UniversalAutomationSample.uproject").absolutePath,
        "UniversalAutomationSampleEditor",
        "Development",
        "Win64"
    )
}

tasks.register<Exec>("packageSample") {
    dependsOn("buildEditorBinaries")
    group = "build"
    description = "Packages the Unreal sample project for Android using UAT (BuildCookRun)."
    applyAndroidEnv()
    val runUAT = "${unrealEnginePath()}/Engine/Build/BatchFiles/RunUAT.bat"
    val outputDir = file("output/sample").absolutePath
    doFirst { file("output/sample").mkdirs() }
    commandLine(
        runUAT,
        "BuildCookRun",
        "-Project=${file("UniversalAutomationSample.uproject").absolutePath}",
        "-Target=UniversalAutomationSample",
        "-Config=Development",
        "-Platform=Android",
        "-CookFlavor=ASTC",
        "-build", "-cook", "-cookall", "-stage", "-package", "-archive",
        "-ArchiveDirectory=$outputDir",
        "-pak", "-rocket", "-prereqs", "-noP4", "-utf8output", "-nocompileeditor", "-installed", "-2019"
    )
}

tasks.register<Delete>("clean"){
    group = "build"
    description = "Deletes the build directory."
    delete("output")
}
