# Automation Core Library

## Overview
The Automation Core Library is a Gradle project for a C++ library compiled with Kotlin and CMake. It provides a C API located in the `public` folder for engines.

This library includes all core implementations of test automation and is responsible for:
- Reading JSON files for dictionaries and timelines.
- Creating and implementing test steps.
- Registering and running engine pointers to function delegates for applying actions or checking asserts on engines.
- Generating all reports.

## Supported Platforms
- **Windows**: Shared and static libraries (`.dll` and `.lib`)
- **Android**: Shared library (`.aar` and `.so`)
- **Linux**: Shared library (`.so`)

## Prerequisites

#### Set up NDK
The NDK is required for compiling Android libraries as it includes the C++ compiler for Android. Use the SDK Manager in Android Studio to install it and ensure the `NDK_ROOT` environment variable is set correctly.

- **Recommended NDK version**: 25.1.8937393

#### Set up CMake and Ninja
This project depends on CMake for compiling and Ninja for supporting Windows platform builds. Ensure both are installed and included in your PATH variable.

- **Recommended CMake version**: 3.25.1
    - [Download CMake](https://cmake.org/files/v3.25/)
    - [Mirror](https://github.com/Kitware/CMake/releases/tag/v3.25.1)
- **Recommended Ninja version**: 1.11.1
    - [Download Ninja](https://github.com/ninja-build/ninja/releases)

#### Set up C++ Compiler for CMake (MSVC Clang) with Environment Variables `CC`, `CXX`, and `RC`
For Windows compilation, properly set up the C and C++ compilers. It is recommended to use the Visual Studio Installer.

Ensure the following individual components are installed:
- C++ Clang Compiler for Windows
- MSBuild support for LLVM (clang-cl) toolset
- Microsoft Windows SDK

Set the following environment variables:
- `CC`: `{MSVC_VC_PATH}\Tools\Llvm\bin\clang.exe`
- `CXX`: `{MSVC_VC_PATH}\Tools\Llvm\bin\clang.exe`
- `RC`: `{Microsoft_Windows_SDK}\{version}\bin\x86\rc.exe`

## Building the Project
To build the project for Windows, Android, and Linux, use the following command:
```shell
./gradlew.bat build
``` 
or 
```shell
gradle build
``` 

## Build Output
The build output will be generated in the following directory:

`AutomationCoreLibrary/output`

After the compilation it will generate the following folders:
- **`include`**: folder with API header
- **`windows`**:
  - **`{configuration}/{architecture}`**: dynamic library for windows builds
- **`android`**:
  - **`native/{configuration}/{architecture}`**: folder with shared library C/C++ for android
  - **`aar`**: default library for android
- **`linux`**:
  - **`{configuration}/{architecture}`**: shared library for linux builds

## Linting

This project enforces coding conventions via automated linters, wired directly into the Gradle build (`build.gradle.kts` defines `clangFormatCheck`/`clangTidyCheck`/`javaCheckStyle` tasks that the top-level `build` task depends on). Configurations enforce the conventions documented in [`docs/code-guidelines/cpp.md`](../../docs/code-guidelines/cpp.md) and [`docs/code-guidelines/java.md`](../../docs/code-guidelines/java.md).

| Tool | Config file | Applies to |
| --- | --- | --- |
| [clang-format](https://clang.llvm.org/docs/ClangFormat.html) | `.clang-format` (+ `.clang-format-ignore` to exclude vendored `nlohmann/json` headers) | C++ sources under `src/main/cpp/` |
| [clang-tidy](https://clang.llvm.org/extra/clang-tidy/) | `.clang-tidy` | C++ sources under `src/main/cpp/` |
| [Checkstyle](https://checkstyle.org/) | `checkstyle.xml` | Java sources under `src/main/java/` |

All config files live directly at the `AutomationCoreLibrary/` root.

### Installing the tools

`clang-format` and `clang-tidy` are installable per-user via `pip` (no admin rights needed):

```shell
pip install clang-format clang-tidy
```

Checkstyle requires no separate install — Gradle's built-in `checkstyle` plugin resolves the jar automatically from Maven Central.

### Running the checks

```shell
# Format check (fails on any formatting difference)
./gradlew.bat :AutomationCoreLibrary:clangFormatCheck

# Static analysis + naming conventions
./gradlew.bat :AutomationCoreLibrary:clangTidyCheck

# Java naming/style checks
./gradlew.bat :AutomationCoreLibrary:javaCheckStyle
```

Any of these tasks failing will also fail `./gradlew.bat :AutomationCoreLibrary:build` (and therefore the top-level `build`/CI pipeline). To auto-fix formatting issues rather than just checking them:

```shell
clang-format -i --style=file:.clang-format $(git ls-files 'src/main/cpp/*.cpp' 'src/main/cpp/*.h')
```

### Naming conventions enforced

`.clang-tidy`'s `readability-identifier-naming` check enforces the naming scheme documented in [`docs/code-guidelines/cpp.md`](../../docs/code-guidelines/cpp.md) (Unreal-style, without engine-specific prefixes):

`checkstyle.xml` enforces the Java naming scheme from [`docs/code-guidelines/java.md`](../../docs/code-guidelines/java.md) (Google Java Style Guide-based: `lowerCamelCase` methods/fields/locals/parameters, `UpperCamelCase` types, `CONSTANT_CASE` constants). Note that Checkstyle cannot fully enforce the documented exception for `native` JNI bridge methods using UpperCamelCase — review native method naming manually.