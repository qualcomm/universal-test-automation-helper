/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

tasks.register<Task>("package"){
    group = "build"
    description = "Packages all plugins."
    for(project in getChildProjects()){
        dependsOn(project.value.tasks["package"])
    }
}

tasks.register<Task>("clean"){
    group = "build"
    description = "Cleans all plugin build directories."
    for(project in getChildProjects()){
        dependsOn(project.value.tasks["clean"])
    }
}
