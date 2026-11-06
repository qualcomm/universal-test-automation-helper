# Universal Test Automation Helper for Android Native

## Overview

This folder contains the Android Native plugin and a sample application for validating Universal Test Automation Helper.

The plugin integrates native libraries from the Automation Core Library, located at `Libraries/AutomationCoreLibrary` in this repository.

> **Available since UTAH 0.2.0.** Supported Android SDK: API 33+. NDK: 25.1.8937393. Architecture: ARM64-v8a.

---

## Integration into an Android Project

### Step 1: Obtain the Plugin Archive

After packaging the plugin, a `UniversalAutomation.zip` file will be generated in the `Android-Native/output` directory. Verify it contains the following AAR files:

```
UniversalAutomation.zip
├── AutomationCoreLibrary-debug.aar
├── AutomationCoreLibrary-release.aar
├── UniversalAutomation-debug.aar
└── UniversalAutomation-release.aar
```

### Step 2: Add the AAR to Your Project

Copy the AAR files to your Android project's `libs/` folder:

```
YourAndroidProject/
└── app/
    └── libs/
        ├── AutomationCoreLibrary-release.aar
        └── UniversalAutomation-release.aar
```

Then reference them in your app's `build.gradle.kts`:

```kotlin
dependencies {
    implementation(files("libs/AutomationCoreLibrary-release.aar"))
    implementation(files("libs/UniversalAutomation-release.aar"))
}
```

### Step 3: Declare Permissions in AndroidManifest.xml

Add the required storage permissions to your `AndroidManifest.xml`. See [Platform-Specific Notes](../../docs/platform-notes.md) for the correct permission based on your target API level.

### Step 4: Request Runtime Permissions

For Android 11+ (API 30+), you must request `MANAGE_EXTERNAL_STORAGE` at runtime before initializing UTAH:

```kotlin
import android.content.Intent
import android.os.Build
import android.os.Environment
import android.provider.Settings
import androidx.activity.result.contract.ActivityResultContracts
import androidx.core.net.toUri

class MainActivity : ComponentActivity() {

    private val permissionLauncher = registerForActivityResult(
        ActivityResultContracts.StartActivityForResult()
    ) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R &&
            Environment.isExternalStorageManager()) {
            initializeApp()
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R &&
            !Environment.isExternalStorageManager()) {
            val intent = Intent(
                Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
                "package:$packageName".toUri()
            )
            permissionLauncher.launch(intent)
        } else {
            initializeApp()
        }
    }
}
```

---

## Configure Automation Settings

Automation settings are configured programmatically via the `AutomationSettings` data class when initializing UTAH.

### AutomationSettings Parameters

| Property | Type | Description | Default |
|----------|------|-------------|---------|
| `appId` | String | Identifier of the application as it appears in the test resources. Used for compatibility checks. | Required. Does not need to match your app package name. |
| `appVersion` | String | Version of the application. Used for compatibility checks with test resources. | Required. |
| `rootFolder` | String | Path to root Automation folder from `/sdcard/`. | Example: `"Automation/YourAppName"` |
| `dictionaryRepository` | String | Path to Dictionary folder from Automation root. | Example: `"Repositories/Dictionaries"` |
| `timelineRepository` | String | Path to Timeline folder from Automation root. | Example: `"Repositories/Timelines"` |
| `outputFolder` | String | Path to Report & Output folder from Automation root. | Example: `"Output/YourApp"` |
| `enableReporting` | Boolean | Generate reports in the Output folder when launching test automation. | `true` |
| `reportFormatCulture` | String | Culture used to format reports. Affects fields such as Date & Time. | `"en-US"` |
| `useSemicolonSeparator` | Boolean | If enabled, uses `;` instead of `,` as the CSV separator. | `false` |
| `exitWhenFinished` | Boolean | Close the application automatically when the timeline has finished playing. | `true` |
| `minLogVerbosityLevel` | ELogVerbosity | Controls the lowest level of log messages to be recorded. | `ELogVerbosity.INFO` |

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
    └── YourApp/
        ├── <Report_ID_1>/
        └── <Report_ID_2>/
```

---

## Initialize Universal Automation

Initialize UTAH in your Activity's `onStart()` method, after storage permissions have been granted.

```kotlin
import com.qualcomm.qti.universalautomation.UniversalAutomation
import com.qualcomm.qti.universalautomation.AutomationSettings
import com.qualcomm.qti.universalautomation.ELogVerbosity
import android.util.Log

class MainActivity : ComponentActivity() {

    companion object {
        private const val TAG = "MyApp"
    }

    override fun onStart() {
        super.onStart()
        initializeAutomation()
    }

    private fun initializeAutomation() {
        // Optional: set up event listeners before initializing
        UniversalAutomation.onStartedTimelineListener = { timelineName ->
            Log.i(TAG, "Timeline started: $timelineName")
        }
        UniversalAutomation.onFinishedTimelineListener = { timelineName ->
            Log.i(TAG, "Timeline finished: $timelineName")
        }
        UniversalAutomation.onStartedSequenceListener = { sequenceName ->
            Log.i(TAG, "Sequence started: $sequenceName")
        }
        UniversalAutomation.onFinishedSequenceListener = { sequenceName ->
            Log.i(TAG, "Sequence finished: $sequenceName")
        }

        val success = UniversalAutomation.initialize(
            AutomationSettings(
                appId = "com.example.myapp",
                appVersion = "1.0.0",
                rootFolder = "Automation/MyApp",
                dictionaryRepository = "Repositories/Dictionaries",
                timelineRepository = "Repositories/Timelines",
                outputFolder = "Output/MyApp",
                enableReporting = true,
                reportFormatCulture = "en-US",
                useSemicolonSeparator = false,
                exitWhenFinished = true,
                minLogVerbosityLevel = ELogVerbosity.INFO
            )
        )

        if (success) {
            Log.i(TAG, "Universal Automation initialized successfully")
        } else {
            Log.e(TAG, "Failed to initialize Universal Automation")
        }
    }
}
```

### Update Loop

The automation system must be updated every frame. Call `UniversalAutomation.update()` in your render loop:

```kotlin
// In your render/update loop (e.g., Compose onFrame callback)
onFrame = { frameTimeNanos ->
    val deltaTime = if (lastFrameTime == 0L) 0f
                    else (frameTimeNanos - lastFrameTime) / 1_000_000_000f
    lastFrameTime = frameTimeNanos

    UniversalAutomation.update(deltaTime)
    // Your app's update logic...
}
```

---

## Register Actions and Assertions

Actions and assertions are registered using lambda functions that handle specific automation hooks.

### Registering Actions

Actions are functions that **change the application state**:

```kotlin
UniversalAutomation.registerAction("controller_name", "actionType") { controller, type, arguments ->
    // Parse "--enabled true/false" argument
    val value = try {
        arguments.substringAfter("--enabled ").trim().toBoolean()
    } catch (e: Exception) {
        return@registerAction ActionResult(
            EExecutionResult.FAILURE_PARSE_ARGUMENTS,
            "Invalid argument: $arguments. Expected '--enabled true' or '--enabled false'."
        )
    }

    if (!isApplicationReady()) {
        return@registerAction ActionResult(
            EExecutionResult.FAILURE_CONDITIONS_NOT_MET,
            "Application is not ready for this action."
        )
    }

    performMyAction(value)
    ActionResult(EExecutionResult.EXECUTED, "Action executed successfully.")
}
```

### Registering Assertions

Assertions are functions that **check the application state** without modifying it:

```kotlin
UniversalAutomation.registerAssertion("controller_name", "assertionType") { controller, type, arguments ->
    // Parse "--expected true/false" argument
    val expectedValue = try {
        arguments.substringAfter("--expected ").trim().toBoolean()
    } catch (e: Exception) {
        return@registerAssertion AssertionResult(
            EExecutionResult.FAILURE_PARSE_ARGUMENTS,
            EAssertionResult.FAILED,
            "Invalid argument: $arguments. Expected '--expected true' or '--expected false'."
        )
    }

    if (!isApplicationReady()) {
        return@registerAssertion AssertionResult(
            EExecutionResult.FAILURE_CONDITIONS_NOT_MET,
            EAssertionResult.FAILED,
            "Application is not ready for this assertion."
        )
    }

    val actualValue = getCurrentStateValue()
    return@registerAssertion if (expectedValue == actualValue) {
        AssertionResult(EExecutionResult.EXECUTED, EAssertionResult.PASSED,
            "Assertion passed: value is $actualValue as expected.")
    } else {
        AssertionResult(EExecutionResult.EXECUTED, EAssertionResult.FAILED,
            "Assertion failed: expected $expectedValue but got $actualValue.")
    }
}
```

> **Important**: Assertion handlers must **not** change the application state. They should be observers only. Hooks must be registered before any timeline is started, and the automation system must be updated every frame with `UniversalAutomation.update()`.

---

## Execution Result Types

### `EExecutionResult`

Indicates the result of executing an action or assertion:

| Value | Description |
|-------|-------------|
| `EXECUTED` | The step was executed correctly. |
| `FAILURE_PARSE_ARGUMENTS` | One or more arguments are incorrectly formatted. |
| `FAILURE_INVALID_ARGUMENTS` | One or more arguments do not satisfy the test criteria. |
| `FAILURE_CONDITIONS_NOT_MET` | The application cannot perform the action at this time. |
| `FAILURE_GENERIC` | The step failed for unspecified reasons. |
| `ERROR` | Reserved — unhandled exception (do not return manually). |
| `PENDING` | Reserved — step not yet executed (do not return manually). |

### `EAssertionResult`

Indicates the result of checking an assertion:

| Value | Description |
|-------|-------------|
| `PASSED` | The application meets the specified test criteria. |
| `FAILED` | The application does not meet the specified test criteria. |
| `ERROR` | The evaluation could not be carried out. |

### Result Data Classes

```kotlin
data class ActionResult(
    val executionResult: EExecutionResult,
    val comment: String
)

data class AssertionResult(
    val executionResult: EExecutionResult,
    val assertionResult: EAssertionResult,
    val comment: String
)
```

---

## Maintain your Test Dictionary

Once Action and Assertion hooks are registered, expose them via JSON Dictionary files so testers can reference them in timelines.

See [JSON Format: Dictionary](../../docs/json-format-dictionary.md) for the complete dictionary schema.

### Best Practices

- **One dictionary per controller** — recommended for organization, though not required.
- **Clear naming conventions** — use `CONTROLLERNAME_actionName` (e.g., `EXAMPLECONTROLLER_exampleAction`).
- **Document arguments** — always fill `descriptionArgs` for hooks that accept arguments.
- **Path consistency** — ensure your adb Python scripts use the paths specified in your `AutomationSettings`.

---

## Troubleshooting

### Library Not Loading

- Verify the AAR files are in the correct `libs/` directory.
- Check that the dependencies are properly declared in `build.gradle.kts`.
- Ensure your Android SDK and NDK versions are compatible (API 33+, NDK 25.1.8937393).
- Check Logcat for any library loading errors.
- Verify that your device architecture is ARM64-v8a.

### Permissions Issues

- Verify that all required permissions are declared in `AndroidManifest.xml` (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Ensure runtime permissions are requested and granted (especially `MANAGE_EXTERNAL_STORAGE` for Android 11+).
- Check device settings to confirm the app has storage access.

### Hooks Not Registering

- Verify that `UniversalAutomation.initialize()` is called before registering hooks.
- Check that the controller name and type match exactly (case-sensitive) with your dictionary.
- Ensure hooks are registered before any timeline is started.
- Review Logcat for registration errors.

### Actions/Assertions Not Executing

- Verify your dictionary files are in the correct location on the device.
- Check that the timeline JSON references the correct hook names.
- Ensure the application has proper file system permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Verify the automation system is being updated every frame with `UniversalAutomation.update()`.
- Review Logcat for parsing or condition errors.

### Reports Not Generating

- Verify `enableReporting` is set to `true` in `AutomationSettings`.
- Check that the output folder path is correct and writable.
- Ensure the application has file system write permissions (see [Platform-Specific Notes](../../docs/platform-notes.md)).
- Review Logcat for file I/O errors.

---

## Packaging the plugin

```shell
./gradlew.bat :Plugins:Android-Native:package
```

## Package Output

The package output will be generated in the following directory:

`Android-Native/output`

After compilation it will generate the following file:
- **`UniversalAutomation.zip`**

## Packaging the sample APK

### Prerequisites

A standard Android SDK installation is required. No additional `local.properties` configuration is needed — the sample uses the Android SDK configured in the environment.

### Running the task

```shell
./gradlew.bat :Plugins:Android-Native:packageSample
```

The task builds the sample project in debug mode (`assembleDebug`) using the Gradle Tooling API.

### Sample Output

```
Android-Native/output/sample/UniversalAutomationSample.apk
```

The debug APK is copied directly from `UniversalAutomationSample/app/build/outputs/apk/debug/`.

## Contributing

Please follow the [Contributing Guidelines](../../CONTRIBUTING.md) and the [Kotlin Code Guidelines](../../docs/code-guidelines/kotlin.md) and [Java Code Guidelines](../../docs/code-guidelines/java.md) for code style.

## License

This plugin is licensed under the terms described in [LICENSE.txt](UniversalAutomation/LICENSE.txt).

## Third Party Notices

Third-party notices are available in [Third Party Notices.md](UniversalAutomation/Third%20Party%20Notices.md).
