/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

// Main build file for AutomationCoreLibrary.
// This file defines top-level tasks that coordinate builds across all target platforms.

// Runs Checkstyle against Java sources per checkstyle.xml (docs/code-guidelines/java.md).
plugins {
    checkstyle
}

checkstyle {
    // maxWarnings = 0 fails the build on any violation, matching clangFormatCheck/clangTidyCheck strictness.
    configFile = file("checkstyle.xml")
    toolVersion = "10.20.2"
    maxWarnings = 0
    isIgnoreFailures = false
}

// Resolves an ambiguous guava variant (android vs jre) pulled in by Checkstyle.
configurations.named("checkstyle") {
    attributes {
        attribute(
            TargetJvmEnvironment.TARGET_JVM_ENVIRONMENT_ATTRIBUTE,
            objects.named(TargetJvmEnvironment::class.java, TargetJvmEnvironment.STANDARD_JVM)
        )
    }
}

// Sources are declared manually since this project has no Java source set of its own.
tasks.register<Checkstyle>("javaCheckStyle"){
    group = "verification"
    description = "Runs Checkstyle against Java sources (fails the build if violations are found)."

    val checkstyleConfig = file("checkstyle.xml")
    inputs.file(checkstyleConfig)

    val sourceFiles = fileTree("src/main/java"){
        include("**/*.java")
    }
    inputs.files(sourceFiles)

    source = sourceFiles
    classpath = files()
}

tasks.register<Task>("build"){
    group = "build"
    dependsOn("${project.path}:android:build")
    dependsOn("${project.path}:windows:build")
    dependsOn("${project.path}:linux:build")
    dependsOn("clangFormatCheck")
    dependsOn("clangTidyCheck")
    dependsOn("javaCheckStyle")
}

// Fails the build if C++ sources aren't formatted per .clang-format.
// Requires `clang-format` on PATH; ignore rules are read from .clang-format-ignore.
tasks.register<Exec>("clangFormatCheck"){
    group = "verification"
    description = "Checks that C++ sources match .clang-format (fails the build if not)."

    val clangFormatConfig = file(".clang-format")
    val clangFormatIgnore = file(".clang-format-ignore")

    inputs.file(clangFormatConfig)
    inputs.file(clangFormatIgnore)

    val sourceFiles = fileTree("src/main/cpp"){
        include("**/*.cpp", "**/*.h")
    }
    inputs.files(sourceFiles)

    doFirst {
        commandLine = listOf(
            "clang-format",
            "--dry-run",
            "--Werror",
            "--style=file:${clangFormatConfig.absolutePath}"
        ) + sourceFiles.files.map { it.absolutePath }
    }
}

// Reformats C++ sources in place per .clang-format. Manual-use only; not run during build.
tasks.register<Exec>("clangFormatFix"){
    group = "formatting"
    description = "Reformats C++ sources in place according to .clang-format."

    val clangFormatConfig = file(".clang-format")
    val clangFormatIgnore = file(".clang-format-ignore")

    inputs.file(clangFormatConfig)
    inputs.file(clangFormatIgnore)

    val sourceFiles = fileTree("src/main/cpp"){
        include("**/*.cpp", "**/*.h")
    }
    inputs.files(sourceFiles)

    doFirst {
        commandLine = listOf(
            "clang-format",
            "-i",
            "--style=file:${clangFormatConfig.absolutePath}"
        ) + sourceFiles.files.map { it.absolutePath }
    }
}

// Runs clang-tidy static analysis and fails the build on any diagnostic.
// Requires `clang-tidy` on PATH; only analyzes .cpp files (headers are checked transitively).
tasks.register<Exec>("clangTidyCheck"){
    group = "verification"
    description = "Runs clang-tidy static analysis/naming checks (fails the build if violations are found)."

    val clangTidyConfig = file(".clang-tidy")
    val publicIncludeDir = file("src/main/cpp/public")
    val privateHeadersDir = file("src/main/cpp/private")

    val sourceFiles = fileTree("src/main/cpp/private"){
        include("**/*.cpp")
        /* Exclude the public C API bridge — it implements the C ABI surface
         * (ACL_ prefixed names) and is intentionally exempt from the project's
         * internal C++ naming conventions. */
        exclude("automation_core_library.cpp")
    }

    inputs.file(clangTidyConfig)
    inputs.files(sourceFiles)

    doFirst {
        commandLine = listOf(
            "clang-tidy",
            "--config-file=${clangTidyConfig.absolutePath}",
            "--warnings-as-errors=*"
        ) + sourceFiles.files.map { it.absolutePath } + listOf(
            "--",
            "-std=c++17",
            "-I${publicIncludeDir.absolutePath}",
            "-I${privateHeadersDir.absolutePath}"
        )
    }
}

tasks.register<Task>("clean"){
    group = "build"
    dependsOn("${project.path}:android:clean")
    dependsOn("${project.path}:windows:clean")
    dependsOn("${project.path}:linux:clean")
}

tasks.register<Copy>("copyIncludes"){
    from(file("src/main/cpp/public"))
    into(file("output/include"))
}
