/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#pragma once

#include <string>

#include "parse_structs.h"

namespace qualcomm::automation_core_library
{
    /**
     * One row of data written to the automation report.
     */
    struct AutomationReportArgs
    {
        /**
         * Elapsed time of the sequence automation, in seconds.
         */
        float elapsed_time;

        /**
         * Unique identifier of the test step this row describes.
         */
        int id;

        /**
         * Origin of the test step: "timeline" or "command-line".
         */
        std::string source;

        /**
         * Alias of the test step, as defined in the dictionary.
         */
        std::string alias;

        /**
         * Native controller/type and arguments invoked for this step.
         */
        Hook hook;

        /**
         * String representation of the step's lifecycle status at the time this row was written.
         */
        std::string status;

        /**
         * String representation of the step's execution result.
         */
        std::string result;

        /**
         * Free-text explanation of the step's outcome.
         */
        std::string comments;
    };

    /**
     * One row of data written to the test report.
     */
    struct TestReportArgs
    {
        /**
         * Execution time of the sequence test, in seconds.
         */
        float execution_time;

        /**
         * Unique identifier of the test step this row describes.
         */
        int id;

        /**
         * Origin of the test step: "timeline" or "command-line".
         */
        std::string source;

        /**
         * Alias of the test step, as defined in the dictionary.
         */
        std::string alias;

        /**
         * Native controller/type and arguments invoked for this step.
         */
        Hook hook;

        /**
         * String representation of the step's lifecycle status at the time this row was written.
         */
        std::string status;

        /**
         * String representation of the assertion's final pass/fail/error result.
         */
        std::string result;

        /**
         * Free-text explanation of the step's outcome.
         */
        std::string comments;
    };

    /**
     * One row of data written to the performance report.
     */
    struct PerformanceReportArgs
    {
        /**
         * Instantaneous frames-per-second reading for the current frame.
         */
        float frames_per_second;

        /**
         * Frames per second averaged over a fixed timestamp window (default 1 second).
         */
        float frames_per_second_average;

        /**
         * Engine-specific performance metrics as (header, value) pairs.
         */
        std::vector<std::pair<std::string, std::string>> additional_performance_args;
    };
}