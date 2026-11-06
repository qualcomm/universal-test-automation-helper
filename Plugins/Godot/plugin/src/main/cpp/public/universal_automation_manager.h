/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <automation_core_library.h>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/binder_common.hpp>
#include <universal_automation_resources.h>

namespace godot
{
    class Timer;
    class UniversalAutomationPerformanceManager;

    /**
     * Manager class for handling automation workflows in Godot using ACL (Automation Core Library).
     * It manages lifecycle events, performance reporting, and hook-based automation actions.
     * @see UniversalAutomationPerformanceManager
     */
    class UniversalAutomationManager : public Node
    {
        GDCLASS(UniversalAutomationManager, Node)

    private:
        /**
         * Initializes the automation core by setting up ACL and performance reporting timer.
         * @note This should be called once during the node's lifecycle.
         * @return true if the core is initialized (or was already initialized); false if
         * initialization could not proceed (permission not yet granted on Android).
         */
        bool InitializeAutomationCore();

        /**
         * Obtains from scene tree the Godot autoload singleton for Automation Manager.
         * @return Pointer to the automation manager in the scene tree.
         */
        static UniversalAutomationManager* GetAutoloadSingleton();

        /**
         * Static function called when a timeline starts.
         * @param timeline_name    Name of the started timeline.
         */
        static void OnStartedTimeline(const char* timeline_name);

        /**
         * Static function called when a timeline finishes.
         * @param timeline_name    Name of the finished timeline.
         * @param data             Data describing the reason and comment for the finish.
         */
        static void OnFinishedTimeline(const char* timeline_name, ACL_TimelineFinishedData data);

        /**
         * Static function called when a sequence starts.
         * @param sequence_name    Name of the started sequence.
         */
        static void OnStartedSequence(const char* sequence_name);

        /**
         * Static function called when a sequence finishes.
         * @param sequence_name    Name of the finished sequence.
         */
        static void OnFinishedSequence(const char* sequence_name);

        /**
         * Static function called when a test step (action, assertion, or delay) has finished.
         * @param test_step_finished_data    Data describing the finished test step.
         */
        static void OnTestStepFinished(ACL_TestStepFinishedData test_step_finished_data);

        /**
         * Static function called to play a generic action in the engine.
         * @param hook_data    Information about the hook to be played.
         * @return Result of the action execution.
         */
        static ACL_ActionResult OnPlayAction_Generic(ACL_HookData hook_data);

        /**
         * Static function called to check a generic assertion in the engine.
         * @param hook_data    Information about the hook to be checked.
         * @return Result of the assertion check.
         */
        static ACL_AssertionResult OnCheckAssert_Generic(ACL_HookData hook_data);

        /**
         * Starts the performance report.
         * It starts the update timer for submitting metrics to ACL.
         */
        void StartPerformanceReport();

        /**
         * Finishes the performance report.
         * It stops the update timer for submitting metrics to ACL.
         */
        void FinishPerformanceReport();

        /**
         * Updates performance data.
         * Submits performance metrics to ACL.
         */
        void UpdatePerformanceReport();

        /**
         * Calls the registered play action callable.
         * @param data      Hook data used to identify and execute the action.
         * @return Result data of the action execution.
         */
        Ref<UniversalAutomationActionResultData> CallPlayAction(const Ref<UniversalAutomationHookData>& data);

        /**
         * Calls the registered assertion check callable.
         * @param data      Hook data used to identify and execute the assertion.
         * @return Result data of the assertion check.
         */
        Ref<UniversalAutomationAssertionResultData> CallCheckAssertion(const Ref<UniversalAutomationHookData>& data);

        /**
         * Timer used to periodically submit performance metrics to ACL.
         */
        Timer* performance_metrics_timer_ = nullptr;

        /**
         * Manager responsible for collecting and formatting performance data.
         */
        UniversalAutomationPerformanceManager* performance_manager_ = nullptr;

        /**
         * Map of registered play action callables, keyed by hook key.
         */
        Dictionary play_action_callable_map_;

        /**
         * Map of registered assertion check callables, keyed by hook key.
         */
        Dictionary check_assertion_callable_map_;

        /**
         * Whether to poll timeline status every _process() frame.
         */
        bool poll_timeline_status_ = true;

        /**
         * When true (default), the application will quit automatically when the timeline finishes.
         * Configured via addons/universal-automation/exit_when_finished in Project Settings.
         */
        static bool exit_when_finished_;

        /**
         * Cached timeline status, updated every frame when poll_timeline_status_ is true.
         */
        Ref<UniversalAutomationTimelineStatus> cached_timeline_status_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Constructor for the automation manager.
         */
        UniversalAutomationManager();

        /**
         * Destructor for the automation manager.
         */
        ~UniversalAutomationManager();

        /**
         * Called every frame to process logic.
         * @param delta    Time elapsed since the last frame, in seconds.
         */
        void _process(double delta) override;

        /**
         * Called when the node is added to the scene.
         * Initializes automation core and performance reporting.
         */
        void _ready() override;

        /**
         * Returns whether the MANAGE_EXTERNAL_STORAGE permission is granted.
         * Always returns true on non-Android platforms.
         */
        bool IsManageExternalStoragePermissionGranted() const;

        /**
         * Launches the system settings screen to let the user grant MANAGE_EXTERNAL_STORAGE.
         * Returns false if the permission is already granted or on non-Android platforms.
         */
        bool LaunchIntentManageExternalStoragePermission();

        /**
         * Starts a timeline by filename.
         * @param timeline_filename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
         * @note Use GetAvailableTimelines() to retrieve the list of valid filenames.
         */
        void StartTimeline(const String& timeline_filename);

        /**
         * Registers a callable for a play action hook.
         * @param key                 Hook key used to identify the action.
         * @param play_action_callable Callable to be executed for the action.
         * @return True if registration was successful, false otherwise.
         */
        bool RegisterPlayActionCallable(Ref<UniversalAutomationHookKey> key, Callable play_action_callable);

        /**
         * Registers a callable for an assertion check hook.
         * @param key                    Hook key used to identify the assertion.
         * @param check_assertion_callable Callable to be executed for the assertion.
         * @return True if registration was successful, false otherwise.
         */
        bool RegisterCheckAssertionCallable(Ref<UniversalAutomationHookKey> key, Callable check_assertion_callable);

        /**
         * Gets the current output information where reports are being saved.
         * This path can be used by integrating applications to save additional files
         * alongside the automation reports. Works for both timeline reports and command-line reports.
         * @return Output information containing active status and output path.
         */
        Ref<UniversalAutomationOutputInfo> GetCurrentOutputInfo();

        /**
         * Gets the list of available timelines from the configured timeline repository.
         * @return Typed array of UniversalAutomationTimelineInfo entries for each valid timeline found.
         */
        TypedArray<UniversalAutomationTimelineInfo> GetAvailableTimelines();

        /**
         * Pauses the active timeline execution.
         * @return True if successfully paused, false if no timeline is running or already paused.
         */
        bool PauseTimeline();

        /**
         * Resumes a previously paused timeline execution.
         * @return True if successfully resumed, false if no timeline is running or not paused.
         */
        bool ResumeTimeline();

        /**
         * Cancels the active timeline execution.
         * Fires timeline_finished signal with Cancel reason.
         * @return True if a timeline was cancelled, false if no timeline was in progress.
         */
        bool CancelTimeline();

        /**
         * Gets the current timeline execution status.
         * When addons/universal-automation/poll_timeline_status is true in Project Settings,
         * returns the value cached during the last _process() frame at no extra native-call cost.
         * When polling is disabled, calls ACL_GetTimelineStatus() directly.
         * @return Ref to UniversalAutomationTimelineStatus snapshot (never null).
         */
        Ref<UniversalAutomationTimelineStatus> GetTimelineStatus();

        /**
         * Sets whether the application should quit automatically when the timeline finishes.
         * Defaults to the value configured in Project Settings
         * (addons/universal-automation/exit_when_finished, true by default).
         * @param value    True to quit when finished.
         */
        void SetExitWhenFinished(bool value);
    };
}
