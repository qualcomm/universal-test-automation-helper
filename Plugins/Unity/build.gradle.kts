/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

evaluationDependsOn(":AutomationCoreLibrary")
evaluationDependsOn(":AutomationCoreLibrary:windows")
evaluationDependsOn(":AutomationCoreLibrary:android")

tasks.register<Tar>("package"){
    dependsOn("packagePerformanceMetrics")
    inputs.files(tasks["copyDependencies"])
    group = "build"
    description = "Packages the Unity automation plugin."
    from("com.qualcomm.qti.automation")
    into("package")
    destinationDir = file("output")
    archiveName = "com.qualcomm.qti.automation.tar.gz"
    compression = Compression.GZIP
    exclude(".gitignore")
}

tasks.register<Tar>("packagePerformanceMetrics"){
    inputs.files(tasks["copyDependencies"])
    group = "build"
    description = "Packages Performance metrics dependency."
    from("com.qualcomm.qti.performancemetrics")
    into("package")
    destinationDir = file("output")
    archiveName = "com.qualcomm.qti.performancemetrics.tar.gz"
    compression = Compression.GZIP
    exclude(".gitignore")
}

tasks.register<Copy>("copyDependencies"){
    description = "Copies dependencies for the Unity plugin."
    if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
        inputs.files(project(":AutomationCoreLibrary:windows").tasks["buildRelease"])
        inputs.files(project(":AutomationCoreLibrary:android").tasks["build"])
    }
    into("com.qualcomm.qti.automation/Runtime/Core/Libraries")
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/aar"){
        include("*-release*")
        into("android")
    }

    from("${project(":AutomationCoreLibrary").projectDir}/output/windows/Release/x86_64"){
        include("*.dll")
        into("win64")
    }
}

// Load local.properties to allow per-developer overrides of properties like unityEditorPath.
val localProperties = java.util.Properties()
val localPropertiesFile = file("local.properties")
if (localPropertiesFile.exists()) {
    localPropertiesFile.inputStream().use { localProperties.load(it) }
}

tasks.register<Exec>("packageSample") {
    group = "build"
    description = "Builds the Unity sample project as an Android APK using the Unity editor CLI."
    val unityPath = localProperties.getProperty("unityEditorPath")
    if (unityPath == null || unityPath.isEmpty()) {
        throw GradleException("'unityEditorPath' is not set. Define it in local.properties.")
    }
    val outputApk = file("output/sample/UniversalAutomationSample.apk")
    doFirst { outputApk.parentFile.mkdirs() }
    commandLine(
        unityPath,
        "-batchmode", "-quit",
        "-projectPath", file("Sample Project").absolutePath,
        "-buildTarget", "Android",
        "-executeMethod", "BuildScript.BuildAndroid",
        "-outputPath", outputApk.absolutePath,
        "-logFile", file("output/sample/unity_build.log").absolutePath
    )
}

tasks.register<Delete>("clean"){
    group = "build"
    description = "Deletes the build directory."
    delete("output")
}
