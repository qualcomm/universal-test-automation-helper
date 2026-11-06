/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

// Apply the task-tree plugin for visualizing task execution
plugins {
    id("com.dorongold.task-tree") version "3.0.0" apply false
}
// Apply the task-tree plugin to all subprojects if not running in CI
if ((System.getenv("CI_RUNNER") ?: "false").toLowerCase() != "true") {
    subprojects {
        apply(plugin = "com.dorongold.task-tree")
    }
}

// Register a custom build task that depends on the package task from the Plugins project which will run all dependencies
tasks.register<Task>("build") {
    group = "build"
    description = "Builds the project and packages all plugins"
    dependsOn(project(":Plugins").tasks.getByName("package"))
}