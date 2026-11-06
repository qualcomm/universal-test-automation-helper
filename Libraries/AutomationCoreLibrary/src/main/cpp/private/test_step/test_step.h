/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <memory>
#include <string>

#include "automation_core_library.h"

namespace qualcomm::automation_core_library
{
    struct Hook;
    struct AutomationReportArgs;

    /**
     * Base class representing a test step in the test automation framework.
     * Provides common functionality for different types of test steps.
     */
    class TestStep
    {
    public:
        /**
         * Origin of a test step within the automation core.
         */
        enum class StepSource : uint8_t
        {
            kTimeline = 0,   /**< Test step comes from a timeline. */
            kCommandLine = 1 /**< Test step comes from command-line (priority queue). */
        };

        /**
         * Kind of a test step.
         */
        enum class StepType : uint8_t
        {
            kAction = 0,    /**< Test step is an action. */
            kAssertion = 1, /**< Test step is an assertion. */
            kDelay = 2      /**< Test step is a delay. */
        };

        /**
         * Creates an assertion test step.
         * @param id                  Unique identifier for the test step.
         * @param alias               Alias for the test step, as defined in the dictionary.
         * @param description         Human-readable description from the dictionary.
         * @param label               Optional user-defined label from the timeline JSON sequence item.
         * @param hook                Native controller/type and arguments to invoke.
         * @param delay_seconds       Delay, in seconds, applied after the assertion is executed.
         * @param duration_seconds    Minimum time, in seconds, the assertion must continuously hold true to be considered passed.
         * @param timeout_seconds     Maximum time, in seconds, to wait for the assertion to pass before treating the step as timed out.
         * @param force_timeout       Whether the step is held open for the full timeoutSeconds even if it finishes earlier.
         * @param abort_on_fail       Whether the active timeline should be aborted if this assertion fails.
         * @return Shared pointer to the created assertion test step.
         */
        static std::shared_ptr<TestStep>
        CreateAssertionTestStep(int id, const std::string& alias, const std::string& description,
                                const std::string& label, Hook hook, float delay_seconds, float duration_seconds,
                                float timeout_seconds, bool force_timeout, bool abort_on_fail);

        /**
         * Creates an action test step.
         * @param id                 Unique identifier for the test step.
         * @param alias              Alias for the test step, as defined in the dictionary.
         * @param description        Human-readable description from the dictionary.
         * @param label              Optional user-defined label from the timeline JSON sequence item.
         * @param hook               Native controller/type and arguments to invoke.
         * @param delay_seconds      Delay, in seconds, applied after the action is executed.
         * @param timeout_seconds    Maximum time, in seconds, to wait for the action delegate to execute before treating the step as timed out.
         * @param force_timeout      Whether the step is held open for the full timeoutSeconds even if it finishes earlier.
         * @param abort_on_fail      Whether the active timeline should be aborted if this action does not execute successfully.
         * @return Shared pointer to the created action test step.
         */
        static std::shared_ptr<TestStep> CreateActionTestStep(int id, const std::string& alias,
                                                              const std::string& description, const std::string& label,
                                                              Hook hook, float delay_seconds, float timeout_seconds,
                                                              bool force_timeout, bool abort_on_fail);

        /**
         * Creates a delay test step.
         * @param id               Unique identifier for the test step.
         * @param label            Optional user-defined label from the timeline JSON sequence item.
         * @param delay_seconds    Delay, in seconds, before the step is considered complete.
         * @return Shared pointer to the created delay test step.
         */
        static std::shared_ptr<TestStep> CreateDelayTestStep(int id, const std::string& label, float delay_seconds);

        /**
         * Lifecycle state of a test step.
         */
        enum class StepStatus : uint8_t
        {
            kWaiting = 0,   /**< Test step is waiting to be executed. */
            kExecuting = 1, /**< Test step is currently being executed. */
            kDelaying = 2,  /**< Test step is delaying execution. */
            kCompleted = 3, /**< Test step has completed execution. */
            kTimeout = 4,   /**< Test step has timed out. */
        };

        /**
         * Constructor for TestStep.
         * @param id             Unique identifier for the test step.
         * @param alias          Alias for the test step, as defined in the dictionary.
         * @param description    Human-readable description from the dictionary.
         * @param label          Optional user-defined label from the timeline JSON sequence item.
         * @param step_type      Kind of the test step (action, assertion, or delay).
         */
        TestStep(int id, const std::string& alias, const std::string& description, const std::string& label,
                 StepType step_type);

        /**
         * Virtual destructor for TestStep.
         */
        virtual ~TestStep() = default;

        /**
         * Checks whether the step has completed (COMPLETED or TIMEOUT), including any
         * post-execution delay.
         * @note Used by TimelinePlayer to know when to advance to the next step.
         * @return True if the test step has finished, false otherwise.
         */
        bool IsFinished() const;

        /**
         * Checks whether Play() has been called at least once.
         * @note Distinguishes a fresh step (which is always played once with elapsedSeconds == 0
         * to trigger execution) from a step that is already mid-execution/mid-delay.
         * @return True if the first play call has occurred, false otherwise.
         */
        bool IsFirstPlayDone() const;

        /**
         * Checks whether the core action/assertion/delay logic has completed, but before any
         * post-execution delay has elapsed.
         * @note Distinguishes EXECUTING/TIMEOUT completion from the DELAYING phase that
         * IsFinished() also waits on.
         * @return True if the test step has finished executing, false otherwise.
         */
        bool IsFinishedExecuting() const;

        /**
         * Retrieves the current status of the test step.
         * @return Current lifecycle status (waiting, executing, delaying, completed, or timeout).
         */
        StepStatus GetStatus() const;

        /**
         * Retrieves the elapsed time since the start of the test step.
         * @return Elapsed time in seconds since Play() was first called.
         */
        float GetElapsedSeconds() const;

        /**
         * Advances the step's internal state machine by one frame.
         * @see IsFirstPlayDone()
         * @note On the very first call, derived classes are expected to trigger the actual
         * action/assertion invocation regardless of elapsedSeconds; subsequent calls advance
         * timeout, duration, and post-execution delay counters.
         * @param elapsed_seconds    Elapsed time since the start of the action, in seconds. Must be >= 0.
         */
        void Play(float elapsed_seconds);

        /**
         * Immediately halts execution, bypassing any remaining timeout/duration/delay countdown.
         * @note Used when a timeline is cancelled while this step is active.
         */
        void Stop();

        /**
         * Retrieves the unique identifier of the test step.
         * @return The unique identifier of the test step.
         */
        int GetId() const;

        /**
         * Retrieves the alias of the test step.
         * @return Alias of the test step, as defined in the dictionary.
         */
        std::string GetAlias() const;

        /**
         * Retrieves the description of the test step from the dictionary.
         * @return Human-readable description; empty for delay steps.
         */
        std::string GetDescription() const;

        /**
         * Retrieves the user-defined label set on this sequence item in the timeline JSON.
         * @return Label string; empty if the "label" field was absent in the JSON.
         */
        std::string GetLabel() const;

        /**
         * Retrieves the current status of the test step.
         * @return Current lifecycle status (waiting, executing, delaying, completed, or timeout).
         */
        StepStatus GetStepStatus() const;

        /**
         * Retrieves the native controller/type and arguments associated with this test step.
         * @return Hook data for this step; default-constructed for delay steps.
         */
        virtual Hook GetHook() const;

        /**
         * Sets the source of the test step.
         * @param source    Origin to record (timeline or command-line priority queue).
         */
        void SetSource(StepSource source);

        /**
         * Gets the source of the test step.
         * @return Origin the step was created from (timeline or command-line priority queue).
         */
        StepSource GetSource() const;

        /**
         * Gets the type of the test step.
         * @return Kind of the step (action, assertion, or delay).
         */
        StepType GetStepType() const;

        /**
         * Checks whether the test step completed successfully.
         * @note Default implementation returns true; derived classes override to reflect actual
         * results.
         * @return True if the test step succeeded, false otherwise.
         */
        virtual bool HasSuccess() const;

        /**
         * Retrieves the comment/result text associated with the test step's completion.
         * @note Default implementation returns an empty string; derived classes override to
         * provide details.
         * @return Free-text explanation of the step's outcome.
         */
        virtual std::string GetComment() const;

        /**
         * Checks whether this test step has requested the timeline to be aborted.
         * @return True if an abort has been requested, false otherwise.
         */
        bool IsAbortRequested() const;

        /**
         * Retrieves the comment associated with the requested abort.
         * @return Abort comment string; empty if no abort was requested.
         */
        std::string GetAbortComment() const;

    protected:
        /**
         * Unique identifier for this test step.
         */
        int id_;

        /**
         * Alias of the step, as defined in the dictionary.
         */
        std::string alias_;

        /**
         * Human-readable description from the dictionary; empty for delay steps.
         */
        std::string description_;

        /**
         * User-defined label from the timeline JSON; empty if the "label" field was absent.
         */
        std::string label_;

        /**
         * Current lifecycle status of the step.
         */
        StepStatus status_;

        /**
         * Status from the previous Play() call, used to detect status transitions.
         */
        StepStatus previous_status_;

        /**
         * Cumulative elapsed time in seconds since Play() was first called.
         */
        float elapsed_seconds_;

        /**
         * Whether Play() has been called at least once.
         */
        bool first_play_done_;

        /**
         * Whether the current or next Play() call should request an automation report entry to be written upon completion.
         */
        bool request_automation_report_entry_;

        /**
         * Origin this step was created from (timeline or command-line priority queue).
         */
        StepSource source_;

        /**
         * Kind of this step (action, assertion, or delay).
         */
        StepType step_type_;

        /**
         * Whether this step has requested the active timeline be aborted.
         */
        bool abort_requested_;

        /**
         * Reason comment recorded alongside a requested abort; empty if none was requested.
         */
        std::string abort_comment_;

        /**
         * Requests that the timeline be aborted due to this test step's failure.
         * @note The actual cancellation is performed later by TimelinePlayer, after this step's
         * Play() call has fully returned, to avoid reentrancy issues.
         * @param comment    Reason comment for the abort.
         */
        void RequestAbort(const std::string& comment);

        /**
         * Converts the source to a string representation.
         * @param source    Source value to convert.
         * @return String representation of source, used as a report column value.
         */
        static std::string SourceToString(const StepSource& source);

        /**
         * Converts the status to a string representation.
         * @param status    Status value to convert.
         * @return String representation of status, used as a report column value.
         */
        static std::string StatusToString(const StepStatus& status);

        /**
         * Converts the execution result to a string representation.
         * @param execution_result    Execution result value to convert.
         * @return String representation of executionResult, used as a report column value.
         */
        static std::string ExecutionResultToString(const ACL_ExecutionResult& execution_result);

        /**
         * Converts the assertion result to a string representation.
         * @param assertion_result    Assertion result value to convert.
         * @return String representation of assertionResult, used as a report column value.
         */
        static std::string AssertionResultToString(const ACL_AssertionCheckResult& assertion_result);

        /**
         * Implementation of the play behavior for derived classes.
         * @param elapsed_seconds    Elapsed time since the start of the action, in seconds.
         */
        virtual void PlayImplementation(float elapsed_seconds) = 0;

        /**
         * Implementation of the stop behavior for derived classes.
         */
        virtual void StopImplementation() = 0;

        /**
         * Updates the status of the test step based on its current countdown timers.
         */
        virtual void UpdateStatus();

        /**
         * Retrieves the automation report arguments for the sequence.
         * @note Must be implemented in derived classes.
         * @return Column values for the automation report row describing this step.
         */
        virtual AutomationReportArgs GetSequenceAutomationReportArgs() = 0;
    };
}
