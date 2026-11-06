# Universal Test Automation Helper for Unity

## Overview

This folder contains the Universal Test Automation Helper plugin for Unity and a sample project for validating it.

The plugin integrates native libraries from the Automation Core Library, located at `Libraries/AutomationCoreLibrary` in this repository.

> All C# classes and structures are **fully documented** for use within your IDE. If you have any doubts about the usage of UTAH's APIs, check the tooltips and descriptions inside the package itself.

---

## Integration into a Unity Project

### Step 1: Obtain the Plugin Archive

After building, the `com.qualcomm.qti.automation.tar.gz` file will be generated in the `Unity/output` directory.

### Step 2: Import into Unity

In your Unity project, [follow the steps to add the packages](https://docs.unity3d.com/Manual/upm-ui-tarball.html) listed below **in the following order**:

1. `com.qualcomm.qti.performancemetrics.tar.gz`
2. `com.qualcomm.qti.automation.tar.gz`

### Step 3: Follow Import Prompts

Follow Unity's import prompts to complete the integration process.

### Step 4: Automatic Registration

Once imported, the Universal Automation plugin will automatically register itself within your Unity project. No further manual intervention is required for its core functionality to be available.

---

## Configure Automation Settings

Automation settings are available in: **Project Settings → Automation → General Settings**

![Unity Automation settings panel](../../docs/images/unity_integration_settings.png)

> When launching your app via command-line (e.g., with the UTAH test resources), verify that the Android activity name matches your app's **Project Settings → Player → Android** settings. Unity provides two entry-point activities depending on your settings:
> - `com.unity3d.player.UnityPlayerGameActivity`
> - `com.unity3d.player.UnityPlayerActivity`

| Property | Description | Notes |
|----------|-------------|-------|
| **Application Identifier** | Identifier of the application as it appears in the test resources. Used for compatibility checks. | Does not need to match your app bundle ID in Player Settings. Optional if not using the `supportedApps` field in your dictionaries. |
| **Use user Documents directory as root for Windows** | If enabled, uses the user Documents directory as the root for automation paths on Windows. | |
| **Root Folder** | Path to root Automation folder from `/sdcard/`. | Default: `/Automation/YourAppName/`. Useful if multiple apps with different test resources run on the same device. |
| **Dictionary Repository** | Path to Dictionary folder from Automation root. | Default: `/Repositories/Dictionaries/`. |
| **Timeline Repository** | Path to Timeline folder from Automation root. | Default: `/Repositories/Timelines/`. |
| **Output** | Path to Report & Output folder from Automation root. | Default: `/Output/Unity/`. Useful if multiple apps with the same test resources run on the same device. |
| **Enable Reporting** | Generate reports in the Output folder when launching test automation. | |
| **Save report file on write** | Save report to disk each time a step is performed; avoids losing data in case of a crash. | Recommended **ON** — performance impact is negligible. |
| **Report Format Culture** | Culture used to format reports. Affects fields such as Date & Time. | Default: `en-US`. |
| **Use Semicolon Separator** | If enabled, uses `;` instead of `,` as the CSV separator. | |
| **Exit When Finished** | Close the application automatically when the timeline has finished playing. | Recommended **ON** to avoid manual interaction. |
| **Verbosity Level** | Controls the lowest level of log messages to be recorded. | Default: `Info`. |

---

## Add an Automation Manager to your scene

In order to enable automation in your app, at least one component is required: the **Automation Manager**.

An Automation Manager prefab is provided in the `<UTAH Package>/Runtime/Prefabs` folder — drag it into your scene. The `AutomationManager` component is also available via the Add Component menu, but using the provided prefab as a new object is strongly recommended.

The Automation Manager is a **Singleton**, **DontDestroyOnLoad** object. Add it to your application's starting scene and the instance will be kept alive through scene loads. Additional Automation Managers in other scenes will be destroyed upon loading.

> Do not add your Automation Manager to a GameObject that is at risk of being disabled or destroyed.

![Unity Automation Manager callbacks in the Inspector](../../docs/images/unity_integration_callbacks.png)

| Property | Description | Notes |
|----------|-------------|-------|
| **Started Timeline** | Called before a new timeline starts playing. | Can be used to set up the application state before a test. |
| **Finished Timeline** | Called after the current timeline has finished playing. | Can be used to clean the application state after a test. |
| **Started Sequence** | Called before a new sequence starts playing. | Can be used to reset/clean the application state between test sections. |
| **Finished Sequence** | Called after the current sequence has finished playing. | Can be used to reset/clean the application state between test sections. |
| **Before Shutdown** | Called before the automation system forces an application shutdown. | Can be used to print out information about the application state. See `ShutdownData.ShutdownReason`. |
| **Metrics Provider** | Reference to MetricsProvider to submit performance data for reporting. | Should typically be attached to the same object as the Automation Manager. Without one, no Performance Report will be generated. |
| **Debug Timeline Name** | Timeline name to attempt to launch from the editor. | Optional if not testing on Windows. |
| **Settings** | Serialised AutomationSettings object, typically found in `Assets/Settings/Automation`. | Created automatically after opening Project Settings → Automation for the first time. |

The minimum required to enable automation is an **Automation Manager with a valid Automation Settings reference**.

---

## Create your Test Controller

Automation in your application can be divided into multiple **Test Controllers** (e.g., Rendering Test Controller, Audio Test Controller). Each Test Controller defines a set of **Actions** (changing application state) or **Assertions** (checking application state), and handles both hook registration and execution.

### Step 1: Create a new C# script

Create a new C# script for your Test Controller (e.g., `ExampleTestController.cs`) that extends `TestController`:

```csharp
using Qualcomm.Automation;

public class ExampleTestController : TestController
{
    protected override void RegisterHooks()
    {
    }
}
```

### Step 2: Add to your scene and set Controller Name

Add your Test Controller component to a GameObject in your scene, then fill its **Controller Name** property.

Test Controllers register and un-register themselves on scene load/unload. It is safe to navigate between scenes as long as your test timeline accounts for it.

> Do not add your Test Controller to a GameObject that is at risk of being disabled or destroyed.

![Unity Test Controller component in the Inspector](../../docs/images/unity_integration_test_controller.png)

| Property | Description | Notes |
|----------|-------------|-------|
| **Controller Name** | Name of the controller, case-sensitive. Used to bind functionality to automation dictionaries. | Determines which dictionary items the Test Controller will handle. For example, `"my test controller"` will handle calls defined with `"controller": "my test controller"` in the JSON. |
| **On Before Action** | Callbacks triggered before executing an action. | Optional. Useful to reflect automation visually in the UI. |
| **On After Action** | Callbacks triggered after executing an action. | Optional. |
| **On Before Assertion** | Callbacks triggered before executing an assertion. | Optional. |
| **On After Assertion** | Callbacks triggered after executing an assertion. | Optional. |

---

## Implement Actions

Actions are functions that **change the application state**.

### Action Handler Signature

```csharp
private ActionResult ExampleAction(HookData data) {}
```

### Register the Action

Register the handler in `RegisterHooks()`:

```csharp
protected override void RegisterHooks()
{
    RegisterAction("exampleAction", ExampleAction);
}
```

The string `"exampleAction"` determines the matching `type` field in the automation Dictionary JSON. With this, a timeline can call `ExampleAction` by matching both the `controller` and `type` fields.

### Action Result Types

An `ActionResult` object must be returned with an `ExecutionResultType`:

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

Arguments are available via `HookData.Arguments` as a `--key value` string. Parse the relevant keys from this string. See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the argument format.

### Example Implementation

```csharp
private ActionResult ExampleAction(HookData data)
{
    ActionResult result = new();

    // Parse "--enabled true/false" argument
    if (!bool.TryParse(data.Arguments.Replace("--enabled ", ""), out var myBool))
    {
        result.ExecutionResultType = ExecutionResultType.FailureParseArguments;
        result.Comment = "Failed to parse arguments. Expected '--enabled true' or '--enabled false'.";
        return result;
    }

    if (/* Application is not ready */)
    {
        result.ExecutionResultType = ExecutionResultType.FailureConditionsNotMet;
        result.Comment = "Application is not ready.";
        return result;
    }

    /* Perform the action here */
    result.ExecutionResultType = ExecutionResultType.Executed;
    return result;
}
```

---

## Implement Assertions

Assertions are functions that **check the application state** without modifying it.

### Assertion Handler Signature

```csharp
private AssertionResult ExampleAssertion(HookData data) {}
```

### Register the Assertion

```csharp
protected override void RegisterHooks()
{
    RegisterAssertion("exampleAssertion", ExampleAssertion);
}
```

### Assertion Result Types

An `AssertionResult` object must be returned with both an `AssertionResultType` and an `ExecutionResultType`:

**AssertionResultType:**

| Result Type | Description |
|-------------|-------------|
| `Passed` | The application meets the specified test criteria. |
| `Failed` | The application does not meet the specified test criteria. |
| `Error` | The evaluation could not be carried out. |

**ExecutionResultType:** Same as Actions. If the check ran in any capacity, return `Executed` — this is independent of pass/fail.

### Example Implementation

```csharp
private AssertionResult ExampleAssertion(HookData data)
{
    AssertionResult result = new();

    // Parse "--expected true/false" argument
    if (!bool.TryParse(data.Arguments.Replace("--expected ", ""), out var expected))
    {
        result.AssertionResultType = AssertionResultType.Failed;
        result.ExecutionResultType = ExecutionResultType.FailureParseArguments;
        result.Comment = "Failed to parse arguments. Expected '--expected true' or '--expected false'.";
        return result;
    }

    if (/* Application is not ready */)
    {
        result.AssertionResultType = AssertionResultType.Failed;
        result.ExecutionResultType = ExecutionResultType.FailureConditionsNotMet;
        result.Comment = "Application is not ready.";
        return result;
    }

    bool observed = /* Perform check here */;
    result.AssertionResultType = expected == observed ? AssertionResultType.Passed : AssertionResultType.Failed;
    result.ExecutionResultType = ExecutionResultType.Executed;
    return result;
}
```

> **Important**: Your assertion handler must **not** change the application state outside the Test Controller. It should be an observer only. Results must be provided immediately and cannot be deferred.

---

## Maintain your Test Dictionary

Once Action and Assertion hooks are implemented, expose them via JSON Dictionary files so testers can reference them in timelines.

See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the complete dictionary schema.

### Best Practices

- **One dictionary per Test Controller** — recommended for organization, though not required.
- **Clear naming conventions** — use `CONTROLLERNAME_actionName` (e.g., `MYTESTCONTROLLER_exampleAction`).
- **Document arguments** — always fill `descriptionArgs` for hooks that accept arguments.
- **Path consistency** — ensure your adb Python scripts use the paths specified in **Project Settings → Automation → General Settings**.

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
    └── Unity/
        ├── <Report_ID_1>/
        └── <Report_ID_2>/
```

---

## Troubleshooting

### Plugin Not Appearing in Package Manager

- Verify the `.tar.gz` file is not corrupted.
- Ensure you imported `com.qualcomm.qti.performancemetrics` before `com.qualcomm.qti.automation`.
- Check the Unity Console for import errors.

### Automation Manager Not Found

- Verify the Automation Manager prefab is in your starting scene.
- Check that the Automation Settings reference is set in the Automation Manager component.
- Ensure the Automation Manager is not on a GameObject that gets destroyed.

### Hooks Not Registering

- Verify `RegisterHooks()` is being called (it is called automatically by the base class on `Start`).
- Check that the Controller Name matches exactly (case-sensitive) with your dictionary.
- Ensure the Test Controller is not on a GameObject that gets disabled or destroyed.

### Actions/Assertions Not Executing

- Verify your dictionary files are in the correct location on the device.
- Check that the timeline JSON references the correct hook names.
- Ensure the application has proper file system permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Review execution logs for parsing or condition errors.

### Reports Not Generating

- Verify **Enable Reporting** is checked in Project Settings.
- Check that the Output folder path is correct and writable.
- Ensure the application has file system write permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).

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

`Unity/output`

After compilation it will generate the following file:
- **`com.qualcomm.qti.automation.tar.gz`**

## Packaging the sample APK

### Prerequisites

Configure `Plugins/Unity/local.properties` with the path to your Unity editor:

```properties
unityEditorPath=C:/path/to/Unity/Editor/Unity.exe
```

### Running the task

```shell
./gradlew.bat :Plugins:Unity:packageSample
```

The task invokes Unity in batch mode using `BuildScript.BuildAndroid` to build the sample project for Android.

### Sample Output

```
Plugins/Unity/output/sample/UniversalAutomationSample.apk
```

## Contributing

Please follow the [Contributing Guidelines](../../CONTRIBUTING.md) and the [Unity C# Code Guidelines](../../docs/code-guidelines/unity-csharp.md) for code style.

## License

This plugin is licensed under the terms described in [LICENSE.txt](com.qualcomm.qti.automation/LICENSE.txt) (`com.qualcomm.qti.automation`) and [LICENSE.txt](com.qualcomm.qti.performancemetrics/LICENSE.txt) (`com.qualcomm.qti.performancemetrics`).

## Third Party Notices

Third-party notices are available in [Third Party Notices.md](com.qualcomm.qti.automation/Third%20Party%20Notices.md).