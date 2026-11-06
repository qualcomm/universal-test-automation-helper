/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <map>
#include <string>

#include "automation_core_library.h"

namespace qualcomm::automation_core_library
{
    /**
     * Key for hook lookup maps, uniquely identifying a delegate by controller and type.
     */
    struct HookKey
    {
        /**
         * Controller identifier grouping related actions/assertions.
         */
        std::string controller;

        /**
         * Type identifier naming the specific action or assertion within controller.
         */
        std::string type;

        /**
         * Orders by controller then type, so HookKey can be used as a std::map key.
         * @param other    Key to compare against.
         * @return True if this key sorts before other, false otherwise.
         */
        bool operator<(const HookKey& other) const
        {
            if (controller < other.controller)
            {
                return true;
            }
            if (controller > other.controller)
            {
                return false;
            }
            return type < other.type;
        }
    };

    /**
     * Delegate registrations for timeline/sequence lifecycle events and per-hook
     * action/assertion callbacks.
     */
    struct TimelinesDelegatesData
    {
        /**
         * Callback invoked right before a timeline begins playing.
         */
        ACL_StartedTimelineDelegate started_timeline_delegate;

        /**
         * Callback invoked once a timeline has fully finished (success, abort, or cancel).
         */
        ACL_FinishedTimelineDelegate finished_timeline_delegate;

        /**
         * Callback invoked when a sequence within the active timeline begins playing.
         */
        ACL_StartedSequenceDelegate started_sequence_delegate;

        /**
         * Callback invoked when a sequence within the active timeline has finished playing.
         */
        ACL_FinishedSequenceDelegate finished_sequence_delegate;

        /**
         * Callback invoked after each individual test step completes.
         */
        ACL_TestStepFinishedDelegate test_step_finished_delegate;

        /**
         * Action delegates keyed by controller/type, consulted by the timeline player when an
         * action step is executed.
         */
        std::map<HookKey, ACL_PlayActionDelegate> play_action_delegate_map;

        /**
         * Assertion delegates keyed by controller/type, consulted by the timeline player when an
         * assertion step is executed.
         */
        std::map<HookKey, ACL_CheckAssertionDelegate> check_assertion_delegate_map;
    };

    /**
     * Destination for reports written for the currently active timeline or for
     * manually enqueued priority steps.
     */
    struct ReportOutputPath
    {
        /**
         * False when no timeline/priority step is active and output_path should be ignored.
         */
        bool valid_output_path = false;

        /**
         * Absolute filesystem path where reports are being written.
         */
        std::string output_path;
    };
}
