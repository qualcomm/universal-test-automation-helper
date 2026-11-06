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
    /**
     * Class representing an action test step in the Automation Core framework.
     * This class handles the execution and management of a specific action within a test sequence.
     */
    class ActionTestStep : public TestStep
    {
    private:
        /**
         * Constructor for ActionTestStep.
         * @param id                 Unique identifier for the test step.
         * @param alias              Alias for the test step, as defined in the dictionary.
         * @param description        Human-readable description from the dictionary.
         * @param label              Optional user-defined label from the timeline JSON sequence item.
         * @param hook               Native controller/type and arguments to invoke.
         * @param delay_seconds      Delay, in seconds, applied after the action is executed.
         * @param timeout_seconds    Maximum time, in seconds, to wait for the action delegate to execute before treating the step as timed out.
         * @param force_timeout      Whether the step is held open for the full timeoutSeconds even if it finishes earlier.
         * @param abort_on_fail      Whether the active timeline should be aborted if this action does not execute successfully.
         */
        ActionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail);

        friend class TestStep;

    public:
        /**
         * Retrieves the hook function associated with this test step.
         * @return Native controller/type and arguments for this action.
         */
        Hook GetHook() const override;

        /**
         * Checks whether the action completed successfully.
         * @return True if the action executed successfully, false otherwise.
         */
        bool HasSuccess() const override;

        /**
         * Retrieves the comment/result text of the action.
         * @return Free-text explanation of the action's outcome.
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
         * @return Column values for the automation report row describing this action.
         */
        AutomationReportArgs GetSequenceAutomationReportArgs() override;

    private:
        /**
         * Marks the step as timed out/failed and, if _AbortOnFail is set, requests the timeline
         * be cancelled once this Play() call returns.
         */
        void Abort();

        /**
         * Advances the delay/timeout countdowns by deltaSeconds, transitioning the step towards
         * COMPLETED, TIMEOUT, or DELAYING as the remaining time reaches zero.
         * @param delta_seconds    Time elapsed since the last call, in seconds.
         */
        void Elapse(float delta_seconds);

        /**
         * Native controller/type and arguments this step invokes.
         */
        Hook hook_;

        /**
         * Delay, in seconds, applied after the action executes, before the step is COMPLETED.
         */
        float delay_seconds_;

        /**
         * Maximum time, in seconds, to wait for the action delegate to execute.
         */
        float timeout_seconds_;

        /**
         * When true, the step waits out the full _TimeoutSeconds even if the action already
         * succeeded, instead of completing immediately on success.
         */
        bool force_timeout_;

        /**
         * Whether the active timeline is aborted if this action does not execute successfully.
         */
        bool abort_on_fail_;

        /**
         * Countdown of remaining delay time in seconds; reaches zero when the post-execution
         * delay elapses.
         */
        float delay_seconds_remaining_;

        /**
         * Countdown of remaining timeout time in seconds; reaches zero when the step times out.
         */
        float timeout_seconds_remaining_;

        /**
         * True while the handler has returned EXEC_PENDING and the step is still polling for a
         * final result each frame.
         */
        bool wait_for_success_;

        /**
         * Latest execution result and comment returned by the action delegate.
         */
        ACL_ActionResult action_result_data_; /* execution_result + comment */
    };
}
