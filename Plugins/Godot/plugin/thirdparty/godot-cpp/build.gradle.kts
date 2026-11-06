/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

/*
 * This Gradle file manages the godot-cpp source code acquisition and build process.
 * It provides tasks to download, update, and clean the Godot C++ bindings from GitHub.
 */

val downloadDir = file("remote")

// Register a task to get/update the godot-cpp source code from its Git repository.
tasks.register<Exec>("getSource"){
    description = "Gets/updates the godot-cpp source code from its Git repository."
    val godotVersion = "godot-4.4.1-stable"
    var gitCommand = ""
    if(!file(downloadDir).exists() || !file("$downloadDir/.git").exists()){
        dependsOn("cleanSource")
        // If the directory doesn't exist, clone the repository.
        gitCommand = "git clone --recurse-submodules https://github.com/godotengine/godot-cpp.git -b ${godotVersion} ${downloadDir}"
    }
    else{
        // If the directory exists, clean, fetch, and switch to the target branch.
        workingDir = file(downloadDir) // Set working directory for the Git commands.
        gitCommand = "git clean -f && git fetch && git switch ${godotVersion} --detach"
    }
    val hostOsName = System.getProperty("os.name").toLowerCase()
    when{
        // Command to run on Windows host.
        hostOsName.contains("windows") -> commandLine("cmd", "/c", "${gitCommand}")

        // Command to run on Linux host.
        hostOsName.contains("linux") -> commandLine("/bin/bash","-c","${gitCommand}")
        else -> {
            // Log an error if the operating system is not supported.
            logger.error("Os not supported")
        }
    }
    outputs.dir(downloadDir)
}

tasks.register<Delete>("cleanSource"){
    description = "Deletes the clone directory."
    delete(downloadDir)
}
