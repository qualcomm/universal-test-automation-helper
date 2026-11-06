# UTAH Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.3.2] - 2026-08-11

### Added
* All plugins: `GetTimelineStatus`'s `TimelineStatus` now exposes metadata for the currently active timeline (filename, name, description, estimated time) via a new `TimelineInfo` field
  * `Unity`: `TimelineStatus.TimelineInfo`
  * `Unreal`: `FUniversalAutomationTimelineStatus::TimelineInfo`
  * `Godot`: `UniversalAutomationTimelineStatus.get_timeline_info()`
  * `Android-Native`: `TimelineStatus.timelineInfo`
* All plugins: New `TestStepFinished` notification fired whenever an individual test step (action, assertion, or delay) finishes, exposing the step type, hook data (controller, type, pre-parsed arguments, and label), success flag, and comment
  * `AutomationCoreLibrary`: `ACL_RegisterTestStepFinishedDelegate`, `ACL_TestStepFinishedData`, `ACL_ETestStepType`
  * `Unity`: `AutomationManager.LifecycleCallbacks.TestStepFinished` (`UnityEvent<TestStepFinishedData>`)
  * `Unreal`: `UUniversalAutomationSubsystem::OnUniversalAutomationTestStepFinished` (`FOnUniversalAutomationTestStepFinished`)
  * `Godot`: `UA_Manager`'s `test_step_finished` signal (`UniversalAutomationTestStepFinishedData`)
  * `Android-Native`: `UniversalAutomation.onTestStepFinishedListener`
* Add missing copyright notice comments in project files
* Added code style guidelines for all supported languages (C++, Java, Kotlin, Python, Unity C#, Unreal Blueprints/C++, Godot GDScript) under `docs/code-guidelines/`
* Added `.clang-format`/`.clang-tidy`/`javaCheckStyle` configuration and a `lint-core-library` CI pipeline job to enforce C++ and Java code style on `AutomationCoreLibrary`

### Changed
* All plugins: Removed the separate shutdown event and merged its data into the existing "timeline finished" event, which now also reports the finish reason and an optional comment; renamed the automatic-quit setting to `ExitWhenFinished` (default `true`), with a runtime setter to change it at any time
  * `Unity`: `AutomationManager.SetExitWhenFinished()`
  * `Unreal`: `UUniversalAutomationSubsystem::SetExitWhenFinished()`
  * `Godot`: `UA_Manager.set_exit_when_finished()`
  * `Android-Native`: `UniversalAutomation.setExitWhenFinished()`
* All plugins: `GetTimelineStatus`'s `CurrentTestStep` now exposes the full hook data (controller, type, and pre-parsed arguments) alongside the label, replacing the previous label-only field with a `HookData` field
  * `Unity`: `CurrentTestStepData.Label` replaced by `CurrentTestStepData.HookData`
  * `Unreal`: `FUniversalAutomationCurrentTestStepData::Label` replaced by `FUniversalAutomationCurrentTestStepData::HookData`
  * `Godot`: `UniversalAutomationCurrentTestStepData.get_label()` replaced by `get_hook_data()`
  * `Android-Native`: `CurrentTestStepData.label` replaced by `CurrentTestStepData.hookData`
* Updated all plugins C++ version to C++17 to match the library version
* Updated plugin C++ version to C++17 to match the library version
* Reorganized the .gitignore files location and removed unused binary files
* Applied BSD 3-Clause license to the project
* Reformatted `AutomationCoreLibrary` codebase to comply with the new clang-format/clang-tidy/javaCheckStyle rules
* Updated all plugins with code style guidelines for all supported languages
* `AutomationCoreLibrary`: Cleaned up redundant/restated comments following code guidelines and clarified intent where behavior was not obvious
* `AutomationCoreLibrary`: Extracted `HookKey`, `TimelinesDelegatesData`, and `ReportOutputPath` out of `Manager.h` into a new `ManagerStructs.h`

### Fixed
* `Android-Native`, `Unreal`, `Godot`: Wrapped user-code lifecycle callback invocations (timeline/sequence started/finished listeners) in try/catch to prevent unhandled exceptions in user code from crashing the native layer, matching existing `Unity` behavior
  * `Unreal`, `Godot`: Use `catch (...)` (catch-all), since C++ has no universal exception base type (unlike C#'s `Exception`) — user code could throw a non-`std::exception` value
  * `Unreal`: Enabled `bEnableExceptions` in `UniversalAutomation.Build.cs` to support try/catch in the module
* Fixed an issue where assertion steps would not write their latest state in the report before shutdown due to `abortOnFail`.
* `AutomationCoreLibrary`: Fixed a use-after-free issue when an active test step is aborted during `TimelinePlayer::Update()`

## [0.3.1] - 2026-07-01

### Added
* `AutomationCoreLibrary`: Added `CoreAPI.isManageExternalStoragePermissionGranted()` and `CoreAPI.launchIntentManageExternalStoragePermission()` — Android permission helpers for `MANAGE_EXTERNAL_STORAGE`; exposed in all plugins (`IsManageExternalStoragePermissionGranted` / `LaunchIntentManageExternalStoragePermission`)

### Fixed
* `Unity`: Added missing `AutomationManager.StartTimeline(string timelineName)` public API
* All plugins: Fixed initialization ordering issue — calling any public API before the manager's lifecycle start method (`Start` / `_ready` / `Tick`) no longer fails
  * `Unity`: Extracted initialization into `EnsureInitialized()` called from `Start()` and every public API method
  * `Godot`: Added `InitializeAutomationCore()` call to all public methods (`get_current_output_info`, `get_available_timelines`, `pause_timeline`, `resume_timeline`, `cancel_timeline`, `get_timeline_status`)
  * `Unreal`: Removed `OnPostWorldInitialization` callback; `InitializeAutomationCore()` is now called from every public method and from `Tick()`
  * `Android-Native`: Added `_isInitialized` guard to all public API methods; returns safe defaults and logs a warning if called before `initialize()`

### Changed
* All plugins: Removed per-frame `TimelineStatus` polling log to reduce log spam

## [0.3.0] - 2026-06-17

### Added
* `ACL_HookData`: added `Label` field — the optional user-defined label from the timeline JSON sequence item is now passed to action and assertion delegates alongside the existing arguments
  * All plugins expose the label in their `HookData` wrapper type (`HookData.label` / `HookData.Label` / `FUniversalAutomationHookData.Label`)
  * Sample projects updated to print the label when a hook is received
  * Sample timeline `TestTimeline_AutomationSample.json` updated with descriptive labels on each step
* Expose pause, resume and cancel timeline APIs for controlling active timeline execution
  * Unreal: Added `UUniversalAutomationSubsystem::PauseTimeline()`, `ResumeTimeline()`, `CancelTimeline()`
  * Unity: Added `AutomationManager.PauseTimeline()`, `ResumeTimeline()`, `CancelTimeline()`
  * Godot: Added `UA_Manager.pause_timeline()`, `resume_timeline()`, `cancel_timeline()`
  * Android-Native: Added `UniversalAutomation.pauseTimeline()`, `resumeTimeline()`, `cancelTimeline()`
* Expose timeline execution status API (`GetTimelineStatus`) returning a snapshot of the active timeline with the following fields: `State`, `TotalSteps`, `CompletedSteps`, `RunningTime`, `EstimatedTimeWorstCaseSeconds`, `EstimatedTimeBestCaseSeconds`, and `CurrentTestStep` (containing `Name`, `Description`, `Label`, and `Status`)
  * Unreal: Added `UUniversalAutomationSubsystem::GetTimelineStatus()`
  * Unity: Added `AutomationManager.GetTimelineStatus()`
  * Godot: Added `UA_Manager.get_timeline_status()`
  * Android-Native: Added `UniversalAutomation.getTimelineStatus()`
* New `poll_timeline_status` setting (default `true`) that caches `GetTimelineStatus` every frame for all the plugins.
* Expose available timelines API (`GetAvailableTimelines`) for listing all available timelines to run
  * Unreal: Added `UUniversalAutomationSubsystem::GetAvailableTimelines()`
  * Unity: Added `AutomationManager.GetAvailableTimelines()`
  * Godot: Added `UA_Manager.get_available_timelines()`
  * Android-Native: Added `UniversalAutomation.getAvailableTimelines()`
* All plugins: build Gradle now contains a `packageSample` task that generates the sample APK at `output/sample/UniversalAutomationSample.apk`
* `AutomationCoreLibrary`: Added support for multiple arguments using `--key value` format; arguments are now parsed into a key-value dictionary
* `Android-Native`: Added README documentation for the plugin
* Expose output folder API (`GetCurrentOutputInfo`) for Unreal, Godot, and Android-Native plugins, resolving the known issue from `[0.2.0]`
  * Unreal: Added output info support to `UniversalAutomationSubsystem`
  * Godot: Added output info support to `UniversalAutomationManager` and `UniversalAutomationOutputInfo` resource
  * Android-Native: Added output info support to `UniversalAutomationWrapper` and `AutomationTypes`
* Unity, Godot, Unreal and Android-Native sample projects now demonstrate output path usage on timeline start
  * Unity (`ExampleTestController`): subscribes to `StartedTimeline` UnityEvent to log output info
  * Godot (`spinning_cube_automation_manager`): connects to `timeline_started` signal to log output info
  * Unreal (`BP_SpinningCube`): register event delegate `onTimelineStarted` from `UniversalAutomationSubsystem` to log output info
  * Android-Native (`MainActivity`): call `getCurrentOutputInfo()` on initializing automation to log output info
* `Android-Native`: Added versioning (`versionCode` and `versionName`) to both the plugin automation plugin and sample application
* `Tools`: New python script that changes the version name and code to libraries and plugins

### Fixed
* `AutomationCoreLibrary`: Fixed `TestStep::ExecutionResultToString` return values to use consistent uppercase with spaces format, and corrected `EXEC_FAILURE_CONDITIONS_NOT_MET` string from `"FAILURE_CONDITIONS_MET"` to `"FAILURE CONDITIONS NOT MET"`
* Godot Fixed export plugin in broadcast receiver
* Unreal Removed broadcast receiver dependency from UPL
* Updated build Gradle and dependencies for proper library copying
* `Sample Test Resources`: Fixed `launch_test.py` activity name lookup crashing when activity is not found; fixed `.bat` launcher scripts not pausing on Python script errors
* `Sample Test Resources`: Fixed app launch through timeline when switching from immersive view by sending `KEYCODE_HOME` before `am start`; added `HomeBeforeLaunch` configuration support
* `Sample Test Resources`: Fixed adb commands to support paths and package names containing spaces

## [0.2.1] - 2026-04-07

### Fixed
* `AutomationCoreLibrary`: Fixed `AbortOnFail` not triggering in `ActionTestStep` and `AssertionTestStep` when a step finished with failure

## [0.2.0] - 2026-03-24

### Added
* New `Plugin/Android-Native`
  * Create Android-native automation plugin
  * Create Android-native automation sample project using Jetpack compose
* Move app-specific configuration to single XML config file for test resources 
* Expose output folder API call for writing additional reports and Unity integration

### Removed
* Removed `Libraries/AutomationBroadcastReceiver`, now java code is inside `Libraries/AutomationCoreLibrary`

### Fixed
* Command-line automation does not generate reports 

### Known Issues
*  Expose output folder not integrated with Unreal, Godot and Andrid-Native

## [0.1.0] - 2026-01-23

### First release

This is the first release of *UTAH <Universal Test Automation Helper>*.

The following subprojects are supported:
* `Libraries/AutomationCoreLibrary`: C++ library that supports Automation Core implementation.
* `Libraries/AutomationBroadcastReceiver`: Java library that receives intents for autorun automation with Automation Core Libary.
* `Plugins/Unity`: Unity packages and sample project integrating Automation libraries.
* `Plugins/Unreal`: Unreal plugin and sample project integrating Automation libraries.
* `Plugins/Godot`:  Godot addon and sample project integrating Automation libraries.
* `SampleTestResources`: Automation resources for sample projects including all scripting files to run easily.
