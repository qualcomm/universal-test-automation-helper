/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

// This file defines a Gradle plugin for integrating CMake-based projects into the Gradle build system.
// It provides tasks for configuring, building, and cleaning CMake projects with various build configurations
// and toolchains.
package cmake

import org.gradle.api.Plugin
import org.gradle.api.Project
import org.gradle.api.Task
import org.gradle.api.tasks.Copy
import org.gradle.api.tasks.Exec
import org.gradle.api.tasks.Delete
import org.gradle.api.NamedDomainObjectContainer
import org.gradle.api.file.CopySpec
import org.gradle.api.Action
import org.gradle.api.GradleException

import kotlinx.serialization.Serializable
import kotlinx.serialization.json.Json
import kotlinx.serialization.serializer

import java.io.File

@Serializable
data class Artifact(
    val path: String
)

@Serializable
data class TargetJson(
    val artifacts: List<Artifact>? = null
)

/**
 * Represents a single CMake build configuration.
 * Users can define multiple configurations (e.g., for different target systems, processors, or build types).
 * @param name The unique name of this build configuration.
 */
open class CMakeBuildConfiguration(val name : String){
    /**
     * Specifies the path to a custom CMake toolchain file.
     * If empty, a default toolchain based on targetSystem and targetSystemProcessor will be used.
     */
    var toolchain               = ""
    /**
     * The CMake build type (e.g., "Debug", "Release", "RelWithDebInfo", "MinSizeRel").
     * Defaults to "Debug".
     */
    var buildType               = "Debug"
    /**
     * The target system's processor architecture (e.g., "x86_64", "arm64").
     * Defaults to "x86_64".
     */
    var targetSystemProcessor   = "x86_64"
    /**
     * The target operating system (e.g., "windows", "linux", "android", "ios").
     * Defaults to "windows". This is used to select the appropriate toolchain.
     */
    var targetSystem            = "windows"
    /**
     * Additional arguments to pass directly to the CMake configure step.
     * These arguments are appended to the cmake command.
     */
    var arguments               = ""

    val artifacts = mutableListOf<String>()

    fun artifact(path: String){
        artifacts.add(path)
    }
}

/**
 * Gradle extension for the CMake plugin, accessible via `cmake { ... }` in build scripts.
 * This class allows users to configure global settings for CMake integration and define
 * multiple build configurations.
 * @param project The Gradle project this extension is applied to.
 * @param plugin The instance of the CMakePlugin.
 */
open class CMakePluginExtension(val project : Project, val plugin: CMakePlugin){
    /**
     * The path to the main CMakeLists.txt file.
     * Defaults to "CMakeLists.txt" in the project root.
     */
    var path = "CMakeLists.txt"
    /**
     * The base output directory for built binaries.
     * If empty, defaults to `build/output` within the project's build directory.
     */
    var output = ""
    /**
     * The source directory containing the CMake project's source files.
     * Defaults to "src".
     */
    var source = "src"

    /**
     * Adds a new CMake build configuration to the project.
     * For each configuration, a set of Gradle tasks (configureToolchain, configureCMake, buildCMake,
     * install, build, clean) are generated and registered.
     *
     * @param configName The unique name for this configuration (e.g., "DesktopDebug", "AndroidRelease").
     * @param action A lambda/closure to configure the [CMakeBuildConfiguration] instance.
     */
    fun configuration(configName: String, action : Action<CMakeBuildConfiguration>){
        val configuration = CMakeBuildConfiguration(configName)
        val extension = this
        
        // Execute the action to populate the configuration properties
        action.execute(configuration)

        // If no output path is specified, set a default within the project's build directory
        if(extension.output.isNullOrEmpty()){
            extension.output = "${project.layout.buildDirectory.get().asFile}/output"
        }

        // Construct a unique path segment for this configuration based on target system, build type, and processor
        val configurationPath = "${configuration.targetSystem}/${configuration.buildType}/${configuration.targetSystemProcessor}"
                
        // Define the final output directory for binaries of this specific configuration
        val configurationOutput = project.file("${extension.output}/${configurationPath}")
        // Define the build directory for intermediate CMake files and build artifacts
        val configurationBuildDir = project.file("${project.layout.buildDirectory.get().asFile}/cmake/${configurationPath}")

        // Declare outputArtifacts outside the task so it can be accessed by both buildCMakeTask and installTask
        val outputArtifacts = mutableListOf<File>()
        // Initialize toolchain file path, will be overridden if a custom toolchain is specified
        var toolchainFile = project.file("${configurationBuildDir}/toolchain.cmake")
        
        /**
         * Task to prepare and validate the CMake toolchain file for the current configuration.
         * This task either validates a custom toolchain provided by the user or
         * extracts a predefined toolchain file from the plugin's resources.
         */
        val configureToolchainTask = project.tasks.register("configureToolchain${configuration.name}", Copy::class.java) {
            description = "Configures and validates the toolchain file for ${configuration.name}."
            group = "cmake"
            
            // Handle custom toolchain case
            if (!configuration.toolchain.isNullOrEmpty()) {
                val customToolchainFile = project.file(configuration.toolchain)
                
                // Validate custom toolchain exists
                doFirst {
                    if (!customToolchainFile.exists()) {
                        throw GradleException("Custom toolchain file not found at ${customToolchainFile.absolutePath}")
                    }
                    project.logger.lifecycle("Using custom toolchain: ${customToolchainFile.absolutePath}")
                }
                
                // Set the toolchain file path for later use
                toolchainFile = customToolchainFile
                
                // For the Copy task, we need to set inputs/outputs even if we don't copy
                from(customToolchainFile)
                into(configurationBuildDir)
                
                // Skip actual copying for custom toolchain
                enabled = false
                
                // Still declare the output for task dependencies
                outputs.file(customToolchainFile)
            } 
            // Handle default toolchain case
            else {
                val pluginJar = plugin.javaClass.protectionDomain.codeSource.location
                val pluginResources = project.zipTree(pluginJar)
                
                var toolchainPath = "toolchains/${getHostSystem()}/${configuration.targetSystem}-${configuration.targetSystemProcessor}.cmake"
                
                // Check if the toolchain file exists within the plugin's resources
                if (pluginResources.matching { include(toolchainPath) }.isEmpty()) {
                    throw IllegalArgumentException(
                        "Toolchain not found for target system '${configuration.targetSystem}' " +
                        "with processor '${configuration.targetSystemProcessor}' on host '${getHostSystem()}'. "
                    )
                }
                
                // Configure the Copy task to extract the toolchain
                from(pluginResources) {
                    include(toolchainPath)
                    eachFile {
                        path = name
                    }
                    includeEmptyDirs = false
                }
                into(configurationBuildDir)
                rename("(.*)","toolchain.cmake")
                
                // Set the toolchain file path for later use
                toolchainFile = project.file("${configurationBuildDir}/toolchain.cmake")
                
                // Declare outputs for better task dependency tracking
                outputs.file(project.provider {toolchainFile})
                    
                // Log the generated toolchain
                doLast {
                    project.logger.lifecycle("Generated default toolchain: ${toolchainFile.absolutePath}")
                }
            }
            
            // Validate the toolchain file exists after task execution
            doLast {
                if (!toolchainFile.exists()) {
                    throw GradleException("Toolchain file not found at ${toolchainFile.absolutePath}")
                }
            }
        }

        /**
         * Task that configures CMake for the current configuration.
         */
        val configureCMakeTask = project.tasks.register("configureCMake${configuration.name}", Exec::class.java) {
            description = "Configures CMake for ${configuration.name}."
            group = "cmake"

            // Always depend on the toolchain task
            dependsOn(configureToolchainTask)

            // Declare source directory as an input
            inputs.dir(extension.source)

            doFirst {
                // Ensure the build directory exists before CMake runs
                configurationBuildDir.mkdirs()

                project.file("${configurationBuildDir}/.cmake/api/v1/query").mkdirs()
                project.file("${configurationBuildDir}/.cmake/api/v1/query/codemodel-v2").createNewFile()
            }

            val cmakelists = project.file(extension.path)

            // Construct the CMake command for configuration
            val cmakeCommand = """
                cmake -G Ninja 
                -S ${cmakelists.parentFile} 
                -B ${configurationBuildDir} 
                -DCMAKE_TOOLCHAIN_FILE=${toolchainFile} 
                -DCMAKE_BUILD_TYPE:STRING=${configuration.buildType} 
                ${configuration.arguments}
            """.trimIndent().replace("\n", "").split(" ").filter{ it.isNotBlank() }

            commandLine(cmakeCommand)

            outputs.dir(configurationBuildDir)
                
            // Validate the CMake configuration was successful
            doLast {
                val ninjaFile = project.file("${configurationBuildDir}/build.ninja")
                if (!ninjaFile.exists()) {
                    throw GradleException("CMake configuration failed. Build file not found at ${ninjaFile.absolutePath}")
                }
            }
        }

        /**
         * Task that builds the CMake project for a specific configuration.
         */
        val buildCMakeTask = project.tasks.register("buildCMake${configuration.name}", Exec::class.java) {
            group = "build"
            description = "Builds the CMake project for configuration ${configuration.name}."

            // Explicit dependency on configuration task
            dependsOn(configureCMakeTask)
            
            // Keep the input declarations for incremental build support
            inputs.dir(extension.source)
            
            inputs.files(configureCMakeTask)

            doFirst {

                val replyDir = File("${configurationBuildDir}/.cmake/api/v1/reply")
                val json = Json { ignoreUnknownKeys = true }

                replyDir.listFiles { _, name -> name.startsWith("target-") && name.endsWith(".json") }
                    ?.forEach { file ->
                        val content = file.readText()
                        val target = json.decodeFromString(TargetJson.serializer(), content)
                        target.artifacts?.forEach { artifact ->
                            outputArtifacts.add(project.file("${configurationBuildDir}/${artifact.path}"))
                        }
                    }

                configuration.artifacts.forEach { path ->
                    val targetFile = project.file("${configurationBuildDir}/${path}")
                    outputArtifacts.add(targetFile)
                }

                outputArtifacts.forEach { targetFile ->
                    targetFile.delete()
                }
            }

            commandLine("cmake --build ${configurationBuildDir}".split(" ").filter{ it.isNotBlank() })

            outputs.files(project.provider {outputArtifacts})
            outputs.dir(configurationOutput) // Add the output directory as an output
                
            // Validate the build produced the expected outputs and copy them to the output directory
            doLast {
                // Validate artifacts exist (skip pdb existence check since they might not be generated for some configurations)
                outputArtifacts.forEach { targetFile ->
                    if (!targetFile.name.endsWith(".pdb") && !targetFile.exists()) {
                        throw GradleException("Build failed to produce output ${targetFile.absolutePath}")
                    }
                }
                
                // Ensure output directory exists
                configurationOutput.mkdirs()
                
                // Use a single project.copy with the same from clauses as in the current installTask

                println("Copying:")
                outputArtifacts.forEach { println(" - ${it.path}") }

                project.copy {
                    // Add a specific CopySpec for each artifact
                    outputArtifacts.forEach { artifact ->
                        if (artifact.exists()) {
                            // Add a from clause for this specific file
                            from(artifact) {
                                if(artifact.isDirectory()){
                                    into("${configurationBuildDir.toPath().relativize(artifact.toPath()).toFile()}")
                                }
                                else{
                                    // For Windows targets, apply the renaming logic
                                    if(configuration.targetSystem == "windows"){
                                        val fileName = artifact.name
                                        if (fileName.endsWith(".dll.a")) {
                                            rename("^(?:lib)?(.+)\\.dll\\.a$", "$1.lib")
                                        } else if (fileName.endsWith(".a") && !fileName.endsWith(".dll.a")) {
                                            rename("^(?:lib)?(.+)\\.a$", "$1.lib")
                                        } else {
                                            rename("^(?:lib)?(.*)$", "$1")
                                        }
                                    }
                                }
                            }
                        }
                    }
                    into(configurationOutput)
                }
            }
        }

        // The installTask has been removed as its functionality is now integrated into the buildCMakeTask

        /**
         * Aggregates the build process for a specific configuration.
         * This task serves as a public entry point for building a named configuration.
         */
        val buildTask = project.tasks.register("build${configuration.name}", Task::class.java){
            group = "build"
            description = "Builds the CMake project for configuration ${configuration.name}."
            
            // Explicit dependency on buildCMake task (installTask has been removed)
            dependsOn(buildCMakeTask)
            
            // Declare the final output directory as an output
            outputs.dir(configurationOutput)
        }

        /**
         * Defines a clean task for a specific build configuration.
         * This task deletes the intermediate build directory and the final output directory.
         */
        val cleanTask = project.tasks.register("clean${configuration.name}", Delete::class.java){
            group = "build"
            description = "Deletes the build and output directories for configuration ${configuration.name}."
            delete(configurationBuildDir) // Delete the intermediate CMake build directory
            delete(configurationOutput) // Delete the final output directory
        }

        // Make the main 'build' task depend on the specific configuration's build task
        project.tasks.getByName("build").dependsOn(buildTask)
        // Make the main 'clean' task depend on the specific configuration's clean task
        project.tasks.getByName("clean").dependsOn(cleanTask)
    }
}

/**
 * Determines the host operating system.
 * @return A string representing the host OS: "linux", "windows", "macos", or "unknown".
 */
fun getHostSystem() : String{
    return when{
        System.getProperty("os.name").toLowerCase().contains("linux") -> "linux"
        System.getProperty("os.name").toLowerCase().contains("windows") -> "windows"
        System.getProperty("os.name").toLowerCase().contains("mac") -> "macos"
        else -> "unknown"
    }
}

/**
 * The main entry point for the CMake Gradle Plugin.
 * This class registers the 'cmake' extension and defines base 'build' and 'clean' tasks.
 */
class CMakePlugin : Plugin<Project> {

    /**
     * Applies the CMake plugin to the given Gradle project.
     * This method is called by Gradle when the plugin is applied (e.g., `apply plugin: 'cmake'`).
     * @param project The Gradle project to which this plugin is applied.
     */
    override fun apply(project: Project) {
        val plugin = this
        // Create the 'cmake' extension, allowing configuration in build scripts
        project.extensions.create("cmake", CMakePluginExtension::class.java, project, plugin)

        // Register a base 'build' task if it doesn't already exist.
        // This task will depend on all specific configuration build tasks.
        project.tasks.register("build", Task::class.java){
            group = "build"
            description = "Builds the project"
        }

        // Register a base 'clean' task if it doesn't already exist.
        // This task will depend on all specific configuration clean tasks.
        project.tasks.register("clean", Delete::class.java){
            group = "build"
            description = "Deletes the build directory."
        }
    }
}
