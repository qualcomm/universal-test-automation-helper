# Universal Test Automation Helper for Godot

## Overview

This folder contains the Universal Test Automation Helper plugin for Godot Engine and a sample project for validating it.

The plugin integrates native libraries from the Automation Core Library, located at `Libraries/AutomationCoreLibrary` in this repository.

> **Compatible with Godot Engine 4.x.**

---

## Recommended External Addons

The following editor addon is not required but recommended for a better development experience:

| Addon | Version | Description |
|-------|---------|-------------|
| [Godot Git Plugin](https://github.com/godotengine/godot-git-plugin) | v3.1.1 | Interact with Git directly from the Godot editor |

To install it, extract the release archive into `addons/godot-git-plugin/` inside your Godot project and enable it via **Project → Project Settings → Plugins**. The directory is excluded from the repository via `.gitignore` and will not be committed.

---

## Integration into a Godot Project

### Step 1: Obtain the Plugin Archive

After packaging the plugin, the `UniversalAutomation.zip` file will be generated in the `Godot/output` directory.

### Step 2: Extract to Project

Extract the contents of `UniversalAutomation.zip` directly into your Godot project's `addons/` directory:

```
your_godot_project/
└── addons/
    └── universal-automation/
        ├── plugin.cfg
        ├── plugin.gdextension
        ├── (other plugin files and directories)
        └── .bin/
            └── android/
                ├── UniversalAutomationPlugin-debug.aar
                └── AutomationBroadcastReceiver-debug.aar
```

### Step 3: Enable the Plugin in Godot

1. Open your Godot project.
2. Navigate to **Project → Project Settings → Plugins**.
3. Find "Universal Automation" in the list.
4. Ensure its status is set to **"Enable"**.
5. Close the Project Settings window.

![Godot Plugins panel showing Universal Automation enabled](../../docs/images/godot_integration_plugins.png)

### Step 4: Automatic Registration

Once enabled, the Universal Automation plugin automatically registers itself through the **UniversalAutomationManager** autoload singleton. No further manual intervention is required for its core functionality.

### Verify Installation

To verify the plugin is working correctly:

1. Open your project in Godot.
2. Go to **Project → Project Settings → Autoload**.
3. Verify that **UniversalAutomationManager** appears in the autoload list.

![Godot Autoload panel showing UniversalAutomationManager](../../docs/images/godot_integration_globals.png)

---

## Configure Automation Settings

Automation settings are available in: **Project → Project Settings → General → Universal Automation**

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
| **Output Folder** | Path to Report & Output folder from Automation root. | Default: `/Output/Godot/`. Useful if multiple apps with the same test resources run on the same device. |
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

> **Important**: When launching your app via command-line (e.g., with the UTAH test resources), verify that the Android package name matches your app's export settings. Ensure your adb Python scripts use the paths specified in these automation settings.

![Godot Universal Automation settings panel](../../docs/images/godot_integration_settings.png)

---

## Create your Test Controller

Automation in your application can be divided into multiple **Test Controllers** (e.g., Rendering Test Controller, Audio Test Controller). Each Test Controller defines a set of **Actions** (changing application state) or **Assertions** (checking application state), and handles both hook registration and execution.

### Step 1: Create a New Script

1. In Godot Editor, create a new script (e.g., `example_test_controller.gd`).
2. Attach it to a Node in your scene (or create a new Node for it).
3. The script should extend from `Node`.

### Step 2: Implement the Test Controller Script

```gdscript
extends Node

# Controller name — must match the "controller" field in your JSON dictionaries
@export var controller_name: String = "example_controller"

var automation_manager: Node = null

func _ready():
    automation_manager = get_node("/root/UniversalAutomationManager")
    if automation_manager:
        register_hooks()
    else:
        push_error("Universal Automation Manager not found!")

func register_hooks():
    # Register action
    var action_key = UniversalAutomationHookKey.new()
    action_key.set_controller(controller_name)
    action_key.set_type("exampleAction")
    automation_manager.register_play_action_callable(
        action_key, Callable(self, "_on_example_action"))

    # Register assertion
    var assertion_key = UniversalAutomationHookKey.new()
    assertion_key.set_controller(controller_name)
    assertion_key.set_type("exampleAssertion")
    automation_manager.register_check_assertion_callable(
        assertion_key, Callable(self, "_on_example_assertion"))

    print("Test Controller '%s' registered successfully" % controller_name)

func _on_example_action(hook_data: UniversalAutomationHookData) -> UniversalAutomationActionResultData:
    var result = UniversalAutomationActionResultData.new()
    result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_EXECUTED)
    return result

func _on_example_assertion(hook_data: UniversalAutomationHookData) -> UniversalAutomationAssertionResultData:
    var result = UniversalAutomationAssertionResultData.new()
    result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_EXECUTED)
    result.set_assertion_result_category(AssertionResultCategory.GD_ASSERT_PASSED)
    return result
```

### Step 3: Add Test Controller to Your Scene

1. Create a new Node in your main scene (or use an existing one).
2. Attach the `example_test_controller.gd` script to it.
3. Verify the **Controller Name** property is set correctly in the Inspector.
4. Ensure the node is not disabled and will be loaded when the scene starts.

> **Important**: Test Controllers register themselves in `_ready()` and must remain active throughout the automation session. Do not add your Test Controller to a Node that is at risk of being disabled or destroyed. The **Controller Name** is case-sensitive and must match the `controller` field in your JSON dictionaries.

---

## Implement Actions

Actions are functions that **change the application state**.

### Action Handler Signature

```gdscript
func handler_name(hook_data: UniversalAutomationHookData) -> UniversalAutomationActionResultData:
```

### Action Result Types

An `UniversalAutomationActionResultData` object must be returned with an `ExecutionResultCategory`:

| Result Type | Description |
|-------------|-------------|
| `GD_EXEC_EXECUTED` | The step was executed correctly. |
| `GD_EXEC_FAILURE_PARSE_ARGUMENTS` | One or more arguments are incorrectly formatted. |
| `GD_EXEC_FAILURE_INVALID_ARGUMENTS` | One or more arguments do not satisfy the test criteria. |
| `GD_EXEC_FAILURE_CONDITIONS_NOT_MET` | The application cannot perform the action at this time. |
| `GD_EXEC_FAILURE_GENERIC` | The step failed for unspecified reasons. |
| `GD_EXEC_ERROR` | Reserved — unhandled exception (do not return manually). |
| `GD_EXEC_PENDING` | Reserved — step not yet executed (do not return manually). |

### Parsing Arguments

Arguments are available via `hook_data.get_arguments()` as a `--key value` string. Parse the relevant keys from this string. See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the argument format.

### Example Implementation

```gdscript
func _on_example_action(hook_data: UniversalAutomationHookData) -> UniversalAutomationActionResultData:
    var result = UniversalAutomationActionResultData.new()

    # Parse "--enabled true/false" argument
    var arguments = hook_data.get_arguments().to_lower()
    var my_bool: bool
    if "--enabled true" in arguments:
        my_bool = true
    elif "--enabled false" in arguments:
        my_bool = false
    else:
        result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_FAILURE_PARSE_ARGUMENTS)
        result.set_comments("Failed to parse arguments. Expected '--enabled true' or '--enabled false'.")
        return result

    if not is_application_ready():
        result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_FAILURE_CONDITIONS_NOT_MET)
        result.set_comments("Application is not ready for this action.")
        return result

    perform_my_action(my_bool)
    result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_EXECUTED)
    result.set_comments("Action executed successfully.")
    return result
```

---

## Implement Assertions

Assertions are functions that **check the application state** without modifying it.

### Assertion Handler Signature

```gdscript
func handler_name(hook_data: UniversalAutomationHookData) -> UniversalAutomationAssertionResultData:
```

### Assertion Result Types

An `UniversalAutomationAssertionResultData` object must be returned with both an `AssertionResultCategory` and an `ExecutionResultCategory`:

**AssertionResultCategory:**

| Result Type | Description |
|-------------|-------------|
| `GD_ASSERT_PASSED` | The application meets the specified test criteria. |
| `GD_ASSERT_FAILED` | The application does not meet the specified test criteria. |
| `GD_ASSERT_ERROR` | The evaluation could not be carried out. |

**ExecutionResultCategory:** Same as Actions. If the check ran in any capacity, return `GD_EXEC_EXECUTED` — this is independent of pass/fail.

### Example Implementation

```gdscript
func _on_example_assertion(hook_data: UniversalAutomationHookData) -> UniversalAutomationAssertionResultData:
    var result = UniversalAutomationAssertionResultData.new()

    # Parse "--expected true/false" argument
    var arguments = hook_data.get_arguments().to_lower()
    var expected_value: bool
    if "--expected true" in arguments:
        expected_value = true
    elif "--expected false" in arguments:
        expected_value = false
    else:
        result.set_assertion_result_category(AssertionResultCategory.GD_ASSERT_FAILED)
        result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_FAILURE_PARSE_ARGUMENTS)
        result.set_comments("Failed to parse arguments. Expected '--expected true' or '--expected false'.")
        return result

    if not is_application_ready():
        result.set_assertion_result_category(AssertionResultCategory.GD_ASSERT_FAILED)
        result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_FAILURE_CONDITIONS_NOT_MET)
        result.set_comments("Application is not ready for this assertion.")
        return result

    var observed_value = get_current_state_value()
    result.set_execution_result_category(ExecutionResultCategory.GD_EXEC_EXECUTED)
    if expected_value == observed_value:
        result.set_assertion_result_category(AssertionResultCategory.GD_ASSERT_PASSED)
        result.set_comments("Assertion passed. Value is %s as expected." % str(observed_value))
    else:
        result.set_assertion_result_category(AssertionResultCategory.GD_ASSERT_FAILED)
        result.set_comments("Assertion failed. Expected %s but got %s." % [str(expected_value), str(observed_value)])
    return result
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
    └── Godot/
        ├── <Report_ID_1>/
        └── <Report_ID_2>/
```

---

## Troubleshooting

### Plugin Not Loading

- Verify the plugin files are in the correct `addons/universal-automation/` directory.
- Check that the `plugin.cfg` file is present and valid.
- Ensure your Godot Engine version is compatible (4.x).
- Check the **Output** panel for plugin loading errors.
- Try disabling and re-enabling the plugin in Project Settings.
- Try restarting the Godot Editor.

### Autoload Not Found

- Go to **Project → Project Settings → Autoload**.
- Verify that **UniversalAutomationManager** is in the list.
- If missing, the plugin may not be properly enabled — try restarting the Godot Editor.

### Hooks Not Registering

- Verify the Test Controller's `_ready()` function is being called.
- Check that the Controller Name matches exactly (case-sensitive) with your dictionary.
- Ensure the Universal Automation Manager autoload is accessible.
- Add debug `print()` statements to verify registration is being attempted.
- Check the Output panel for registration errors.

### Actions/Assertions Not Executing

- Verify your dictionary files are in the correct location on the device.
- Check that the timeline JSON references the correct hook names.
- Ensure the application has proper file system permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Review execution logs for parsing or condition errors.

### Reports Not Generating

- Verify **Enable Reporting** is checked in Project Settings.
- Check that the Output folder path is correct and writable.
- Ensure the application has file system write permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).

### Android Export Issues

- Ensure the plugin's `.aar` files are included in your export.
- Verify Android export templates are installed.
- Check that the minimum Android API level is compatible.
- Ensure proper permissions are set in the Android export configuration (see [Platform-Specific Notes](../../docs/platform-notes.md)).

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

`Godot/output`

After compilation it will generate the following file:
- **`UniversalAutomation.zip`**

## Packaging the sample APK

### Prerequisites

Configure `Plugins/Godot/local.properties` with the paths for your machine:

```properties
# Required
godotEditorPath=C:/path/to/Godot_v4.4.1-stable_win64_console.exe

# Required for Android export – paths to SDK/JDK bundled with the Godot installation
godotAndroidSdkPath=C:/path/to/Godot_v4.4.1/Android/Sdk
godotJavaHomePath=C:/path/to/Godot_v4.4.1/jdk-17.0.6+10

# Optional – overrides where Godot writes its editor settings (APPDATA) while
# running this task, keeping it isolated from your real global Godot settings.
# Defaults to Plugins/Godot/local/appdata_settings (already gitignored).
godotAppDataPath=C:/path/to/custom/appdata
```

### Running the task

```shell
./gradlew.bat :Plugins:Godot:packageSample
```

### Sample Output

```
Plugins/Godot/output/sample/UniversalAutomationSample.apk
```

## Contributing

Please follow the [Contributing Guidelines](../../CONTRIBUTING.md) and the [Godot GDScript Code Guidelines](../../docs/code-guidelines/godot-gdscript.md) for code style.

## License

This plugin is licensed under the terms described in [LICENSE.txt](Sample%20Project/addons/universal-automation/LICENSE.txt).

## Third Party Notices

Third-party notices are available in [Third Party Notices.md](Sample%20Project/addons/universal-automation/Third%20Party%20Notices.md).