# Universal Test Automation Helper — Architecture

This document provides an overview of the Universal Test Automation Helper architecture, focusing on three key components: the native Automation Core Library (ACL), plugin engine integrations, and JSON resource files.

---

## 1. Native Library — ACL (C++)

The Automation Core Library (ACL) is a cross-platform C++ library that serves as the foundation for the Universal Test Automation Helper system. It provides a standardized way to automate testing and interactions across different game engines and platforms.

### Core Components

```mermaid
classDiagram
  namespace AutomationCoreLibrary {
    class Manager {
      +Initialize()
      +StartTimeline()
      +Update()
      +RegisterPlayActionDelegate()
      +RegisterCheckAssertionDelegate()
      +EnqueuePriorityAction()
      +EnqueuePriorityAssert()
      -TimelinesDelegatesData
      -ActionMap
      -AssertionMap
      -Parser
      -TimelinePlayer
      -PriorityItems: ConcurrentQueue
    }
    class Parser {
      +ParseDictionaries()
      +ParseTimeline()
      +ParseSequenceItem()
    }
    class TimelinePlayer {
      +StartTimeline()
      +Update()
      +EnqueuePriorityTestStep()
      -ActiveTestStep
      -TimelinePlayerData
      -PrioritySteps: Queue
    }
  }
  namespace Reports {
    class AutomationReport
    class TestReport
    class PerformanceReport
  }
  Manager *-- Parser : contains
  Manager *-- TimelinePlayer : contains
  Manager --> AutomationReport : writes to
  Manager --> TestReport : writes to
  Manager --> PerformanceReport : writes to
  Parser ..> TimelinePlayer : provides data
  TimelinePlayer --> Manager : delegates callbacks
  note for Manager "Singleton pattern; central coordinator for automation operations; manages delegate maps for actions and assertions."
  note for Parser "Handles JSON parsing for dictionaries and timelines."
  note for TimelinePlayer "Executes sequences and manages test steps; supports a priority queue for runtime-injected steps."
```

### Key Features

1. **Delegate System** — The ACL uses a delegate-based architecture to handle events and callbacks between the native library and the engine-specific plugins. The Manager maintains delegate maps that route action and assertion requests to the appropriate engine-specific implementations.
2. **Hook System** — Provides a mechanism for registering and executing actions and assertions through a controller/type key system. The system supports a **generic hook registration** using empty strings `{"", ""}` that acts as a catch-all for all actions and assertions, allowing plugins to implement a single handler that routes to specific implementations.
3. **Timeline Execution** — Manages the execution of automation sequences defined in timeline JSON files. The `TimelinePlayer` processes sequences step-by-step, executing actions and assertions in order.
4. **Timeline Control** — Supports pausing, resuming, and cancelling active timelines (`ACL_PauseTimeline`, `ACL_ResumeTimeline`, `ACL_CancelTimeline`), giving integrating applications full control over test execution flow.
5. **Priority Queue System** — Supports runtime injection of high-priority actions and assertions via a thread-safe `ConcurrentQueue`, allowing dynamic test modifications during execution.
6. **Report Generation** — Automatically produces three types of CSV reports during and after a test run: the **Automation Report** (step-by-step execution log for developers), the **Test Report** (assertion pass/fail outcomes for QA), and the **Performance Report** (frame rate and hardware metrics collected via `ACL_SubmitPerformanceMetrics`).
7. **Cross-Platform Support** — Designed to work across multiple platforms (Android, Windows, Linux) with appropriate platform-specific adaptations.

### Core API

The ACL exposes a C-style API to ensure compatibility across different languages and platforms. All functions are declared in `AutomationCoreLibrary.h`.

#### Lifecycle

```cpp
// Initialize the automation system (must be called first)
ACL_DLLEXPORT bool ACL_Initialize(const ACL_TestAutomationSettings& testAutomationSettings);

// Advance all active timers and running test steps (call once per engine frame)
ACL_DLLEXPORT void ACL_Update(float deltaTime);
```

#### Timeline control

```cpp
// Start a timeline by filename (relative to the configured timeline repository folder)
ACL_DLLEXPORT bool ACL_StartTimeline(const char* timelineName);

// Pause the active timeline (preserves current step state; elapsed time frozen)
ACL_DLLEXPORT bool ACL_PauseTimeline();

// Resume a previously paused timeline
ACL_DLLEXPORT bool ACL_ResumeTimeline();

// Cancel the active timeline (fires ACL_FinishedTimelineDelegate with TIMELINE_FINISHED_CANCEL)
ACL_DLLEXPORT bool ACL_CancelTimeline();
```

#### Timeline status

```cpp
// Get the current execution state (IDLE / RUNNING / PAUSED)
ACL_DLLEXPORT ACL_ETimelineState ACL_GetTimelineState();

// Get a full snapshot of the active timeline's execution progress
ACL_DLLEXPORT ACL_TimelineStatus ACL_GetTimelineStatus();

// Scan the timeline repository and return metadata for all discovered timelines
ACL_DLLEXPORT ACL_AvailableTimelines ACL_GetAvailableTimelines();

// Get the active report output path (usable for saving additional files alongside reports)
ACL_DLLEXPORT ACL_OutputInfo ACL_GetCurrentOutputInfo();
```

#### Performance metrics

```cpp
// Submit one frame's performance metrics to the performance report
ACL_DLLEXPORT void ACL_SubmitPerformanceMetrics(const ACL_MetricsData& data, const ACL_AdditionalMetricsData& additionalData);
```

#### Hook delegates (action/assertion routing)

```cpp
// Register a delegate for a specific controller/type hook key.
// Pass an empty ("", "") key to register a catch-all for any unmatched hook.
ACL_DLLEXPORT void ACL_RegisterPlayActionDelegate(ACL_HookKey key, ACL_PlayActionDelegate delegate);
ACL_DLLEXPORT void ACL_RegisterCheckAssertionDelegate(ACL_HookKey key, ACL_CheckAssertionDelegate delegate);

// Unregister a previously registered delegate
ACL_DLLEXPORT void ACL_UnregisterPlayActionDelegate(ACL_HookKey key);
ACL_DLLEXPORT void ACL_UnregisterCheckAssertionDelegate(ACL_HookKey key);
```

#### Lifecycle event delegates

```cpp
// Fired when a timeline starts (param: timeline name)
ACL_DLLEXPORT void ACL_RegisterStartedTimelineDelegate(ACL_StartedTimelineDelegate delegate);

// Fired when a timeline finishes (params: timeline name, ACL_TimelineFinishedData)
ACL_DLLEXPORT void ACL_RegisterFinishedTimelineDelegate(ACL_FinishedTimelineDelegate delegate);

// Fired when a sequence starts (param: sequence name)
ACL_DLLEXPORT void ACL_RegisterStartedSequenceDelegate(ACL_StartedSequenceDelegate delegate);

// Fired when a sequence finishes (param: sequence name)
ACL_DLLEXPORT void ACL_RegisterFinishedSequenceDelegate(ACL_FinishedSequenceDelegate delegate);

// Fired after each test step completes (param: ACL_TestStepFinishedData)
ACL_DLLEXPORT void ACL_RegisterTestStepFinishedDelegate(ACL_TestStepFinishedDelegate delegate);
```

#### Key data types

**Settings** — passed to `ACL_Initialize`:

```cpp
struct ACL_TestAutomationSettings
{
    char AppId[128];                          // App identifier for report headers and compatibility checks
    char AppVersion[128];                     // App version string for report headers
    ACL_TestAutomationSettingsPaths SettingsPaths; // Paths to dictionaries, timelines, and output folder
    bool bUseUserDocumentDirAsRootForWindows; // Root paths at Documents folder on Windows (default: true)
    bool bEnableReporting;                    // Write CSV reports to disk (default: true)
    char ReportFormatCulture[128];            // Locale for numeric/date formatting in reports (e.g. "en-US")
    bool bUseSemicolonSeparator;              // Use ";" instead of "," as CSV separator (default: false)
    ACL_ELogVerbosity MinLogVerbosityLevel;   // Minimum log severity (default: LOG_INFO)
};

struct ACL_TestAutomationSettingsPaths
{
    char RootFolder[128];           // Base folder; all other paths are relative to this
    char DictionaryRepository[128]; // Subfolder scanned for dictionary JSON files
    char TimelineRepository[128];   // Subfolder scanned for timeline JSON files
    char OutputFolder[128];         // Subfolder where reports are written
};
```

**Hook data** — received by action/assertion delegates:

```cpp
struct ACL_HookData
{
    ACL_HookKey HookKey;           // Controller/type pair identifying the hook
    ACL_Arguments HookArguments;   // Pre-parsed key-value argument pairs (see below)
    char Label[128];               // Optional user-defined label from the timeline JSON step; empty if absent
};

struct ACL_HookKey
{
    char Controller[128]; // Controller identifier (e.g. "spinning cube")
    char Type[128];       // Type identifier (e.g. "setRotationEnabled")
};

// Arguments are pre-parsed from the "--key value" string in the JSON into key-value pairs.
// Legacy plain-string arguments are stored under the key "default".
struct ACL_Arguments
{
    ACL_Argument Arguments[16]; // Up to 16 key-value pairs
    int NumberOfArguments;      // Number of valid entries in Arguments
};

struct ACL_Argument
{
    char Key[128];   // Argument name (e.g. "count")
    char Value[128]; // Argument value (e.g. "2")
};
```

**Timeline state** — returned by `ACL_GetTimelineState()` and `ACL_GetTimelineStatus()`:

```cpp
enum ACL_ETimelineState
{
    TIMELINE_IDLE    = 0, // No timeline loaded or running
    TIMELINE_RUNNING = 1, // Timeline actively executing
    TIMELINE_PAUSED  = 2  // Timeline loaded but paused
};

struct ACL_TimelineStatus
{
    ACL_ETimelineState State;
    ACL_TimelineInfo TimelineInfo;          // Metadata of the active timeline
    int TotalSteps;                         // Total step count (actions + assertions + delays)
    int CompletedSteps;                     // Steps completed so far
    float RunningTime;                      // Elapsed seconds since start (frozen while paused)
    float EstimatedTimeWorstCaseSeconds;    // Worst-case estimated total time
    float EstimatedTimeBestCaseSeconds;     // Best-case estimated total time
    ACL_CurrentTestStepData CurrentTestStep; // Snapshot of the currently executing step
};

struct ACL_TimelineInfo
{
    char FileName[128];     // Filename including extension (pass to ACL_StartTimeline)
    char Name[128];         // Human-readable name from metadata.name
    char Description[128];  // Description from metadata.description
    char EstimatedTime[128]; // Estimated time from metadata.estimatedTime
};
```

**Timeline finish reason** — received by `ACL_FinishedTimelineDelegate`:

```cpp
enum ACL_ETimelineFinishedReason
{
    TIMELINE_FINISHED_SUCCESS = 0, // All steps completed normally
    TIMELINE_FINISHED_ABORT   = 1, // A step with abortOnFail=true failed
    TIMELINE_FINISHED_CANCEL  = 2  // ACL_CancelTimeline() was called
};

struct ACL_TimelineFinishedData
{
    ACL_ETimelineFinishedReason FinishedReason;
    char Comment[128]; // Explanation for ABORT; empty for SUCCESS/CANCEL
};
```

**Test step finished data** — received by `ACL_TestStepFinishedDelegate`:

```cpp
enum ACL_ETestStepType
{
    STEP_TYPE_ACTION    = 0,
    STEP_TYPE_ASSERTION = 1,
    STEP_TYPE_DELAY     = 2
};

struct ACL_TestStepFinishedData
{
    ACL_ETestStepType Type;
    ACL_HookData Hook;      // Hook key, arguments, and label for this step
    bool HasSuccess;        // Whether the step finished successfully
    char Comment[512];      // Free-text outcome explanation (mirrors the report Comment field)
};
```

### Internal Architecture

The ACL is structured around a central `Manager` class that coordinates all automation activities:

1. **Manager** — Singleton class (accessed via `GetInstance()`) that manages the automation core operations, including:
   - Timeline execution coordination
   - Delegate registration and callback routing
   - Report generation (automation, test, and performance reports)
   - Priority queue management for runtime-injected steps
2. **Parser** — Handles parsing of JSON dictionary and timeline files into internal data structures. Validates app compatibility and version requirements.
3. **TimelinePlayer** — Executes timelines and sequences, managing the flow of automation steps. Maintains an active test step and processes both regular and priority queues.
4. **Delegate Maps** — The Manager maintains maps of registered delegates (`PlayActionDelegateMap` and `CheckAssertionDelegateMap`) that route requests from the timeline to engine-specific implementations.

### Delegate Callback Flow

```mermaid
sequenceDiagram
  participant Manager as ACL Manager
  participant API as C API Layer
  participant Plugin as Engine Plugin
  participant Game as Game Code

  Manager->>API: Execute Action/Assertion
  API->>Plugin: Invoke Delegate Callback
  Plugin->>Game: Call Engine-Specific Handler
  Game-->>Plugin: Return Result
  Plugin-->>API: Convert to ACL Result
  API-->>Manager: Return ACL_ActionResult/ACL_AssertionResult
  Note right of API: C-style callbacks ensure cross-language compatibility
  Note right of Plugin: Plugin converts between native types and ACL types
```

The ACL uses a callback bridge pattern to connect the C API with engine-specific implementations.

---

## 2. Plugin Engine Integrations

The Universal Test Automation Helper system supports multiple game engines through dedicated plugins. Each plugin bridges the native ACL with the specific engine's architecture and capabilities.

```mermaid
flowchart LR
  subgraph ACL["Automation Core Library"]
    CAPI["C API Layer"]
  end
  subgraph Godot["Godot Plugin"]
    GDExtension["GDExtension Bridge"]
    GodotManager["UniversalAutomationManager"]
  end
  subgraph Unity["Unity Plugin"]
    PInvoke["P/Invoke Bridge"]
    UnityManager["UniversalAutomationManager"]
  end
  subgraph Unreal["Unreal Plugin"]
    Module["Module System"]
    UnrealSubsystem["UniversalAutomationSubsystem"]
  end
  subgraph AndroidNative["Android Native Plugin"]
    JNI["JNI Bridge"]
    KotlinAPI["UniversalAutomation Kotlin API"]
  end
  ACL --> Godot
  ACL --> Unity
  ACL --> Unreal
  ACL --> AndroidNative
```

### Supported Engines

| Engine | Plugin location |
|--------|----------------|
| Android Native | [`Plugins/Android-Native`](../Plugins/Android-Native/README.md) |
| Godot | [`Plugins/Godot`](../Plugins/Godot/README.md) |
| Unity | [`Plugins/Unity`](../Plugins/Unity/README.md) |
| Unreal Engine | [`Plugins/Unreal`](../Plugins/Unreal/README.md) |

### Integration Pattern

Each engine plugin follows a similar integration pattern:

1. **Native Bridge** — Connects the C++ ACL to the engine's native or scripting layer using the appropriate interop mechanism:
   - **Godot**: GDExtension for native C++ integration
   - **Unity**: P/Invoke for C# to native interop
   - **Unreal**: Module system for native C++ integration
   - **Android Native**: JNI bridge for Kotlin/Java interop
2. **Engine-Specific Manager** — Implements a manager class that handles:
   - ACL initialization and configuration
   - Frame-by-frame updates
   - Communication between engine and ACL
3. **Hook Implementation** — Provides engine-specific implementations of actions and assertions using a generic delegate pattern that routes to specific handlers based on controller/type keys.
4. **Performance Monitoring** — Collects engine-specific performance metrics and submits them to the ACL for reporting.
5. **Event System** — Uses the engine's native event/signal system to notify game code of automation lifecycle events (timeline started/finished, sequence started/finished).

---

## 3. JSON Resource Files

The Universal Test Automation Helper system uses JSON files to define automation resources, including dictionaries of actions/assertions and timelines that sequence these operations.

```mermaid
flowchart TB
  subgraph JSON["JSON Resources"]
    subgraph Dictionaries
      DictIndex["index.json<br/>Lists available dictionaries and app compatibility"]
      DictFiles["Dictionary Files<br/>Define actions and assertions with hooks and metadata"]
    end
    subgraph Timelines
      TimelineFiles["Timeline Files<br/>Define sequences of actions and assertions to execute"]
    end
  end
  DictIndex -->|references| DictFiles
  TimelineFiles -->|uses| DictFiles
```

### File Types

There are two types of JSON resource files:

- **Dictionary files** — Define the available actions and assertions
- **Timeline files** — Define sequences of actions and assertions to execute

### Dictionary Files

Dictionary files define the available actions and assertions that can be used in automation sequences.

**`index.json`** — Lists all available dictionaries and their compatibility with different applications:

```json
{
  "formatVersion": 2,
  "supportedApps": [
    {
      "name": "com.qualcomm.automation.sample.unity",
      "minAppVersion": {"major": 0, "minor": 1}
    }
  ],
  "dictionaries": [
    {
      "name": "Spinning Cube",
      "description": "Interaction with the sample spinning cube.",
      "filename": "TestDictionary_SpinningCube.json"
    }
  ]
}
```

**Specific dictionary files** — Define the actions and assertions for a specific domain:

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
      "description": "Enables cube rotation",
      "supportedApps": [...],
      "hook": {
        "controller": "spinning cube",
        "type": "setRotationEnabled",
        "arguments": "true"
      }
    }
  ],
  "assertions": [
    {
      "name": "CUBE_ASSERT_isRotating",
      "description": "Checks if the cube is currently rotating.",
      "acceptsArguments": true,
      "supportedApps": [...],
      "hook": {
        "controller": "spinning cube",
        "type": "isRotating",
        "arguments": "true"
      }
    }
  ]
}
```

For the full dictionary JSON specification, see [JSON Format: Dictionary](json-format-dictionary.md).

### Timeline Files

Timeline files define sequences of actions and assertions to be executed:

```json
{
  "metadata": {
    "name": "Automation Sample",
    "description": "Showcases basic automation commands from the Automation sample.",
    "estimatedTime": "<2min",
    "formatVersion": 2,
    "supportedApps": [...]
  },
  "timeline": [
    {
      "name": "Spinning Cube",
      "description": "Showcases basic automation commands from the Automation sample.",
      "estimatedTime": "<2min",
      "sequence": [
        {"play": "CUBE_enableRotation", "delay": 2000},
        {"play": "CUBE_disableRotation", "delay": 2000},
        {"assert": "CUBE_ASSERT_isRotating", "arguments": "false"},
        {"play": "CUBE_enableRotation"},
        {"play": "CUBE_setRotationSpeed", "arguments": "45", "delay": 1000},
        {"assert": "CUBE_ASSERT_isRotating", "arguments": "true"}
      ]
    }
  ]
}
```

For the full timeline JSON specification, see [JSON Format: Timeline](json-format-timeline.md).

### Key Concepts

1. **Actions vs. Assertions**:
   - **Actions** perform operations in the application (e.g., enabling rotation, setting speed)
   - **Assertions** verify conditions and can pass or fail (e.g., checking if rotation is enabled)
2. **Hooks** — Connect action/assertion names to specific implementations in the engine plugins through controller/type pairs. The hook system allows the same action name to map to different implementations across engines.
3. **Arguments** — Allow parameterization of actions and assertions. Arguments can be required or optional, and are passed as strings that the implementation parses.
4. **Delays** — Control timing between automation steps, specified in milliseconds. Delays can be applied after actions or assertions.
5. **App Compatibility** — Each action and assertion specifies which applications and versions support it, allowing the Parser to validate compatibility before execution.

---

## 4. System Integration Flow

```mermaid
sequenceDiagram
  participant App as Game/Application
  participant Plugin as Engine Plugin
  participant Manager as ACL Manager
  participant Parser
  participant Player as TimelinePlayer
  participant JSON as JSON Resources

  App->>Plugin: Initialize Plugin
  Plugin->>Manager: ACL_Initialize()
  Manager->>Parser: Load Dictionaries
  Parser->>JSON: Read Dictionary Files
  JSON-->>Parser: Dictionary Data
  Parser-->>Manager: ActionMap & AssertionMap

  App->>Plugin: Register Action/Assertion Handlers
  Plugin->>Manager: ACL_RegisterPlayActionDelegate()
  Plugin->>Manager: ACL_RegisterCheckAssertionDelegate()

  App->>Plugin: Start Timeline
  Plugin->>Manager: ACL_StartTimeline()
  Manager->>Parser: ParseTimeline()
  Parser->>JSON: Read Timeline File
  JSON-->>Parser: Timeline Data
  Parser-->>Manager: TimelineData
  Manager->>Player: StartTimeline()

  loop Each Frame
    App->>Plugin: Update
    Plugin->>Manager: ACL_Update(deltaTime)
    Manager->>Player: Update(deltaTime)
    alt Action Step
      Player->>Manager: Execute Action (via delegate)
      Manager->>Plugin: Invoke PlayActionDelegate
      Plugin->>App: Execute Engine-Specific Implementation
      App-->>Plugin: Return Result
      Plugin-->>Manager: Return ACL_ActionResult
      Manager-->>Player: Action Complete
    else Assertion Step
      Player->>Manager: Execute Assertion (via delegate)
      Manager->>Plugin: Invoke CheckAssertionDelegate
      Plugin->>App: Check Condition
      App-->>Plugin: Return Result
      Plugin-->>Manager: Return ACL_AssertionResult
      Manager-->>Player: Assertion Complete
    end
  end

  Player->>Manager: Timeline Complete
  Manager->>Plugin: OnFinishedTimeline callback
  Plugin->>App: Signal Timeline Finished
```

The overall flow of a UTAH automation run:

1. The application initializes the ACL via `ACL_Initialize()` with settings pointing to the JSON resource directories.
2. A timeline is started via `ACL_StartTimeline()` (or auto-started via `ACL_AutoStartTimeline()`).
3. The Parser reads and validates the timeline and dictionary JSON files.
4. The `TimelinePlayer` begins executing steps sequentially.
5. For each step, the Manager looks up the registered delegate for the hook's controller/type key and invokes it.
6. The engine plugin's delegate implementation performs the action or evaluates the assertion.
7. Results are collected and written to the report files (performance, test, and automation reports).
8. On completion, reports are available in the configured output directory.

For report format details, see [Reporting Format](reporting-format.md).

---

## Related Documentation

- [JSON Format: Dictionary](json-format-dictionary.md) — Complete reference for dictionary file format
- [JSON Format: Timeline](json-format-timeline.md) — Complete reference for timeline file format
- [Reporting Format](reporting-format.md) — Report types and field definitions
- [Android Usage Guide](android-usage.md) — How to run automation on an Android device
- [Command-line Input](command-line.md) — Remote command execution via Android intents
- [Platform-Specific Notes](platform-notes.md) — Platform configuration details
