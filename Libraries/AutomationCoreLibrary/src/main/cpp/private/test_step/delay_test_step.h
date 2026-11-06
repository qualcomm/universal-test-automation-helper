/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <string>

#include "test_step/test_step.h"

namespace qualcomm::automation_core_library
{
    /**
     * Class representing a delay test step in the Automation Core framework.
     * This class handles the execution and management of a delay within a test sequence.
     */
    class DelayTestStep : public TestStep
    {
    private:
        /**
         * Constructor for DelayTestStep.
         * @param id               Unique identifier for the test step.
         * @param label            Optional user-defined label from the timeline JSON sequence item.
         * @param delay_seconds    Delay, in seconds, before the step is considered complete.
         */
        DelayTestStep(int id, const std::string& label, float delay_seconds);

        friend class TestStep;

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
         * Updates the status of the test step based on its current countdown timer.
         */
        void UpdateStatus() override;

        /**
         * Retrieves the automation report arguments for the sequence.
         * @return Column values for the automation report row describing this delay.
         */
        AutomationReportArgs GetSequenceAutomationReportArgs() override;

    private:
        /**
         * Total delay, in seconds, this step waits before completing.
         */
        float delay_seconds_;

        /**
         * Countdown of remaining delay time in seconds; reaches zero when the step completes.
         */
        float delay_seconds_remaining_;
    };
}