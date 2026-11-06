# Platform-Specific Notes (UTAH)

This document covers platform-specific configuration requirements for integrating and running UTAH.

---

## Android

### Minimum Requirements

| Requirement | Value |
|-------------|-------|
| Minimum Android API Level | 21 (Android 5.0 Lollipop) |
| Recommended API Level | 30+ (Android 11+) |
| Target API Level | Should match your app's target SDK version |

### File System Permissions

Android file system permissions vary significantly by API level. Configure your application's `AndroidManifest.xml` according to your target API level.

#### API Level 21–28 (Android 5.0 – 9.0)

```xml
<uses-permission android:name="android.permission.READ_EXTERNAL_STORAGE" />
<uses-permission android:name="android.permission.WRITE_EXTERNAL_STORAGE" />
```

**Notes:**
- These permissions allow read/write access to external storage.
- Users must grant these permissions at runtime (API 23+).
- Files are typically stored under `/sdcard/` or `/storage/emulated/0/`.

#### API Level 30+ (Android 11+)

```xml
<uses-permission android:name="android.permission.MANAGE_EXTERNAL_STORAGE" />
```

**Important notes:**
- This is a special permission that requires user approval through system settings.
- Apps using this permission may face additional scrutiny in app store reviews.
- Users must manually grant it via **Settings → Apps → Your App → Permissions**.
- This permission is intended for file manager apps and similar broad-access use cases.

---

## Windows

### File System Paths

UTAH supports two path configurations on Windows, controlled by the project settings.

#### Option 1: User Documents Directory (Recommended)

When **"Use user document directory as root for Windows"** is enabled in project settings, UTAH uses:

```
C:\Users\YourUsername\Documents\Automation\YourAppName\
├── Repositories\
│   ├── Dictionaries\
│   └── Timelines\
└── Output\
    └── <Engine>\
        ├── Reports\
        └── Logs\
```

**Advantages:**
- Standard Windows location for user data
- Write permissions available by default
- Easy to locate
- Included in Windows backup

#### Option 2: Custom Root Path

When the Documents directory option is disabled, specify a custom root path in project settings:

```
C:\YourCustomPath\Automation\YourAppName\
├── Repositories\
│   ├── Dictionaries\
│   └── Timelines\
└── Output\
    └── <Engine>\
        ├── Reports\
        └── Logs\
```

**Considerations:**
- Ensure the application has write permissions to the specified path.
- Avoid system-protected directories (e.g., `C:\Program Files\`, `C:\Windows\`).
- Consider using environment variables for portability.

### Command-Line Testing on Windows

To launch a test from the command line on Windows desktop builds, use the `-AutomationTimeline` argument:

```shell
# Windows Command Prompt
YourApp.exe -AutomationTimeline=TestTimeline1

# PowerShell
.\YourApp.exe -AutomationTimeline=TestTimeline1
```

For Android-based testing from a Windows workstation, see [Android Usage Guide](android-usage.md) and [Command-line Input](command-line.md).

---

## Related Documentation

- [Android Usage Guide](android-usage.md) — Full workflow for running tests on an Android device
- [Command-line Input](command-line.md) — Remote command execution via Android intents
- [Architecture](architecture.md) — System architecture overview