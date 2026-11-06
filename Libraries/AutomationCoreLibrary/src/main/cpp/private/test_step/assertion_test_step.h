/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <string>

#include "automation_core_library.h"
#include "parse_structs.h"
#include "test_step/test_step.h"

namespace qualcomm::automation_core_library
{
    struct TestReportArgs;

    /**
     * Class representing an assertion test step in the Automation Core framework.
     * This class handles the execution and management of a specific assertion within a test sequence.
     */
    class AssertionTestStep : public TestStep
    {
    private:
        /**
         * Constructor for AssertionTestStep.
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
         */
        AssertionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float duration_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail);

        friend class TestStep;

    public:
        /**
         * Retrieves the hook function associated with this test step.
         * @return Native controller/type and arguments for this assertion.
         */
        Hook GetHook() const override;

        /**
         * Checks whether the assertion completed successfully.
         * @return True if the assertion executed and passed, false otherwise.
         */
        bool HasSuccess() const override;

        /**
         * Retrieves the comment/result text of the assertion.
         * @return Free-text explanation of the assertion's outcome.
         */
        std::string GetComment() const override;

    protected:
        /**
         * Implementation of the play action.
         * @param elapsed_seconds    Elapsed time since the start of the action, in seconds.
         */
        void PlayImplementation(float elapsed_seconds) override;

        /**
         * Implementation of the stop action.
         */
        void StopImplementation() override;

        /**
         * Updates the status of the test step based on its current countdown timers.
         */
        void UpdateStatus() override;

        /**
         * Retrieves the automation report arguments for the sequence.
         * @return Column values for the automation report row describing this assertion.
         */
        AutomationReportArgs GetSequenceAutomationReportArgs() override;

    private:
        /**
         * Marks the step as timed out/failed and, if _AbortOnFail is set, requests the timeline
         * be cancelled once this Play() call returns.
         */
        void Abort();

        /**
         * Advances the delay/duration/timeout countdowns by deltaSeconds, transitioning the step
         * towards COMPLETED, TIMEOUT, or DELAYING as the remaining time reaches zero.
         * @param delta_seconds    Time elapsed since the last call, in seconds.
         */
        void Elapse(float delta_seconds);

        /**
         * Builds the row written to the per-sequence test report (separate from the automation
         * report), recording the final pass/fail outcome once the assertion finishes checking.
         * @return Column values for the test report row describing this assertion.
         */
        TestReportArgs GetSequenceTestReportArgs();

        /**
         * Native controller/type and arguments this step invokes.
         */
        Hook hook_;

        /**
         * Delay, in seconds, applied after the assertion executes, before the step is COMPLETED.
         */
        float delay_seconds_;

        /**
         * How long, in seconds, the assertion must continuously hold true before being
         * considered passed (0 means checked only once).
         */
        float duration_seconds_;

        /**
         * Maximum time, in seconds, to wait for the assertion to pass.
         */
        float timeout_seconds_;

        /**
         * When true, the step waits out the full _TimeoutSeconds even if the assertion already
         * passed, instead of completing immediately on success.
         */
        bool force_timeout_;

        /**
         * Whether the active timeline is aborted if this assertion fails.
         */
        bool abort_on_fail_;

        /**
         * Time elapsed since the assertion delegate started being polled, tracked separately
         * from _ElapsedSeconds (which also includes any post-execution delay).
         */
        float elapsed_seconds_execution_;

        /**
         * Countdown of remaining delay time in seconds; reaches zero when the post-execution
         * delay elapses.
         */
        float delay_seconds_remaining_;

        /**
         * Countdown of remaining duration time in seconds; reaches zero once the assertion has
         * continuously held true for _DurationSeconds.
         */
        float duration_seconds_remaining_;

        /**
         * Countdown of remaining timeout time in seconds; reaches zero when the step times out.
         */
        float timeout_seconds_remaining_;

        /**
         * True while the assertion has not yet held true for the full _DurationSeconds and the
         * step is still polling the delegate each frame.
         */
        bool wait_for_success_;

        /**
         * Latest execution result, assertion result, and comment returned by the assertion delegate.
         */
        ACL_AssertionResult assertion_result_data_;
    };
}
