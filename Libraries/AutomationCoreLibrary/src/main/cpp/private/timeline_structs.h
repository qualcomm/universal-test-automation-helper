/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <filesystem>
#include <memory>
#include <queue>
#include <string>

#include "parse_structs.h"
#include "test_step/test_step.h"

namespace qualcomm::automation_core_library
{
    /**
     * Runtime data for a single sequence within a playing timeline.
     */
    struct SequenceData
    {
        /**
         * Name of the sequence.
         */
        std::string sequence_name;

        /**
         * ID of the sequence.
         */
        int sequence_id;

        /**
         * Ordered test steps for the sequence, consumed one at a time as the sequence plays.
         */
        std::queue<std::shared_ptr<TestStep>> test_steps_queue;
    };

    /**
     * Runtime data for a fully parsed timeline, ready to be played by TimelinePlayer.
     */
    struct TimelineData
    {
        /**
         * Filename including extension. Pass this value directly to ACL_StartTimeline.
         */
        std::string file_name;

        /**
         * Human-readable name from the timeline JSON metadata.name field.
         */
        std::string name;

        /**
         * Description from the timeline JSON metadata.description field.
         */
        std::string description;

        /**
         * Estimated duration from the timeline JSON metadata.estimatedTime field.
         */
        std::string estimated_time;

        /**
         * Array of sequences in the timeline.
         */
        std::queue<SequenceData> sequences_queue;

        /**
         * Total number of test steps across all sequences (actions + assertions + delays).
         * Populated by the Parser at parse time.
         */
        int total_steps = 0;

        /**
         * Worst-case estimated execution time in seconds, computed at parse time.
         * Per step: (timeout + duration + delay) / 1000.
         */
        float estimated_time_worst_case_seconds = 0.f;

        /**
         * Best-case estimated execution time in seconds, computed at parse time.
         * Per step: ((force_timeout ? timeout : 0) + duration + delay) / 1000.
         */
        float estimated_time_best_case_seconds = 0.f;

        /**
         * Gets the timeline name without file extension, derived from FileName.
         * @return Filename stem (e.g. "MyTimeline" for "MyTimeline.json").
         */
        std::string GetTimelineName() const
        {
            return std::filesystem::path(file_name).stem().string();
        }
    };
}