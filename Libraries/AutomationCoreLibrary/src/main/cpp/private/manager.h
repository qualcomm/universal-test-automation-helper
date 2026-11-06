/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <iostream>
#include <map>
#include <type_traits>

#include "manager_structs.h"
#include "parse_structs.h"
#include "parser.h"
#include "timeline_player.h"
#include "utils/concurrent_queue.h"

namespace qualcomm::automation_core_library
{
    /**
     * Coordinates automation test execution: resolves dictionary-defined actions/assertions,
     * drives timeline playback, dispatches lifecycle/hook delegates, and writes reports.
     */
    class Manager
    {
    public:
        Manager(const Manager&) = delete;

        Manager& operator=(const Manager&) = delete;

        /**
         * Returns the process-wide Manager instance.
         * @return Reference to the singleton instance.
         */
        static Manager& GetInstance();

        /**
         * Loads action/assertion dictionaries from the configured dictionary repository and, if a
         * timeline name was previously queued via SaveAutoStartTimeline(), starts it immediately.
         * @note Must succeed before StartTimeline() or the priority-queue APIs can resolve any hooks.
         * @param test_automation_settings    Paths, reporting, and logging configuration to apply.
         * @return True if at least one dictionary entry was loaded, false otherwise.
         */
        bool Initialize(const ACL_TestAutomationSettings& test_automation_settings);

        /**
         * Sets the callback invoked right before a timeline begins playing.
         * @param delegate    Function pointer to invoke; replaces any previously set delegate.
         */
        void SetStartedTimelineDelegate(ACL_StartedTimelineDelegate delegate);

        /**
         * Sets the callback invoked once a timeline has fully finished (success, abort, or cancel).
         * @param delegate    Function pointer to invoke; replaces any previously set delegate.
         */
        void SetFinishedTimelineDelegate(ACL_FinishedTimelineDelegate delegate);

        /**
         * Sets the callback invoked when a sequence within the active timeline begins playing.
         * @param delegate    Function pointer to invoke; replaces any previously set delegate.
         */
        void SetStartedSequenceDelegate(ACL_StartedSequenceDelegate delegate);

        /**
         * Sets the callback invoked when a sequence within the active timeline has finished playing.
         * @param delegate    Function pointer to invoke; replaces any previously set delegate.
         */
        void SetFinishedSequenceDelegate(ACL_FinishedSequenceDelegate delegate);

        /**
         * Sets the callback invoked after each individual test step (action, assertion, or delay) completes
         * @param delegate    Function pointer to invoke; replaces any previously set delegate.
         */
        void SetTestStepFinishedDelegate(ACL_TestStepFinishedDelegate delegate);

        /**
         * Binds an action delegate to a controller/type hook key so the timeline player can invoke
         * it when a matching action step is executed.
         * @param key         Controller/type pair identifying the hook.
         * @param delegate    Function pointer to invoke when the hook key matches.
         */
        void RegisterPlayActionDelegate(const ACL_HookKey& key, ACL_PlayActionDelegate delegate);

        /**
         * Removes a previously registered action delegate.
         * @note Steps referencing this hook key will fail to resolve until a new delegate is
         * registered for the same key.
         * @param key    Controller/type pair the delegate was registered for.
         */
        void UnregisterPlayActionDelegate(const ACL_HookKey& key);

        /**
         * Binds an assertion delegate to a controller/type hook key so the timeline player can
         * invoke it when a matching assertion step is executed.
         * @param key         Controller/type pair identifying the hook.
         * @param delegate    Function pointer to invoke when the hook key matches.
         */
        void RegisterCheckAssertionDelegate(const ACL_HookKey& key, ACL_CheckAssertionDelegate delegate);

        /**
         * Removes a previously registered assertion delegate.
         * @note Steps referencing this hook key will fail to resolve until a new delegate is
         * registered for the same key.
         * @param key    Controller/type pair the delegate was registered for.
         */
        void UnregisterCheckAssertionDelegate(const ACL_HookKey& key);

        /**
         * Exposes the currently registered lifecycle/hook delegates, primarily so the timeline
         * player can look up the correct callback when executing a step.
         * @return Reference to the timeline delegate data.
         */
        const TimelinesDelegatesData& GetTimelinesDelegatesData() const;

        /**
         * Appends a row of performance metrics to the active performance report.
         * @param data               Core frame-rate metrics for the current sampling interval.
         * @param additional_data    Engine-specific metrics to append as extra report columns.
         */
        void WritePerformanceReportLine(const ACL_MetricsData& data, const ACL_AdditionalMetricsData& additional_data);

        /**
         * Appends a row to the active automation report.
         * @param args    Column values for the automation report row.
         */
        void WriteAutomationReportLine(const AutomationReportArgs& args);

        /**
         * Appends a row to the active test report.
         * @param args    Column values for the test report row.
         */
        void WriteTestReportLine(const TestReportArgs& args);

        /**
         * Parses and begins playing the named timeline from the configured timeline repository,
         * replacing any timeline already in progress.
         * @param timeline_filename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
         * @return True if the timeline was started successfully, false otherwise.
         */
        bool StartTimeline(const std::string& timeline_filename);

        /**
         * Queues a timeline filename to be started automatically once Initialize() has loaded the
         * dictionaries.
         * @note Used when the integrating application supplies a timeline via command-line or
         * intent before the automation core has finished initializing.
         * @param timeline_filename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
         */
        void SaveAutoStartTimeline(const std::string& timeline_filename);

        /**
         * Drains any priority-queued command-line/intent steps into the active timeline, then
         * advances timeline playback.
         * @note Must be called once per engine frame.
         * @param delta_time    Time elapsed since the last call, in seconds. Must be >= 0.
         */
        void Update(float delta_time);

        /**
         * Resolves and caches the platform-specific base folder that all dictionary/timeline/output
         * paths are relative to.
         * @return Absolute filesystem path to the root folder.
         */
        std::string GetRootPath();

        /**
         * Enqueues a high-priority action to run immediately after the current step ends, ahead of
         * any remaining timeline steps.
         * @param name             Alias of the action to play, as defined in the dictionary.
         * @param args             Raw argument string to be parsed against the action's expected argument types.
         * @param timeout          Maximum time, in milliseconds, to wait for the action delegate to execute before treating the step as timed out.
         * @param abort_on_fail    Whether the active timeline should be aborted if this action does not execute successfully.
         */
        void EnqueuePriorityAction(std::string name, const std::string& args, int timeout, bool abort_on_fail);

        /**
         * Enqueues a high-priority assertion to run immediately after the current step ends, ahead
         * of any remaining timeline steps.
         * @param name             Alias of the assertion to check, as defined in the dictionary.
         * @param args             Raw argument string to be parsed against the assertion's expected argument types.
         * @param duration         Minimum time, in milliseconds, the assertion must continuously hold true to be considered passed.
         * @param timeout          Maximum time, in milliseconds, to wait for the assertion to pass before treating the step as timed out.
         * @param abort_on_fail    Whether the active timeline should be aborted if this assertion fails.
         */
        void EnqueuePriorityAssert(std::string name, const std::string& args, int duration, int timeout, bool abort_on_fail);

        /**
         * Gets the report output path for the current timeline or priority steps.
         * @return Active status and output path for the current report session.
         */
        ReportOutputPath GetReportOutputPath();

        /**
         * Gets the list of available timelines from the configured timeline repository folder.
         * @note Scans the timeline repository directory for JSON files and parses their metadata.
         * Results are limited to ACL_MAX_TIMELINES_SIZE entries.
         * @return Metadata for each discovered timeline, up to ACL_MAX_TIMELINES_SIZE entries.
         */
        std::vector<TimelineInfo> GetAvailableTimelines();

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
         * @param canceledby_user    If true, fires FinishedTimelineDelegate with TIMELINE_FINISHED_CANCEL; if false, fires it with TIMELINE_FINISHED_ABORT.
         * @param comment            Reason comment describing why the timeline was cancelled.
         * @return True if a timeline was cancelled, false if no timeline was in progress.
         */
        bool CancelTimeline(bool canceledby_user, const std::string& comment);

        /**
         * Gets the current execution state of the active timeline.
         * @return TIMELINE_IDLE if no timeline is loaded, TIMELINE_RUNNING if actively executing, or
         * TIMELINE_PAUSED if paused.
         */
        ACL_TimelineState GetTimelineState();

        /**
         * Gets a complete snapshot of the current timeline execution status.
         * @return Snapshot of the current execution state. State == TIMELINE_IDLE when no timeline
         * is active.
         */
        ACL_TimelineStatus GetTimelineStatus();

    private:
        Manager();

        ~Manager();

        /**
         * Reads the enqueued items in priority_items_ and adds them to the current timeline.
         */
        void RetrievePriorityItems();

        /**
         * Registered lifecycle and per-hook delegates.
         */
        TimelinesDelegatesData timelines_delegates_data_;

        /**
         * Action dictionary entries, keyed by alias, populated by Initialize() and consulted when
         * resolving action steps referenced by name in a timeline.
         */
        std::map<std::string, Action> action_map_;

        /**
         * Assertion dictionary entries, keyed by alias, populated by Initialize() and consulted when
         * resolving assertion steps referenced by name in a timeline.
         */
        std::map<std::string, Assertion> assertion_map_;

        /**
         * Parses dictionary and timeline JSON files into the in-memory structures Manager consumes.
         */
        Parser parser_;

        /**
         * Drives playback of the currently active timeline.
         */
        TimelinePlayer timeline_player_;

        /**
         * Holds command-line/intent-enqueued steps awaiting insertion into the active timeline.
         */
        ConcurrentQueue<SequenceItem> priority_items_;

        /**
         * Timeline to auto-start once Initialize() completes; unset if none was configured.
         */
        std::optional<std::string> auto_start_timeline_;
    };
}
