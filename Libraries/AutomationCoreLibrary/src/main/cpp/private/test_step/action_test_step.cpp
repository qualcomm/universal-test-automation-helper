/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "test_step/action_test_step.h"
#include "manager.h"
#include "report_writer/automation_report.h"
#include "report_writer/report_writer_structs.h"
#include "utils/log.h"
#include "utils/string_conversion.h"

using namespace qualcomm::automation_core_library;

ActionTestStep::ActionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail)
    : TestStep(id, alias, description, label, StepType::kAction)
    , hook_(std::move(hook))
    , delay_seconds_(delay_seconds)
    , timeout_seconds_(timeout_seconds)
    , force_timeout_(force_timeout)
    , abort_on_fail_(abort_on_fail)
    , delay_seconds_remaining_(delay_seconds)
    , timeout_seconds_remaining_(timeout_seconds)
    , wait_for_success_(timeout_seconds > 0.f)
    , action_result_data_({ ACL_EXEC_PENDING, "" })
{
    status_ = StepStatus::kWaiting;
    previous_status_ = status_;
}

Hook ActionTestStep::GetHook() const
{
    return hook_;
}

void ActionTestStep::PlayImplementation(float elapsed_seconds)
{
    Elapse(elapsed_seconds);

    ACL_ExecutionResult prev_execution_result = action_result_data_.execution_result;
    static Manager& manager = Manager::GetInstance();

    if (IsFinished())
    {
        if (abort_on_fail_ && !HasSuccess())
        {
            Abort();
        }
        return;
    }

    /* Only invoke the delegate once, on the first frame the step is WAITING;
     * subsequent frames just wait out the delay/timeout via Elapse(). */
    if (status_ == StepStatus::kWaiting)
    {
        auto& play_action_delegate_map = manager.GetTimelinesDelegatesData().play_action_delegate_map;
        auto hook_it = play_action_delegate_map.find(HookKey{ hook_.controller, hook_.type });
        if (hook_it == play_action_delegate_map.end())
        {
            hook_it = play_action_delegate_map.find(HookKey{ "", "" });
            if (hook_it == play_action_delegate_map.end())
            {
                return;
            }
        }

        ACL_HookData hook_data = {};
        ACL_STRING_TO_CHAR_ARRAY(hook_.controller, hook_data.hook_key.controller);
        ACL_STRING_TO_CHAR_ARRAY(hook_.type, hook_data.hook_key.type);
        MapToACLArguments(hook_.arguments, hook_data.hook_arguments);
        ACL_STRING_TO_CHAR_ARRAY(label_, hook_data.label);

        ACL_PlayActionDelegate play_action_delegate = hook_it->second;
        if (play_action_delegate == nullptr)
        {
            LOGW("[ActionTestStep::PlayImplementation] Failed to play action %s: No valid ", alias_.c_str());
            return;
        }

        LOGD("[ActionTestStep::PlayImplementation] Playing delegate action %s", alias_.c_str());
        action_result_data_ = play_action_delegate(hook_data);

        /* Mark the test step as succeeded if the action executed successfully. */
        if (wait_for_success_ && action_result_data_.execution_result == ACL_EXEC_EXECUTED)
        {
            wait_for_success_ = false;
            UpdateStatus();
        }
    }

    /* Request an automation report entry if the execution result or status has changed. */
    if (action_result_data_.execution_result != prev_execution_result || status_ != previous_status_)
    {
        request_automation_report_entry_ = true;
    }
}

bool ActionTestStep::HasSuccess() const
{
    return action_result_data_.execution_result == ACL_EXEC_EXECUTED;
}

std::string ActionTestStep::GetComment() const
{
    return action_result_data_.comment;
}

void ActionTestStep::Abort()
{
    static Manager& manager = Manager::GetInstance();
    manager.WriteAutomationReportLine(GetSequenceAutomationReportArgs());
    LOGW("[ActionTestStep::Abort] Aborting because test step %s failed on play ", alias_.c_str());
    RequestAbort(action_result_data_.comment);
}

void ActionTestStep::StopImplementation()
{
    /* Intentionally Left Blank -> actions are fire-and-forget; there is no in-progress
     * execution state to interrupt when a stop is requested. */
}

void ActionTestStep::UpdateStatus()
{
    /* With forceTimeout set, the step must occupy the full _TimeoutSeconds slot even after
     * succeeding early, so the delaying phase is stretched to whichever of timeout/delay
     * remaining is longer instead of just the configured delay. */
    const float delay_time = force_timeout_ ? std::max(timeout_seconds_remaining_, delay_seconds_remaining_) : delay_seconds_remaining_;

    switch (status_)
    {
        case StepStatus::kWaiting:
            if (timeout_seconds_ > 0.0f && timeout_seconds_remaining_ <= 0.0f)
            {
                status_ = StepStatus::kTimeout;
                break;
            }
            if (!wait_for_success_)
            {
                status_ = delay_time > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
            }
            break;
        case StepStatus::kDelaying:
            status_ = delay_time > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
            break;
        case StepStatus::kTimeout:
        default:
            /* No further state transition once timed out (or for any unhandled status). */
            break;
    }
}

AutomationReportArgs ActionTestStep::GetSequenceAutomationReportArgs()
{
    return {
        elapsed_seconds_,
        id_,
        SourceToString(source_),
        alias_,
        hook_,
        StatusToString(status_),
        ExecutionResultToString(action_result_data_.execution_result),
        action_result_data_.comment
    };
}

void ActionTestStep::Elapse(float delta_seconds)
{
    if (delta_seconds == 0.0f)
    {
        return;
    }

    switch (status_)
    {
        case StepStatus::kWaiting:
            timeout_seconds_remaining_ -= delta_seconds;
            break;
        case StepStatus::kDelaying:
            timeout_seconds_remaining_ -= delta_seconds;
            delay_seconds_remaining_ -= delta_seconds;
            break;
        case StepStatus::kTimeout:
            return;
        default:
            break;
    }
    UpdateStatus();
}
