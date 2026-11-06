/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <chrono>
#include <memory>
#include <optional>
#include <string>

#include "report_writer/automation_report.h"
#include "report_writer/performance_report.h"
#include "report_writer/test_report.h"
#include "timeline_structs.h"

namespace qualcomm::automation_core_library
{
    /**
     * Report writers for the two per-sequence report types (automation + test).
     */
    struct SequenceReportData
    {
        /**
         * Writer for the per-sequence automation report (one row per action/assertion execution).
         */
        std::shared_ptr<AutomationReport> automation_report;

        /**
         * Writer for the per-sequence test report (one row per assertion's final outcome).
         */
        std::shared_ptr<TestReport> test_report;
    };

    /**
     * Report writers active for the current timeline (per-sequence reports plus the
     * single performance report shared across the whole timeline).
     */
    struct TimelineReportData
    {
        /**
         * Automation/test report writers for the currently active sequence.
         */
        SequenceReportData sequence_report_data;

        /**
         * Performance report writer shared across all sequences of the timeline.
         */
        std::shared_ptr<PerformanceReport> performance_report;
    };

    /**
     * Drives execution of a timeline: advances through sequences/test steps, tracks
     * pause/cancel state, and writes the associated reports.
     */
    class TimelinePlayer
    {
    public:
        TimelinePlayer();

        /**
         * Replaces any timeline already in progress with timelineData, opens the report writers
         * for its first sequence, and marks the timeline as running (unpaused).
         * @param timeline_data    Parsed timeline to start playing.
         * @return True if the timeline was started successfully, false otherwise.
         */
        bool StartTimeline(TimelineData timeline_data);

        /**
         * Advances the active test step (or drains queued priority steps if none is active),
         * then advances to the next sequence/timeline once the current one completes.
         * @note No-ops when paused or no timeline/priority step is active. Must be called once per
         * engine frame.
         * @param delta_time    Time elapsed since the last call, in seconds. Must be >= 0.
         */
        void Update(float delta_time);

        /**
         * Exposes the report writers for the currently active timeline (or priority steps),
         * so Manager can append rows for the given execution as steps complete.
         * @return Reference to the timeline report data.
         */
        const TimelineReportData& GetTimelineReportData();

        /**
         * Enqueues a high-priority test step to run immediately after the current step ends, ahead
         * of any remaining timeline steps.
         * @param step    Test step to enqueue.
         */
        void EnqueuePriorityTestStep(const std::shared_ptr<TestStep>& step);

        /**
         * Checks whether a timeline is currently in progress.
         * @return True if a timeline is in progress, false otherwise.
         */
        bool IsTimelineInProgress();

        /**
         * Checks whether the timeline execution is currently paused.
         * @return True if a timeline is loaded and paused, false otherwise.
         */
        bool IsPaused() const;

        /**
         * Pauses the active timeline execution.
         * @note The current test step is preserved and resumes from its current state.
         * @return True if successfully paused, false if no timeline is running or already paused.
         */
        bool Pause();

        /**
         * Resumes a previously paused timeline execution.
         * @return True if successfully resumed, false if no timeline is running or not paused.
         */
        bool Resume();

        /**
         * Cancels the active timeline execution.
         * @note Stops the current step, drains all pending steps and sequences, and fires
         * FinishedTimelineDelegate.
         * @param canceledby_user    If true, fires FinishedTimelineDelegate with TIMELINE_FINISHED_CANCEL; if false, fires it with TIMELINE_FINISHED_ABORT.
         * @param comment            Reason comment describing why the timeline was cancelled.
         * @return True if a timeline was cancelled, false if no timeline was in progress.
         */
        bool Cancel(bool canceledby_user, const std::string& comment);

        /**
         * Gets the output path for the current timeline.
         * @return Absolute filesystem path where timeline reports are written, or empty string if
         * no timeline is active.
         */
        std::string GetTimelineOutputPath();

        /**
         * Gets the output path for priority steps reports.
         * @return Absolute filesystem path where priority-step reports are written, or empty string
         * if no priority reports exist.
         */
        std::string GetPriorityStepsOutputPath();

        /**
         * Gets a complete snapshot of the current timeline execution status.
         * @return Snapshot of the current execution state. State == TIMELINE_IDLE when no timeline
         * is active.
         */
        ACL_TimelineStatus GetTimelineStatus();

    private:
        /**
         * Internal state that only exists while a timeline is actively running.
         */
        struct TimelinePlayerData
        {
            /**
             * Wall-clock time the timeline started, used only for logging/diagnostics.
             */
            std::chrono::system_clock::time_point start_date_timeline;

            /**
             * Data for the sequence currently being played; unset briefly while transitioning
             * between sequences.
             */
            std::optional<SequenceData> active_sequence_data;

            /**
             * Wall-clock time the active sequence started, used only for logging/diagnostics.
             */
            std::optional<std::chrono::system_clock::time_point> active_sequence_start_time;

            /**
             * Full parsed timeline being played, including all sequences and metadata.
             */
            TimelineData timeline_data;
        };

        /**
         * Test step currently executing, whether from the active timeline or the priority queue.
         */
        std::shared_ptr<TestStep> active_test_step_;

        /**
         * Unset when no timeline is currently running.
         */
        std::optional<TimelinePlayerData> timeline_player_data_;

        /**
         * Report writers for the active timeline's current sequence and shared performance report.
         */
        TimelineReportData timeline_report_data_;

        /**
         * Separate report data for priority steps when no timeline is active.
         */
        std::optional<TimelineReportData> priority_steps_report_data_;

        /**
         * Output path for priority steps reports.
         */
        std::string priority_steps_output_path_;

        /**
         * Output path for timeline reports.
         */
        std::string timeline_output_path_;

        /**
         * Whether the timeline execution is currently paused.
         */
        bool paused_ = false;

        /**
         * Number of test steps completed since the timeline started.
         */
        int completed_steps_ = 0;

        /**
         * Elapsed execution time in seconds since the timeline started.
         * @note Accumulated in Update() and frozen while paused.
         */
        float running_time_seconds_ = 0.f;

        /**
         * Worst-case estimated total execution time in seconds, copied from TimelineData at start.
         */
        float estimated_time_worst_case_seconds_ = 0.f;

        /**
         * Best-case estimated total execution time in seconds, copied from TimelineData at start.
         */
        float estimated_time_best_case_seconds_ = 0.f;

        /**
         * Queue of priority steps that will run immediately after the current step ends.
         */
        std::queue<std::shared_ptr<TestStep>> priority_steps_;

        /**
         * Advances the active timeline's sequence/step bookkeeping for the current frame.
         * @return True if the timeline was updated successfully, false otherwise.
         */
        bool UpdateTimeline();

        /**
         * Advances to the next sequence in the active timeline.
         * @return True if a next sequence existed and was advanced to, false otherwise.
         */
        bool NextSequence();

        /**
         * Advances to the next test step within the active sequence (or priority queue).
         * @return True if a next test step existed and was advanced to, false otherwise.
         */
        bool NextTestStep();

        /**
         * Opens the automation/test report writers for the given sequence name.
         * @param sequence_name    Name of the sequence to create reports for.
         */
        void CreateReportsForSequence(const std::string& sequence_name);

        /**
         * Opens the automation/test report writers used for priority steps when no timeline is
         * active.
         */
        void CreateReportsForPrioritySteps();

        /**
         * Opens the shared performance report writer for the active timeline.
         */
        void CreatePerformanceReport();

        /**
         * Notifies the registered TestStepFinishedDelegate with data describing the given finished step.
         * @param step    Test step that has just finished execution.
         */
        void NotifyTestStepFinished(const std::shared_ptr<TestStep>& step);
    };
}