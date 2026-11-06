/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */


buildscript {
    repositories {
        mavenCentral()
        maven("https://repo.gradle.org/gradle/libs-releases")
    }
    dependencies {
        classpath("org.gradle:gradle-tooling-api:9.4.0")
    }
}

// Now the build script itself can import Tooling API types:
import org.gradle.tooling.GradleConnector
import org.gradle.tooling.ProjectConnection

evaluationDependsOn(":AutomationCoreLibrary")
evaluationDependsOn(":AutomationCoreLibrary:windows")
evaluationDependsOn(":AutomationCoreLibrary:android")

tasks.register<Zip>("package"){
    inputs.files(tasks["buildLibrary"])
    group = "build"
    description = "Packages the native plugin with its dependencies."
    from("UniversalAutomation/build/outputs/aar")
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/aar")
    destinationDir = file("output")
    archiveName = "UniversalAutomation.zip"
}

tasks.register<Task>("buildLibrary"){
    inputs.files(project.tasks["copyDependencies"])

    doLast {
        val targetDir = file("UniversalAutomation")

        val connector = GradleConnector.newConnector()
            .forProjectDirectory(targetDir)
            .useBuildDistribution()

        connector.connect().use { connection ->
            val launcher = connection.newBuild()
            launcher.forTasks("build")
            launcher.setStandardOutput(System.out)
            launcher.setStandardError(System.err)
            launcher.run()
        }
    }

}

tasks.register<Copy>("copyDependencies"){
    description = "Copies dependencies for the Unreal plugin."
    if((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true"){
        inputs.files(project(":AutomationCoreLibrary:windows").tasks["buildRelease"])
        inputs.files(project(":AutomationCoreLibrary:android").tasks["build"])
    }
    into("UniversalAutomation/src/main/cpp/libraries/AutomationCoreLibrary")
    from("${project(":AutomationCoreLibrary").projectDir}/output/android/native"){
        setIncludeEmptyDirs(false)
        into("native")
    }
    from("${project(":AutomationCoreLibrary").projectDir}/output/include"){
        into("include")
    }
}

tasks.register<Task>("buildSample") {
    group = "build"
    description = "Builds the Android sample APK using the Gradle Tooling API."
    doLast {
        val targetDir = file("UniversalAutomationSample")
        val connector = GradleConnector.newConnector()
            .forProjectDirectory(targetDir)
            .useBuildDistribution()
        connector.connect().use { connection ->
            connection.newBuild()
                .forTasks("assembleDebug")
                .setStandardOutput(System.out)
                .setStandardError(System.err)
                .run()
        }
    }
}

tasks.register<Copy>("packageSample") {
    dependsOn("buildSample")
    group = "build"
    description = "Copies the Android sample APK to the output directory."
    from("UniversalAutomationSample/app/build/outputs/apk/debug") {
        include("*.apk")
        rename { "UniversalAutomationSample.apk" }
    }
    into("output/sample")
}

tasks.register<Delete>("clean"){
    group = "build"
    description = "Deletes the build directory."
    delete("output")
}
