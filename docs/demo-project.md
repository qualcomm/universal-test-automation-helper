# Spinning Cube Demo Project (UTAH)

The **Spinning Cube Demo** is the sample project included with the Universal Test Automation Helper. It demonstrates UTAH's capabilities across four platforms — **Unity**, **Unreal Engine**, **Godot**, and **Android Native (Jetpack)** — using a single set of JSON test resources to control and verify the same spinning cube scene on all of them.

---

## Project Structure

```
universal-automation-plugin/
├── Plugins/
│   ├── Unity/          ← Unity plugin + sample project
│   ├── Unreal/         ← Unreal Engine plugin + sample project
│   ├── Godot/          ← Godot plugin + sample project
│   └── Android-Native/ ← Android Native (Jetpack) plugin + sample project
└── Sample Test Resources/
    └── Repositories/
        ├── Dictionaries/
        │   └── TestDictionary_SpinningCube.json
        └── Timelines/
            └── TestTimeline_AutomationSample.json
```

```mermaid
flowchart TB
  subgraph GameEngine["Game Engine Layer"]
    Unity["Unity<br/>Demo Scene"]
    Unreal["Unreal<br/>Demo Scene"]
    Godot["Godot<br/>Demo Scene"]
    AndroidNative["Android Native<br/>Demo Scene"]
    subgraph EngineIntegration["Engine-Specific Integration"]
      Plugins["UTAH (Universal Test Automation Helper)<br/>Unity: Package<br/>Unreal: Plugin<br/>Godot: Addon<br/>Android Native: AAR<br/>Actions/Assertions for cube control"]
    end
    Unity --> Plugins
    Unreal --> Plugins
    Godot --> Plugins
    AndroidNative --> Plugins
  end

  subgraph ACL["Automation Core Library (ACL)"]
    Manager["Manager<br/>Delegates to plugins<br/>Generates test reports"]
    Player["Timeline Player<br/>Executes sequences<br/>Handles timing"]
    Parser["Parser &amp; Resource Manager<br/>Loads and validates JSON files<br/>Parses dictionaries and timelines<br/>Checks app compatibility"]
    Manager --> Player
    Manager --> Parser
  end

  subgraph JSON["Shared JSON Resources &amp; Resource Management"]
    Dict["Dictionary<br/>Defines available actions/assertions"]
    Timeline["Timeline<br/>Defines test sequence"]
  end

  Parser --> Dict
  Parser --> Timeline
  Plugins --> Manager
```

---

## How It Works

### Key Components

#### 1. Automation Core Library (ACL)

The cross-platform C++ library that drives the automation. It reads the JSON resources, routes actions and assertions to the engine-specific plugin, and generates test reports. See [Architecture](architecture.md) for details.

#### 2. Shared JSON Resources

The same two JSON files work identically across all four platforms.

**Dictionary** (`TestDictionary_SpinningCube.json`) — defines the automation vocabulary:

```json
{
  "metadata": {
    "name": "Spinning Cube",
    "description": "Interaction with the sample spinning cube.",
    "formatVersion": 2
  },
  "actions": [
    {
      "name": "CUBE_enableRotation",
      "description": "Enables the cube's rotation.",
      "supportedApps": [
        { "name": "com.qualcomm.qti.automation.sample.unity",   "minAppVersion": { "major": 0, "minor": 1 } },
        { "name": "com.qualcomm.qti.automation.sample.unreal",  "minAppVersion": { "major": 0, "minor": 1 } },
        { "name": "com.qualcomm.qti.automation.sample.godot",   "minAppVersion": { "major": 0, "minor": 1 } },
        { "name": "com.qualcomm.qti.automation.sample.jetpack", "minAppVersion": { "major": 0, "minor": 2 } }
      ],
      "hook": { "controller": "spinning cube", "type": "setRotationEnabled", "arguments": "--rotationEnabled true" }
    },
    {
      "name": "CUBE_disableRotation",
      "description": "Disables the cube's rotation.",
      "supportedApps": [ "..." ],
      "hook": { "controller": "spinning cube", "type": "setRotationEnabled", "arguments": "--rotationEnabled false" }
    },
    {
      "name": "CUBE_setRotationSpeed",
      "description": "Sets the cube's rotation speed in degrees per second.",
      "descriptionArgs": "--speed <float>: Rotation speed in degrees per second (required).",
      "acceptsArguments": true,
      "requiresArguments": true,
      "supportedApps": [ "..." ],
      "hook": { "controller": "spinning cube", "type": "setRotationSpeed" }
    }
  ],
  "assertions": [
    {
      "name": "CUBE_ASSERT_isRotating",
      "description": "Checks if the cube is currently rotating.",
      "descriptionArgs": "--rotationEnabled <bool>: 'true' to assert rotating, 'false' to assert stopped.",
      "descriptionPass": "The cube's rotation state matches the specified value.",
      "acceptsArguments": true,
      "supportedApps": [ "..." ],
      "hook": { "controller": "spinning cube", "type": "isRotating", "arguments": "--rotationEnabled true" }
    }
  ]
}
```

**Timeline** (`TestTimeline_AutomationSample.json`) — defines the test script to execute:

```json
{
  "metadata": {
    "name": "Automation Sample",
    "description": "Showcases basic automation commands from the Automation sample.",
    "estimatedTime": "<2min",
    "formatVersion": 2,
    "supportedApps": [
      { "name": "com.qualcomm.qti.automation.sample.unity",   "minAppVersion": { "major": 0, "minor": 1 } },
      { "name": "com.qualcomm.qti.automation.sample.unreal",  "minAppVersion": { "major": 0, "minor": 1 } },
      { "name": "com.qualcomm.qti.automation.sample.godot",   "minAppVersion": { "major": 0, "minor": 1 } },
      { "name": "com.qualcomm.qti.automation.sample.jetpack", "minAppVersion": { "major": 0, "minor": 2 } }
    ]
  },
  "timeline": [
    {
      "name": "Spinning Cube",
      "sequence": [
        { "play": "CUBE_enableRotation",  "label": "Start rotation to verify cube moves", "delay": 2000 },
        { "play": "CUBE_disableRotation", "label": "Stop rotation before asserting it is stopped", "delay": 2000 },
        { "assert": "CUBE_ASSERT_isRotating", "label": "Verify cube is stopped after disable", "arguments": "--rotationEnabled false" },
        { "play": "CUBE_enableRotation",  "label": "Re-enable rotation before speed ramp" },
        { "play": "CUBE_setRotationSpeed", "label": "Set slow speed (15 deg/s)", "arguments": "--speed 15", "delay": 1000 },
        { "play": "CUBE_setRotationSpeed", "label": "Increase speed to 45 deg/s", "arguments": "--speed 45", "delay": 1000 },
        { "assert": "CUBE_ASSERT_isRotating", "label": "Verify cube is rotating after speed ramp", "arguments": "--rotationEnabled true" }
      ]
    }
  ]
}
```

> The full timeline in the repo has additional speed ramp steps (15 → 30 → 45 → 60 → 75 → 90 → 180°/s) and more assertions. The example above is abbreviated for clarity.

See [JSON Format: Dictionary](json-format-dictionary.md) and [JSON Format: Timeline](json-format-timeline.md) for the complete schema reference.

#### 3. Engine-Specific Implementation

Each platform implements the spinning cube actions and assertions using its native approach, but all expose the same `controller: "spinning cube"` hook interface to the ACL.

| Platform | Integration type | Cube component | Controller |
|----------|-----------------|----------------|-----------|
| Unity | C# package (P/Invoke) | `SpinningCubeController` MonoBehaviour | `SpinningCubeTestController` |
| Unreal Engine | Native C++ plugin module | `ASpinningCubeActor` actor | `ASpinningCubeTestController` |
| Godot | GDExtension (native C++) | `SpinningCube` MeshInstance3D node | `example_test_controller.gd` |
| Android Native | Kotlin library (JNI) | Custom `View` / `SurfaceView` | Registered via `UniversalAutomation.registerAction()` |

**Unity** — `SpinningCubeController` MonoBehaviour attached to the cube GameObject:
- `CUBE_enableRotation` / `CUBE_disableRotation` → sets the `isRotating` boolean flag (`--rotationEnabled true/false`)
- `CUBE_setRotationSpeed` → updates the `rotationSpeed` field (degrees/second) via `--speed`
- `CUBE_ASSERT_isRotating` → checks the current state of the `isRotating` flag (`--rotationEnabled true/false`)
- Rotation applied in `Update()` when `isRotating` is true

**Unreal Engine** — `ASpinningCubeActor` actor class in the level:
- `CUBE_enableRotation` / `CUBE_disableRotation` → calls `SetRotationEnabled()` on the actor
- `CUBE_setRotationSpeed` → calls `SetRotationSpeed()` to update rotation rate
- `CUBE_ASSERT_isRotating` → queries the actor's `IsRotating()` method
- Rotation applied in `Tick()` when enabled

**Godot** — `SpinningCube` node (MeshInstance3D) in the scene:
- `CUBE_enableRotation` / `CUBE_disableRotation` → sets the `rotation_enabled` property
- `CUBE_setRotationSpeed` → updates the `rotation_speed` property (degrees/second)
- `CUBE_ASSERT_isRotating` → checks the `rotation_enabled` property value
- Rotation applied in `_process()` when `rotation_enabled` is true

**Android Native (Jetpack)** — registered via `UniversalAutomation.registerAction()` / `registerAssertion()`:
- `CUBE_enableRotation` / `CUBE_disableRotation` → updates the rotation state in the app's rendering loop
- `CUBE_setRotationSpeed` → updates the rotation speed value
- `CUBE_ASSERT_isRotating` → checks the current rotation state
- Supported since UTAH 0.2.0 (app version `minAppVersion: { major: 0, minor: 2 }`)

---

## Demo Functionality

### Available Actions

| Action | Description | Arguments |
|--------|-------------|-----------|
| `CUBE_enableRotation` | Starts the cube rotating | None |
| `CUBE_disableRotation` | Stops the cube rotation | None |
| `CUBE_setRotationSpeed` | Sets rotation speed in degrees/second | `--speed <value>` (e.g., `--speed 45`) |

### Available Assertions

| Assertion | Description | Arguments |
|-----------|-------------|-----------|
| `CUBE_ASSERT_isRotating` | Verifies if cube is rotating | `--rotationEnabled true` or `--rotationEnabled false` |

### Test Sequence

The sample timeline (`TestTimeline_AutomationSample.json`) executes the following sequence (~2 minutes total):

| Step | Action | Timing |
|------|--------|--------|
| 1 | Enable rotation | Wait 2 s |
| 2 | Disable rotation | Wait 2 s |
| 3 | **Assert** cube is NOT rotating (`--rotationEnabled false`) ✓ | — |
| 4 | Enable rotation | — |
| 5 | Set speed to 15°/s | Wait 1 s |
| 6 | Set speed to 30°/s | Wait 1 s |
| 7 | Set speed to 45°/s | Wait 1 s |
| 8 | Set speed to 60°/s | Wait 1 s |
| 9 | Set speed to 75°/s | Wait 1 s |
| 10 | Set speed to 90°/s | Wait 1 s |
| 11 | **Assert** cube IS rotating (`--rotationEnabled true`) ✓ | — |
| 12 | Disable rotation | Wait 1 s |
| 13 | **Assert** cube is NOT rotating ✓ | — |
| 14 | Set speed to 180°/s | — |
| 15 | Enable rotation | Wait 1 s |
| 16 | **Assert** cube IS rotating ✓ | — |
| 17 | Wait 2 s (observe fast rotation) | — |

---

## Integration Flow

```mermaid
flowchart TD
  Start([Start]) --> Launch["Launch Demo Application"]
  Launch --> Initialize["Plugin Initializes ACL<br/>Loads dictionaries<br/>Registers action/assertion handlers"]
  Initialize --> StartTimeline["Start Timeline<br/>Via Python script or auto-start"]
  StartTimeline --> Execute["ACL Executes Timeline Sequence<br/>For each step:<br/>1. Parse action/assertion<br/>2. Route to plugin handler<br/>3. Plugin controls cube<br/>4. Return result to ACL<br/>5. Wait for delay, if any<br/>6. Move to next step"]
  Execute --> Complete["Timeline Complete<br/>Generate test report<br/>Save to device storage"]
  Complete --> Stop([Stop])
```

Each engine plugin calls `ACL_Update(deltaTime)` every frame, allowing the ACL to:
- Progress through the timeline steps
- Handle delays and timeouts
- Execute the next action/assertion when ready
- Collect performance metrics for the performance report

---

## Running the Demo

### Prerequisites

- Android device connected via ADB
- Python 3 installed
- Demo APK built and installed for the desired platform (see the relevant plugin README for build instructions)

### Steps

1. **Set up Android directories:**
   ```shell
   python "Sample Test Resources/setup_android_directories.py"
   ```

2. **Push test resources to device:**
   ```shell
   python "Sample Test Resources/push_resources.py"
   ```

3. **Launch the timeline for the desired platform:**
   ```shell
   # Unity
   python "Sample Test Resources/Repositories/Timelines/launch_test_unity.py" TestTimeline_AutomationSample.json

   # Unreal Engine
   python "Sample Test Resources/Repositories/Timelines/launch_test_ue.py" TestTimeline_AutomationSample.json

   # Godot
   python "Sample Test Resources/Repositories/Timelines/launch_test_godot.py" TestTimeline_AutomationSample.json

   # Android Native (Jetpack)
   python "Sample Test Resources/Repositories/Timelines/launch_test_jetpack.py" TestTimeline_AutomationSample.json
   ```

4. **Pull reports after completion:**
   ```shell
   python "Sample Test Resources/pull_reports.py"
   ```

For a full explanation of each step, see the [Android Usage Guide](android-usage.md).

---

## Key Concepts Demonstrated

The Spinning Cube Demo is intentionally simple but covers all the essential UTAH concepts:

| Concept | Example |
|---------|---------|
| **Actions** | `CUBE_enableRotation`, `CUBE_setRotationSpeed` — change application state |
| **Assertions** | `CUBE_ASSERT_isRotating` — verify application state (pass/fail) |
| **Delays** | `"delay": 2000` — wait 2 seconds after a step |
| **Arguments** | `"--speed 45"`, `"--rotationEnabled true"` — parameterize actions and assertions |
| **Labels** | `"label": "Start rotation to verify cube moves"` — annotate steps for reports |
| **Cross-platform** | Same JSON files drive Unity, Unreal, Godot, and Android Native identically |
| **Reporting** | Automation and test reports generated automatically |

### Write Once, Run Everywhere

The same `TestDictionary_SpinningCube.json` and `TestTimeline_AutomationSample.json` files control all four platform implementations without modification. Changes to the test sequence only require updating the JSON files — no code changes needed.

### Easy to Extend

The demo serves as a template for more complex scenarios:
1. Add new actions/assertions to the dictionary
2. Reference them in timelines
3. Implement handlers in each engine plugin (see the plugin READMEs)
4. Maintain cross-platform compatibility automatically

---

## Related Documentation

- [Architecture](architecture.md) — How the ACL, plugins, and JSON resources fit together
- [JSON Format: Dictionary](json-format-dictionary.md) — Complete dictionary schema reference
- [JSON Format: Timeline](json-format-timeline.md) — Complete timeline schema reference
- [Android Usage Guide](android-usage.md) — Full workflow for running tests on an Android device
- [Reporting Format](reporting-format.md) — Report types and field definitions
- [Plugins/Unity/README.md](../Plugins/Unity/README.md) — Unity integration guide
- [Plugins/Unreal/README.md](../Plugins/Unreal/README.md) — Unreal Engine integration guide
- [Plugins/Godot/README.md](../Plugins/Godot/README.md) — Godot integration guide
- [Plugins/Android-Native/README.md](../Plugins/Android-Native/README.md) — Android Native integration guide
