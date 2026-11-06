# Universal Test Automation Helper for Unreal Engine

## Overview

This folder contains the Universal Test Automation Helper plugin for Unreal Engine and a sample project for validating it.

All plugin source code and Blueprint content can be found at `Plugins/Unreal/Plugins/UniversalAutomation`.

The plugin integrates native libraries from the Automation Core Library, located at `Libraries/AutomationCoreLibrary` in this repository.

> **Supported Unreal Engine version:** 5.3

---

## Integration into an Unreal Engine Project

### Step 1: Obtain the Plugin Archive

After building the plugin, the `UniversalAutomation.zip` file will be generated in the `Unreal/output` directory.

### Step 2: Extract to Project

Extract the contents of `UniversalAutomation.zip` into your Unreal Engine project's `Plugins` folder (create it if it doesn't exist):

```
your_unreal_project/
└── Plugins/
    └── UniversalAutomation/
        ├── UniversalAutomation.uplugin
        ├── Binaries/
        ├── Content/
        ├── Resources/
        └── Source/
```

### Step 3: Enable the Plugin in Unreal Engine

1. Restart your Unreal Engine project.
2. Navigate to **Edit → Plugins** within the Unreal Editor.
3. Search for "Universal Automation" in the plugin list.
4. Ensure the plugin is **enabled** (check the checkbox).
5. Restart the editor if prompted.

![Unreal Engine Plugins panel showing Universal Automation enabled](../../docs/images/unreal_integration_plugins.png)

### Step 4: Automatic Registration

Once enabled, the Universal Automation plugin automatically registers itself through the **Universal Automation Subsystem** — an Engine Subsystem that initializes when the engine starts, manages the automation lifecycle, and handles communication with the Automation Core Library (ACL). No further manual intervention is required for its core functionality.

---

## Configure Automation Settings

Automation settings are available in: **Edit → Project Settings → Plugins → Universal Automation**

![Unreal Engine Universal Automation settings panel](../../docs/images/unreal_integration_settings.png)

### General Settings

| Property | Description | Notes |
|----------|-------------|-------|
| **Application Identifier** | Identifier of the application as it appears in the test resources. Used for compatibility checks. | Does not need to match your app bundle ID. Optional if not using the `supportedApps` field in your dictionaries. |

### File System Settings

| Property | Description | Notes |
|----------|-------------|-------|
| **Root Folder** | Path to root Automation folder from `/sdcard/`. | Default: `/Automation/YourAppName/`. Useful if multiple apps with different test resources run on the same device. |
| **Dictionary Repository** | Path to Dictionary folder from Automation root. | Default: `/Repositories/Dictionaries/`. |
| **Timeline Repository** | Path to Timeline folder from Automation root. | Default: `/Repositories/Timelines/`. |
| **Output Folder** | Path to Report & Output folder from Automation root. | Default: `/Output/Unreal/`. Useful if multiple apps with the same test resources run on the same device. |
| **Use user document directory as root for Windows** | If enabled, uses the user Documents directory as the root for automation paths on Windows. | Recommended for Windows development. |

### Reporting Settings

| Property | Description | Notes |
|----------|-------------|-------|
| **Enable Reporting** | Generate reports in the Output folder when launching test automation. | Recommended **ON** for test tracking. |
| **Report Format Culture** | Culture used to format reports. Affects fields such as Date & Time. | Default: `en-US`. |
| **Use Semicolon Separator** | If enabled, uses `;` instead of `,` as the CSV separator. | Useful for certain locales. |

### Miscellaneous Settings

| Property | Description | Notes |
|----------|-------------|-------|
| **Exit When Finished** | Close the application automatically when the timeline has finished playing. | Recommended **ON** to avoid manual interaction. |

### Logging Settings

| Property | Description | Notes |
|----------|-------------|-------|
| **Verbosity Level** | Controls the lowest level of log messages to be recorded. | Options: VERBOSE, DEBUG, INFO, WARNING, ERROR, FATAL. Default: **INFO**. |

> **Important**: When launching your app via command-line (e.g., with the UTAH test resources), verify that the Android activity name matches your app's **Project Settings → Platforms → Android** settings. Ensure your adb Python scripts use the paths specified in these automation settings.

---

## Create your Test Controller

Automation in your application can be divided into multiple **Test Controllers** (e.g., Rendering Test Controller, Audio Test Controller). Each Test Controller defines a set of **Actions** (changing application state) or **Assertions** (checking application state), and handles both hook registration and execution.

### Creating a Test Controller in C++

#### Step 1: Create a New C++ Class

1. In Unreal Editor, go to **Tools → New C++ Class**.
2. Choose **Actor** as the parent class.
3. Name your class (e.g., `ExampleTestController`).
4. Click **Create Class**.

![Unreal Engine C++ Test Controller in the level Details panel](../../docs/images/unreal_integration_test_controller_cpp.png)

#### Step 2: Modify the Header File

```cpp
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UniversalAutomationStructs.h"
#include "ExampleTestController.generated.h"

UCLASS()
class YOURPROJECT_API AExampleTestController : public AActor
{
    GENERATED_BODY()
public:
    AExampleTestController();
protected:
    virtual void BeginPlay() override;
private:
    UFUNCTION()
    FUniversalAutomationActionResultData ExampleAction(const FUniversalAutomationHookData& HookData);

    UFUNCTION()
    FUniversalAutomationAssertionResultData ExampleAssertion(const FUniversalAutomationHookData& HookData);

    UPROPERTY(EditAnywhere, Category = "Automation")
    FString ControllerName = TEXT("example_controller");
};
```

#### Step 3: Implement the Source File

```cpp
#include "ExampleTestController.h"
#include "UniversalAutomationSubsystem.h"

AExampleTestController::AExampleTestController()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AExampleTestController::BeginPlay()
{
    Super::BeginPlay();

    UUniversalAutomationSubsystem* AutomationSubsystem =
        GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    if (AutomationSubsystem)
    {
        // Register action
        FUniversalAutomationHookKey ActionKey;
        ActionKey.Controller = ControllerName;
        ActionKey.Type = TEXT("exampleAction");
        FOnUniversalAutomationPlayAction ActionDelegate;
        ActionDelegate.BindUFunction(this, FName("ExampleAction"));
        AutomationSubsystem->RegisterOnPlayAction(ActionKey, ActionDelegate);

        // Register assertion
        FUniversalAutomationHookKey AssertionKey;
        AssertionKey.Controller = ControllerName;
        AssertionKey.Type = TEXT("exampleAssertion");
        FOnUniversalAutomationCheckAssert AssertionDelegate;
        AssertionDelegate.BindUFunction(this, FName("ExampleAssertion"));
        AutomationSubsystem->RegisterOnCheckAssert(AssertionKey, AssertionDelegate);
    }
}
```

#### Step 4: Add Test Controller to Your Level

1. Compile your C++ code.
2. Open your level in the Unreal Editor.
3. Drag your `ExampleTestController` from the Content Browser into the level.
4. Verify the **Controller Name** property is set correctly in the Details panel.

### Creating a Test Controller in Blueprints

1. Create a new Blueprint class based on **Actor**.
2. In the Event Graph, use the **Event Begin Play** node.
3. Get the **Universal Automation Subsystem** using **Get Engine Subsystem**.
4. Use **Register On Play Action** and **Register On Check Assert** nodes to register your handlers.

![Unreal Engine BPs Test Controller registering actions and assertions](../../docs/images/unreal_integration_test_register_actions_assertions_bps.png)

> **Important**: Test Controllers register themselves on `BeginPlay` and must remain active throughout the automation session. Do not add your Test Controller to an Actor that is at risk of being disabled or destroyed. The **Controller Name** is case-sensitive and must match the `controller` field in your JSON dictionaries.

---

## Implement Actions

Actions are functions that **change the application state**.

### Action Handler Signature

```cpp
FUniversalAutomationActionResultData HandlerName(const FUniversalAutomationHookData& HookData);
```

### Action Result Types

An `FUniversalAutomationActionResultData` object must be returned with an `ExecutionResultType`:

| Result Type | Description |
|-------------|-------------|
| `Executed` | The step was executed correctly. |
| `FailureParseArguments` | One or more arguments are incorrectly formatted. |
| `FailureInvalidArguments` | One or more arguments do not satisfy the test criteria. |
| `FailureConditionsNotMet` | The application cannot perform the action at this time. |
| `FailureGeneric` | The step failed for unspecified reasons. |
| `Error` | Reserved — unhandled exception (do not return manually). |
| `Pending` | Reserved — step not yet executed (do not return manually). |

### Parsing Arguments

Arguments are passed as a `--key value` string in `HookData.Arguments`. Parse the relevant keys from this string. See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the argument format.

### Example Implementation

```cpp
FUniversalAutomationActionResultData AExampleTestController::ExampleAction(
    const FUniversalAutomationHookData& HookData)
{
    FUniversalAutomationActionResultData Result;

    // Parse boolean argument from "--enabled true" format
    bool bMyBool;
    if (HookData.Arguments.Contains(TEXT("true")))
        bMyBool = true;
    else if (HookData.Arguments.Contains(TEXT("false")))
        bMyBool = false;
    else
    {
        Result.ExecutionResultType = EUniversalAutomationExecutionResultType::FailureParseArguments;
        Result.Comment = TEXT("Failed to parse arguments. Expected '--enabled true' or '--enabled false'.");
        return Result;
    }

    if (!IsApplicationReady())
    {
        Result.ExecutionResultType = EUniversalAutomationExecutionResultType::FailureConditionsNotMet;
        Result.Comment = TEXT("Application is not ready for this action.");
        return Result;
    }

    PerformMyAction(bMyBool);
    Result.ExecutionResultType = EUniversalAutomationExecutionResultType::Executed;
    Result.Comment = TEXT("Action executed successfully.");
    return Result;
}
```

### Corresponding Dictionary Entry

```json
{
  "name": "EXAMPLECONTROLLER_exampleAction",
  "description": "Performs an example action with a boolean parameter.",
  "descriptionArgs": "bool: --enabled true/false",
  "acceptsArguments": true,
  "requiresArguments": true,
  "hook": {
    "controller": "example_controller",
    "type": "exampleAction"
  }
}
```

---

## Implement Assertions

Assertions are functions that **check the application state** without modifying it.

### Assertion Handler Signature

```cpp
FUniversalAutomationAssertionResultData HandlerName(const FUniversalAutomationHookData& HookData);
```

### Assertion Result Types

An `FUniversalAutomationAssertionResultData` object must be returned with both an `AssertionResultType` and an `ExecutionResultType`:

**AssertionResultType:**

| Result Type | Description |
|-------------|-------------|
| `Passed` | The application meets the specified test criteria. |
| `Failed` | The application does not meet the specified test criteria. |
| `Error` | The evaluation could not be carried out. |

**ExecutionResultType:** Same as Actions. If the check ran in any capacity, return `Executed` — this is independent of pass/fail.

### Example Implementation

```cpp
FUniversalAutomationAssertionResultData AExampleTestController::ExampleAssertion(
    const FUniversalAutomationHookData& HookData)
{
    FUniversalAutomationAssertionResultData Result;

    // Parse expected value from "--expected true" format
    bool bExpectedValue;
    if (HookData.Arguments.Contains(TEXT("true")))
        bExpectedValue = true;
    else if (HookData.Arguments.Contains(TEXT("false")))
        bExpectedValue = false;
    else
    {
        Result.AssertionResultType = EUniversalAutomationAssertionResultType::Failed;
        Result.ExecutionResultType = EUniversalAutomationExecutionResultType::FailureParseArguments;
        Result.Comment = TEXT("Failed to parse arguments. Expected '--expected true' or '--expected false'.");
        return Result;
    }

    bool bObservedValue = GetCurrentStateValue();
    Result.ExecutionResultType = EUniversalAutomationExecutionResultType::Executed;
    if (bExpectedValue == bObservedValue)
    {
        Result.AssertionResultType = EUniversalAutomationAssertionResultType::Passed;
        Result.Comment = FString::Printf(TEXT("Assertion passed. Value is %s as expected."),
            bObservedValue ? TEXT("true") : TEXT("false"));
    }
    else
    {
        Result.AssertionResultType = EUniversalAutomationAssertionResultType::Failed;
        Result.Comment = FString::Printf(TEXT("Assertion failed. Expected %s but got %s."),
            bExpectedValue ? TEXT("true") : TEXT("false"),
            bObservedValue ? TEXT("true") : TEXT("false"));
    }
    return Result;
}
```

> **Important**: Your assertion handler must **not** change the application state outside the Test Controller. It should be an observer only. Results must be provided immediately and cannot be deferred.

---

## Maintain your Test Dictionary

Once Action and Assertion hooks are implemented, expose them via JSON Dictionary files so testers can reference them in timelines.

See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the complete dictionary schema.

### Best Practices

- **One dictionary per Test Controller** — recommended for organization, though not required.
- **Clear naming conventions** — use `CONTROLLERNAME_actionName` (e.g., `EXAMPLECONTROLLER_exampleAction`).
- **Document arguments** — always fill `descriptionArgs` for hooks that accept arguments.
- **Path consistency** — ensure your adb Python scripts use the paths specified in Project Settings → Universal Automation.

### File System Organization

```
/sdcard/Automation/YourAppName/
├── Repositories/
│   ├── Dictionaries/
│   │   ├── ExampleController_Dictionary.json
│   │   └── OtherController_Dictionary.json
│   └── Timelines/
│       ├── TestTimeline1.json
│       └── TestTimeline2.json
└── Output/
    └── Unreal/
        ├── <Report_ID_1>/
        └── <Report_ID_2>/
```

---

## Troubleshooting

### Plugin Not Loading

- Verify the plugin files are in the correct `Plugins/UniversalAutomation/` directory.
- Check that the `.uplugin` file is present and valid.
- Ensure your Unreal Engine version is compatible (5.3).
- Check the Output Log for plugin loading errors.
- Try restarting the Unreal Editor.

### Hooks Not Registering

- Verify the Test Controller's `BeginPlay` is being called.
- Check that the Controller Name matches exactly (case-sensitive) with your dictionary.
- Ensure the Universal Automation Subsystem is accessible.
- Review the Output Log for registration errors.

### Actions/Assertions Not Executing

- Verify your dictionary files are in the correct location on the device.
- Check that the timeline JSON references the correct hook names.
- Ensure the application has proper file system permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Review execution logs for parsing or condition errors.

### Reports Not Generating

- Verify **Enable Reporting** is checked in Project Settings.
- Check that the Output folder path is correct and writable.
- Ensure the application has file system write permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Review the Output Log for file I/O errors.

### Android Export Issues

- Ensure proper permissions are set in the Android export configuration (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Verify Android build tools and SDK are properly installed.
- Check that the minimum Android API level is compatible.

---

## Packaging the plugin

```shell
./gradlew.bat package
```
or
```shell
gradle package
```

## Package Output

The package output will be generated in the following directory:

`Unreal/output`

After compilation it will generate the following file:
- **`UniversalAutomation.zip`**

## Packaging the sample APK

### Prerequisites

Configure `Plugins/Unreal/local.properties` with the paths for your machine:

```properties
# Path to the Unreal Engine installation
unrealEnginePath=C:/Program Files/Epic Games/UE_5.3
unrealAndroidSdkPath=C:/Developer/Tools/UnrealEngine/UE_5.3/sdk
unrealJavaHomePath=C:/Developer/Tools/UnrealEngine/UE_5.3/jdk/jdk-17.0.2
unrealNdkPath=C:/Developer/Tools/UnrealEngine/UE_5.3/sdk/ndk/25.1.8937393
```

The SDK/JDK/NDK paths are injected as environment variables before every UBT/UAT invocation:

| Property | Environment variable(s) |
|---|---|
| `unrealAndroidSdkPath` | `ANDROID_HOME`, `ANDROID_SDK_ROOT` |
| `unrealJavaHomePath` | `JAVA_HOME` |
| `unrealNdkPath` | `NDK_ROOT`, `NDKROOT` |

### Running the task

```shell
./gradlew.bat :Plugins:Unreal:packageSample
```

The task runs the following steps automatically in order:

1. **`generateProjectFiles`** – generates Unreal project files via `Build.bat -projectfiles`
2. **`buildEditorBinaries`** – compiles the editor binaries via `Build.bat ... Development Win64`
3. **`packageSample`** – packages the Android APK via `RunUAT.bat BuildCookRun`

### Sample Output

The APK is archived under:

```
Plugins/Unreal/output/sample/Android_ASTC/
```

## Contributing

Please follow the [Contributing Guidelines](../../CONTRIBUTING.md), and the [Unreal C++ Code Guidelines](../../docs/code-guidelines/unreal-cpp.md) and [Unreal Blueprints Guidelines](../../docs/code-guidelines/unreal-blueprints.md) for code style.

## License

This plugin is licensed under the terms described in [LICENSE.txt](Plugins/UniversalAutomation/LICENSE.txt).

## Third Party Notices

Third-party notices are available in [Third Party Notices.md](Plugins/UniversalAutomation/Third%20Party%20Notices.md).