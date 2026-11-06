/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file configures the Godot plugin's general build settings.
 * It primarily defines tasks for managing include dependencies.
 */

// Register a task to copy include dependencies from AutomationCoreLibrary.
tasks.register<Copy>("copyIncludeDependencies"){
    from(file("${project(":AutomationCoreLibrary").projectDir}/output/include"))
    into(file("thirdparty/AutomationCoreLibrary/include"))
}