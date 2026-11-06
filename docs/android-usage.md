# How to Use UTAH with an Android Device

This guide covers the full workflow for running Universal Automation Test Automation Helper (UTAH) on an Android device: setting up the device, uploading test resources, launching tests, retrieving reports, and resetting the environment.

![Android device connected and directory structure set up](images/how_to_use_android.jpeg)

---

## 1. Requirements

- **Android Debug Bridge (adb)**
- **Python 3** (recommended: 3.11)
  - Windows users can use the provided `.bat` files as a convenience wrapper — they call the same Python scripts.

> **Python vs. batch scripts**: The Python scripts are functionally identical to the `.bat` files but support multiple operating systems (Windows and macOS are supported and tested).

---

## 2. Setting Up a Device

1. Connect the target device adb with USB or using "connect" to your workstation:
   ```shell
   adb connect <device-ip-or-id>
   ```
2. Install the application APK (with UTAH integrated) on the target device.
3. Set up the UTAH directory structure on the device.

UTAH requires a specific folder structure on the device, defined in your project's UTAH package settings. For example, the sample project uses:
- `Automation/AutomationSample/Repositories/Dictionaries`
- `Automation/AutomationSample/Repositories/Timelines`
- `Automation/AutomationSample/Output`

You can set up these directories using the provided script or manually via adb:

#### Setup Android Directories (script)

```shell
python setup_android_directories.py
```

#### Setup Android Directories (adb — manual alternative)

```shell
adb shell mkdir -p -v /sdcard/{Root_Folder}/{Dictionary_Repository}
adb shell mkdir -p -v /sdcard/{Root_Folder}/{Timelines_Repository}
adb shell mkdir -p -v /sdcard/{Root_Folder}/{Output_Folder}
```

---

## 3. Uploading Test Resources to the Device

After setting up the folder structure, push your dictionaries and timelines to the device.

#### Push All Resources (script)

```shell
python push_resources.py
```

This pushes the contents of `Repositories/Dictionaries/` and `Repositories/Timelines/` to the device.

#### Push All Resources (adb — manual alternative)

```shell
adb push ./{Local_Dictionary_Folder} /sdcard/{Root_Folder}
adb push ./Repositories/Timelines/ /sdcard/{Root_Folder}
```

#### Push a Single Timeline

```shell
adb push <Path_to_timeline>/<TimelineName>.json /sdcard/{Root_Folder}/{Timelines_Repository}
```

> **Note**: The `launch_test_xxx.py` scripts (see section 4.2) always push the target timeline to the device automatically before launching the application.

---

## 4. Launching a Test on the Device

### 4.1 Manual Launch (adb)

Before launching, the timeline `.json` file must already be on the device at `/sdcard/{Root_Folder}/{Timelines_Repository}` (unless using the `launch_test_xxx.py` scripts).

```shell
adb shell am start -n {Your_package_name}/{activity_name} --es timeline "<TimelineName>.json"
```

**Intent argument reference:**

| Argument | Description |
|----------|-------------|
| `--es timeline <TimelineName>.json` | Specifies the timeline file to load from the device's timeline repository |

> **Note**: The shorter form `adb shell am start {Your_package_name} --es timeline "<TimelineName>.json"` does not correctly propagate intent arguments to the right Android activity. Always use the `-n {package}/{activity}` form.

For more details on Android intent arguments, see the [Android Debug Bridge documentation](https://developer.android.com/tools/adb#am).

For remote command execution (triggering individual actions/assertions without a timeline), see [Command-line Input](command-line.md).

### 4.2 Launch via Python Script

Use the engine-specific launch scripts from `Sample Test Resources/Repositories/Timelines/`:

#### Unity

```shell
python launch_test_unity.py <TimelineName>.json
```

#### Unreal Engine

```shell
python launch_test_ue.py <TimelineName>.json
```

#### Godot

```shell
python launch_test_godot.py <TimelineName>.json
```

#### Android Native (Jetpack)

```shell
python launch_test_jetpack.py <TimelineName>.json
```

Each script performs the following steps automatically:
1. Uploads the `.json` timeline to `/sdcard/{Root_Folder}/{Timelines_Repository}`
2. Grants permissions to the bundle package and runtime package
3. Launches the bundle package with the timeline as an intent extra

### 4.3 Drag-and-Drop Launch (Windows only)

Use the corresponding `.bat` file (e.g., `launch_test_unity.bat`) by dragging and dropping a `.json` timeline file onto it. This performs the same steps as the Python script above.

![UTAH automation settings configured for the test run](images/how_to_use_settings.jpeg)

---

## 5. Retrieving Test Reports

During the test run, reports are generated continuously. Reports are present even if the application freezes or exits unexpectedly.

Reports are stored on the device at:
```
/sdcard/{Root_Folder}/{Output_Folder}
```

To download all reports to your workstation:

```shell
python pull_reports.py
```

> **Note — logcat**: Test reports do not include `logcat` output. Run a separate `logcat` capture alongside UTAH for full diagnostic coverage.

> **Note — path length**: Reports may not be retrieved correctly if the final path on your system is too long. To avoid this:
> - Keep timeline names short
> - Keep sequence names short
> - Place test automation resources at a short root path

For details on report contents and format, see [Reporting Format](reporting-format.md).

---

## 6. Resetting the Test Environment

To fully clean up the UTAH test environment on the device, remove the root folder. UTAH does not store any data elsewhere on the device.

> ⚠️ **Warning**: The following commands are irreversible. Ensure you have pulled any reports you need and that any custom timelines are already on your workstation before proceeding.

#### Remove only the Output folder (reports)

```shell
python remove_reports.py
```

#### Remove all UTAH directories

```shell
python remove_android_directories.py
```

#### Remove all UTAH directories (adb — manual alternative)

```shell
adb shell rm -rf /sdcard/{Root_Folder}
```

After resetting, repeat the steps from [Section 2 — Setting Up a Device](#2-setting-up-a-device) to restore the environment.

---

## Related Documentation

- [Command-line Input](command-line.md) — Remote execution of individual actions/assertions via Android intents
- [Platform-Specific Notes](platform-notes.md) — Android API-level permissions and file system configuration
- [JSON Format: Timeline](json-format-timeline.md) — Timeline file format reference
- [Reporting Format](reporting-format.md) — Report types and field definitions