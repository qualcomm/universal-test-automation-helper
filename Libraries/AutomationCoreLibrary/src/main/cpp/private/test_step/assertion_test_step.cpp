/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "test_step/assertion_test_step.h"
#include "manager.h"
#include "report_writer/automation_report.h"
#include "report_writer/report_writer_structs.h"
#include "utils/log.h"
#include "utils/string_conversion.h"

using namespace qualcomm::automation_core_library;

AssertionTestStep::AssertionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float duration_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail)
    : TestStep(id, alias, description, label, StepType::kAssertion)
    , hook_(std::move(hook))
    , delay_seconds_(delay_seconds)
    , duration_seconds_(duration_seconds)
    , timeout_seconds_(timeout_seconds)
    , force_timeout_(force_timeout)
    , abort_on_fail_(abort_on_fail)
    , elapsed_seconds_execution_(0.0f)
    , delay_seconds_remaining_(delay_seconds)
    , duration_seconds_remaining_(duration_seconds)
    , timeout_seconds_remaining_(timeout_seconds)
    , wait_for_success_(timeout_seconds > 0.0f)
    , assertion_result_data_({ ACL_EXEC_EXECUTED, ACL_ASSERTION_FAILED, "" })
{
}

Hook AssertionTestStep::GetHook() const
{
    return hook_;
}

void AssertionTestStep::PlayImplementation(float elapsed_seconds)
{
    Elapse(elapsed_seconds);

    ACL_ExecutionResult prev_execution_result = assertion_result_data_.execution_result;
    static Manager& manager = Manager::GetInstance();

    if (IsFinished())
    {
        if (abort_on_fail_ && !HasSuccess())
        {
            Abort();
        }
        /* Avoid a duplicate report line: if it was already DELAYING last frame, the
         * report was already written when execution finished; refer to IsFinishedExecuting() below. */
        if (previous_status_ != StepStatus::kDelaying)
        {
            manager.WriteTestReportLine(GetSequenceTestReportArgs());
        }
        return;
    }

    if (status_ == StepStatus::kWaiting || status_ == StepStatus::kExecuting)
    {
        auto& check_assertion_delegate_map = manager.GetTimelinesDelegatesData().check_assertion_delegate_map;
        auto hook_it = check_assertion_delegate_map.find(HookKey{ hook_.controller, hook_.type });
        if (hook_it == check_assertion_delegate_map.end())
        {
            hook_it = check_assertion_delegate_map.find(HookKey{ "", "" });
            if (hook_it == check_assertion_delegate_map.end())
            {
                return;
            }
        }

        ACL_HookData hook_data = {};
        ACL_STRING_TO_CHAR_ARRAY(hook_.controller, hook_data.hook_key.controller);
        ACL_STRING_TO_CHAR_ARRAY(hook_.type, hook_data.hook_key.type);
        MapToACLArguments(hook_.arguments, hook_data.hook_arguments);
        ACL_STRING_TO_CHAR_ARRAY(label_, hook_data.label);

        ACL_CheckAssertionDelegate check_assertion_delegate = hook_it->second;
        if (check_assertion_delegate == nullptr)
        {
            LOGW("[AssertionTestStep::PlayImplementation] Failed to check assertion %s: No valid ", alias_.c_str());
            return;
        }

        LOGD("[AssertionTestStep::PlayImplementation] Checking delegate assertion %s", alias_.c_str());
        assertion_result_data_ = check_assertion_delegate(hook_data);

        /* Mark the test step as succeeded if the assertion passed for the first time. */
        if (wait_for_success_ && assertion_result_data_.assertion_check_result == ACL_ASSERTION_PASSED)
        {
            wait_for_success_ = false;
        }

        /* End the execution early if the assertion did not pass. */
        if (status_ == StepStatus::kExecuting && assertion_result_data_.assertion_check_result != ACL_ASSERTION_PASSED)
        {
            duration_seconds_remaining_ = 0;
        }
        UpdateStatus();

        /* Write the test report if the execution is finished. */
        if (IsFinishedExecuting())
        {
            manager.WriteTestReportLine(GetSequenceTestReportArgs());
        }
    }

    /* Request an automation report entry if the execution result or status has changed. */
    if (assertion_result_data_.execution_result != prev_execution_result || status_ != previous_status_)
    {
        request_automation_report_entry_ = true;
    }
}

bool AssertionTestStep::HasSuccess() const
{
    return assertion_result_data_.execution_result == ACL_EXEC_EXECUTED &&
           assertion_result_data_.assertion_check_result == ACL_ASSERTION_PASSED;
}

std::string AssertionTestStep::GetComment() const
{
    return assertion_result_data_.comment;
}

void AssertionTestStep::Abort()
{
    static Manager& manager = Manager::GetInstance();
    manager.WriteAutomationReportLine(GetSequenceAutomationReportArgs());
    LOGW("[AssertionTestStep::Abort] Aborting because test step %s failed on check ", alias_.c_str());
    RequestAbort(assertion_result_data_.comment);
}

void AssertionTestStep::StopImplementation()
{
    if (status_ == StepStatus::kExecuting)
    {
        LOGW("[AssertionTestStep::StopImplementation] Failed to stop TestStep { %d } ({ %s}) }): status must be EXECUTING", id_, alias_.c_str());
    }
    duration_seconds_remaining_ = 0;
    UpdateStatus();
}

void AssertionTestStep::UpdateStatus()
{
    const float delay_time = force_timeout_ ? std::max(timeout_seconds_remaining_, delay_seconds_remaining_) : delay_seconds_remaining_;
    switch (status_)
    {
        case StepStatus::kWaiting:
            if (timeout_seconds_ > 0.0f && timeout_seconds_remaining_ <= 0.0f)
            {
                status_ = StepStatus::kTimeout;
                break;
            }
            else if (!wait_for_success_)
            {
                if (duration_seconds_remaining_ > 0.0f)
                {
                    status_ = StepStatus::kExecuting;
                    break;
                }
                status_ = delay_time > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
                break;
            }
            break;
        case StepStatus::kExecuting:
            if (duration_seconds_remaining_ <= 0)
            {
                status_ = delay_time > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
            }
            break;
        case StepStatus::kDelaying:
            status_ = delay_time > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
            break;
        default:
            break;
    }
}

AutomationReportArgs AssertionTestStep::GetSequenceAutomationReportArgs()
{
    return {
        elapsed_seconds_,
        id_,
        SourceToString(source_),
        alias_,
        hook_,
        StatusToString(status_),
        ExecutionResultToString(assertion_result_data_.execution_result),
        assertion_result_data_.comment
    };
}

TestReportArgs AssertionTestStep::GetSequenceTestReportArgs()
{
    return {
        elapsed_seconds_,
        id_,
        SourceToString(source_),
        alias_,
        hook_,
        StatusToString(status_),
        AssertionResultToString(assertion_result_data_.assertion_check_result),
        assertion_result_data_.comment
    };
}

void AssertionTestStep::Elapse(float delta_seconds)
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
        case StepStatus::kExecuting:
            timeout_seconds_remaining_ -= delta_seconds;
            duration_seconds_remaining_ -= delta_seconds;
            elapsed_seconds_execution_ -= delta_seconds;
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
