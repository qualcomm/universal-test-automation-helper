# Universal Test Automation Helper

## Overview
The **Universal Test Automation Helper (UTAH)** is a comprehensive solution designed to enable streamlined and efficient test automation across multiple game engines and frameworks. It provides a common, unified approach to test automation, simplifying the process of creating, executing, and reporting automated tests.

This repository contains the following key projects:
-   **[Automation Core Library](Libraries/AutomationCoreLibrary/README.md)**: A Gradle project for a C++ library compiled with Kotlin and CMake, providing the core implementations for test automation, including reading JSON files for dictionaries and timelines, creating test steps, and generating reports.
-   **[Sample Test Resources](Sample%20Test%20Resources)**: Contains essential resources and utility scripts required for running on-device automation, such as setting up directories, pushing resources, and pulling reports.
-   **[Plugins](Plugins/README.md)**: A collection of plugins that integrate Universal Automation functionality into various game engines.
    -   [Android Native](Plugins/Android-Native/README.md)
    -   [Godot](Plugins/Godot/README.md)
    -   [Unity](Plugins/Unity/README.md)
    -   [Unreal Engine](Plugins/Unreal/README.md)

## Documentation

The following guides cover the UTAH (Universal Automation Test Helper) system in detail:

| Document | Description |
|----------|-------------|
| [Architecture](docs/architecture.md) | System architecture: ACL, engine plugins, JSON resources, and integration flow |
| [Android Usage Guide](docs/android-usage.md) | Full workflow for running automation on an Android device |
| [Command-line Input](docs/command-line.md) | Remote execution of individual actions/assertions via Android intents |
| [Platform-Specific Notes](docs/platform-notes.md) | Android API permissions and Windows file system configuration |
| [JSON Format: Dictionary](docs/json-format-dictionary.md) | Complete reference for Dictionary JSON files (actions and assertions) |
| [JSON Format: Timeline](docs/json-format-timeline.md) | Complete reference for Timeline JSON files (test sequences) |
| [Reporting Format](docs/reporting-format.md) | Performance, Test, and Automation report types and field definitions |
| [Demo Project](docs/demo-project.md) | Spinning Cube sample project — architecture, test sequence, and how to run it |
| [Code Guidelines](docs/code-guidelines/README.md) | Coding style and best-practice guidelines for C++, Kotlin, Java, Unity C#, Unreal C++/Blueprints, Godot GDScript, Python |

## Prerequisites

#### General Prerequisites:

*   **Gradle**: While not strictly necessary (as `gradlew.bat` is provided), it is recommended to have Gradle installed and included in your system's PATH variable to avoid dependency on `gradlew.bat`.
    *   **Required Gradle version**: 7.5
    *   [Download Gradle](https://gradle.org/releases/)
*   **Python 3**: Required for various utility scripts, especially those in `Sample Test Resources`.

#### Android Development Prerequisites:

*   **JAVA_HOME**: Java tools are required for compiling Android projects. Ensure the version is compatible with other Android compiling tools and that the `JAVA_HOME` environment variable is set correctly.
    *   **Recommended JAVA_HOME version**: 17.0.2
    *   [Download JAVA_HOME](https://jdk.java.net/archive/)
*   **Android NDK**: The NDK is required for compiling Android libraries as it includes the C++ compiler for Android. Use the SDK Manager in Android Studio to install it and ensure the `NDK_ROOT` environment variable is set correctly.
    *   **Recommended NDK version**: 25.1.8937393
*   **CMake and Ninja**: These are essential for compiling C++ components for Android and supporting Windows platform builds. Ensure both are installed and included in your PATH variable.
    *   **Recommended CMake version**: 3.25.1
        *   [Download CMake](https://cmake.org/files/v3.25/)
        *   [Mirror](https://github.com/Kitware/CMake/releases/tag/v3.25.1)
    *   **Recommended Ninja version**: 1.11.1
        *   [Download Ninja](https://github.com/ninja-build/ninja/releases)

#### Windows Development Prerequisites:

*   **C++ Compiler for CMake (MSVC Clang)**: For Windows compilation, properly set up the C and C++ compilers. It is recommended to use the Visual Studio Installer.
    Ensure the following individual components are installed via Visual Studio Installer:
    *   C++ Clang Compiler for Windows
    *   MSBuild support for LLVM (clang-cl) toolset
    *   Microsoft Windows SDK
    Set the following environment variables:
    *   `CC`: `{MSVC_VC_PATH}\Tools\Llvm\bin\clang.exe`
    *   `CXX`: `{MSVC_VC_PATH}\Tools\Llvm\bin\clang.exe`
    *   `RC`: `{Microsoft_Windows_SDK}\{version}\bin\x86\rc.exe`

## Building the Project

To build the entire project, navigate to the root directory and use the following command:

```shell
./gradlew.bat :build
```
or
```shell
gradle :build
```
## Available gradle tasks

The project is organized into several subprojects, each with its own set of Gradle tasks. You can list the available tasks for each subproject using the following commands:

### Core Libraries
```shell
# Core automation library tasks
gradle :AutomationCoreLibrary:tasks            # Core library common tasks
gradle :AutomationCoreLibrary:android:tasks    # Android-specific core library tasks
gradle :AutomationCoreLibrary:windows:tasks    # Windows-specific core library tasks
gradle :AutomationCoreLibrary:linux:tasks      # Linux-specific core library tasks
```

### Plugin Projects
```shell
# General plugins tasks
gradle :Plugins:tasks                          # Base plugins tasks

# Godot Engine plugin tasks
gradle :Plugins:Godot:tasks                    # Godot plugin base tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:tasks           # Universal Godot plugin tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:android:tasks   # Android-specific Godot plugin tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:windows:tasks   # Windows-specific Godot plugin tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:linux:tasks     # Linux-specific Godot plugin tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:godot-cpp:tasks # Godot C++ binding tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:godot-cpp:android:tasks # Godot C++ Android tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:godot-cpp:windows:tasks # Godot C++ Windows tasks
gradle :Plugins:Godot:UniversalAutomationPlugin:godot-cpp:linux:tasks   # Godot C++ Linux tasks

# Other game engine plugin tasks
gradle :Plugins:Android-Native:tasks           # Android Native plugin tasks
gradle :Plugins:Unity:tasks                    # Unity engine plugin tasks
gradle :Plugins:Unreal:tasks                   # Unreal engine plugin tasks
```

### Common Task Types

Most subprojects support these common task categories:
- `build` - Compile and package the project
- `clean` - Remove build artifacts

For detailed information about a specific task, use:
```shell
gradle help --task <taskName>
```

Specific build outputs for each component (Automation Core Library, Automation Broadcast Receiver, Unity/Unreal Plugins) are detailed in their respective `README.md` files.

## Getting Started / Usage

The `Sample Test Resources` directory provides utility scripts to help you get started with on-device automation.

*   **Test Automation Overview**: For a comprehensive understanding of Test Automation architecture and concepts, see the [Overview](#overview) above and the [Code Guidelines](docs/code-guidelines/README.md).
*   **JSON Format Reference**: Timelines and Dictionaries are the JSON-based resources used to drive automation; sample files can be found under [`Sample Test Resources/Repositories/Timelines`](Sample%20Test%20Resources/Repositories/Timelines) and [`Sample Test Resources/Repositories/Dictionaries`](Sample%20Test%20Resources/Repositories/Dictionaries) (e.g. `TestTimeline_AutomationSample.json`, `TestDictionary_SpinningCube.json`), which you can inspect for the expected structure.

### Key Utility Scripts (Python 3 required)

*   **Setup Android Directories**:
    `python Sample Test Resources/setup_android_directories.py`
    (Creates necessary folders on your Android device.)
*   **Remove Android Directories**:
    `python Sample Test Resources/remove_android_directories.py`
    (Removes Automation/AutomationSample folders and reports from your Android device.)
*   **Push Resources**:
    `python Sample Test Resources/push_resources.py`
    (Pushes all timelines and dictionaries to your Android device from `Repositories/Dictionaries/` and `Repositories/Timelines/`.)
*   **Pull Reports**:
    `python Sample Test Resources/pull_reports.py`
    (Pulls all reports to `Output/Unity` & `Output/Unreal` from your Android device.)
*   **Remove Reports**:
    `python Sample Test Resources/remove_reports.py`
    (Removes all reports from `sdcard/Automation/AutomationSample/Output` on your Android device.)
*   **Launch Unreal Engine Timeline**:
    `python "Sample Test Resources/Repositories/Timelines/launch_test_ue.py" <TimelineName>.json`
    (Executes an AutomationSample UE timeline on your device.)
*   **Launch Unity Timeline**:
    `python "Sample Test Resources/Repositories/Timelines/launch_test_unity.py" <TimelineName>.json`
    (Executes an AutomationSample Unity timeline on your device.)
*   **Launch Godot Timeline**:
    `python "Sample Test Resources/Repositories/Timelines/launch_test_godot.py" <TimelineName>.json`
    (Executes an AutomationSample Godot timeline on your device.)

## Changelog

A record of all notable changes to this project, organized by version, is available in [CHANGELOG.md](CHANGELOG.md).

## Contribution Guidelines

If you are interested in contributing to this project, please refer to [CONTRIBUTING.md](CONTRIBUTING.md) for detailed instructions and best practices.

## License

This project is licensed under the terms described in [LICENSE.txt](LICENSE.txt).

## AI-Assisted Development Disclosure

Parts of this project were generated or assisted by generative AI tools / LLM-based assistants.  
All AI-generated content was reviewed, edited, and validated by the project maintainers before inclusion.