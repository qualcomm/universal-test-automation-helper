# Universal Test Automation Helper Plugins

## Overview
This collection of plugins extends the Universal Test Automation Helper framework to seamlessly integrate with various game engines, enabling robust test automation capabilities within each supported engine. Each plugin acts as a bridge, translating engine-specific functionalities into the common UTAH API.

This repo contains the following plugins:
- [Android Native](Android-Native/README.md)
- [Godot](Godot/README.md)
- [Unity](Unity/README.md)
- [Unreal Engine](Unreal/README.md)

## Packaging the plugins
```shell
./gradlew.bat package
``` 
or 
```shell
gradle package
```

## Packaging the sample APKs

> **Important – build the plugin before packaging the sample.**
> Every `packageSample` task requires the plugin to be built with its native libraries first and manually integrated into the sample project. This applies to all environments (local and CI).
>
> 1. Build all plugins:
>    ```shell
>    ./gradlew.bat package
>    ```
> 2. For each plugin, extract the generated archive from `<Plugin>/output/` into the sample project's specific plugin folder so the compiled native libraries are present before Android-Native/Unreal/Godot/Unity runs.

Each plugin has a `packageSample` task that builds the sample Android APK. See the individual plugin READMEs for prerequisites and configuration:

| Plugin | `local.properties` key(s) | Task | Output |
|---|---|---|---|
| [Android Native](Android-Native/README.md#packaging-the-sample-apk) | *(none required)* | `:Plugins:Android-Native:packageSample` | `Android-Native/output/sample/UniversalAutomationSample.apk` |
| [Godot](Godot/README.md#packaging-the-sample-apk) | `godotEditorPath` + SDK/JDK paths | `:Plugins:Godot:packageSample` | `Godot/output/sample/UniversalAutomationSample.apk` |
| [Unity](Unity/README.md#packaging-the-sample-apk) | `unityEditorPath` | `:Plugins:Unity:packageSample` | `Unity/output/sample/UniversalAutomationSample.apk` |
| [Unreal](Unreal/README.md#packaging-the-sample-apk) | `unrealEnginePath` | `:Plugins:Unreal:packageSample` | `Unreal/output/sample/Android_ASTC/` |

```shell
# Example – build all sample APKs
./gradlew.bat :Plugins:Android-Native:packageSample :Plugins:Godot:packageSample :Plugins:Unity:packageSample :Plugins:Unreal:packageSample
```
