/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "test_step/test_step.h"
#include "manager.h"
#include "parse_structs.h"
#include "report_writer/report_writer_structs.h"
#include "test_step/action_test_step.h"
#include "test_step/assertion_test_step.h"
#include "test_step/delay_test_step.h"
#include "utils/log.h"

using namespace qualcomm::automation_core_library;

std::shared_ptr<TestStep> TestStep::CreateAssertionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float duration_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail)
{
    return std::shared_ptr<TestStep>(new AssertionTestStep(id, alias, description, label, std::move(hook), delay_seconds, duration_seconds, timeout_seconds, force_timeout, abort_on_fail));
}

std::shared_ptr<TestStep> TestStep::CreateActionTestStep(int id, const std::string& alias, const std::string& description, const std::string& label, Hook hook, float delay_seconds, float timeout_seconds, bool force_timeout, bool abort_on_fail)
{
    return std::shared_ptr<TestStep>(new ActionTestStep(id, alias, description, label, std::move(hook), delay_seconds, timeout_seconds, force_timeout, abort_on_fail));
}

std::shared_ptr<TestStep> TestStep::CreateDelayTestStep(int id, const std::string& label, float delay_seconds)
{
    return std::shared_ptr<TestStep>(new DelayTestStep(id, label, delay_seconds));
}

TestStep::TestStep(int id, const std::string& alias, const std::string& description, const std::string& label, StepType step_type)
    : id_(id)
    , alias_(alias)
    , description_(description)
    , label_(label)
    , status_(StepStatus::kWaiting)
    , previous_status_(StepStatus::kWaiting)
    , elapsed_seconds_(0.0f)
    , first_play_done_(false)
    , request_automation_report_entry_(false)
    , source_(StepSource::kTimeline)
    , step_type_(step_type)
    , abort_requested_(false)
{
}

bool TestStep::IsFinished() const
{
    return status_ == StepStatus::kCompleted || status_ == StepStatus::kTimeout;
}

bool TestStep::IsFirstPlayDone() const
{
    return first_play_done_;
}

bool TestStep::IsFinishedExecuting() const
{
    return status_ == StepStatus::kDelaying || IsFinished();
}

TestStep::StepStatus TestStep::GetStatus() const
{
    return status_;
}

float TestStep::GetElapsedSeconds() const
{
    return elapsed_seconds_;
}

void TestStep::Play(float elapsed_seconds)
{
    /* A negative delta can arrive from an engine's very first frame; ignoring it avoids
     * corrupting _ElapsedSeconds before any real time has passed. */
    if (elapsed_seconds < 0.0f)
    {
        return;
    }
    if (IsFinished())
    {
        return;
    }
    static Manager& manager = Manager::GetInstance();
    previous_status_ = status_;

    /* Log the initial state on the very first play. */
    if (!first_play_done_)
    {
        LOGI("[TestStep::Play] Playing step %d: %s", id_, alias_.c_str());
        manager.WriteAutomationReportLine(GetSequenceAutomationReportArgs());
    }

    elapsed_seconds_ += elapsed_seconds;
    request_automation_report_entry_ = false;

    PlayImplementation(elapsed_seconds);

    UpdateStatus();

    /* Log state transitions: either explicitly requested by the derived step, or
     * detected here from a status change. */
    if (request_automation_report_entry_ || status_ != previous_status_)
    {
        manager.WriteAutomationReportLine(GetSequenceAutomationReportArgs());
    }
    first_play_done_ = true;
}

void TestStep::Stop()
{
    if (IsFinished())
    {
        return;
    }
    StopImplementation();
    UpdateStatus();
}

int TestStep::GetId() const
{
    return id_;
}

std::string TestStep::GetAlias() const
{
    return alias_;
}

std::string TestStep::GetDescription() const
{
    return description_;
}

std::string TestStep::GetLabel() const
{
    return label_;
}

TestStep::StepStatus TestStep::GetStepStatus() const
{
    return status_;
}

Hook TestStep::GetHook() const
{
    return {};
}

void TestStep::UpdateStatus()
{
    status_ = first_play_done_ ? StepStatus::kCompleted : StepStatus::kWaiting;
}

void TestStep::SetSource(StepSource source)
{
    source_ = source;
}

TestStep::StepSource TestStep::GetSource() const
{
    return source_;
}

TestStep::StepType TestStep::GetStepType() const
{
    return step_type_;
}

bool TestStep::HasSuccess() const
{
    return true;
}

std::string TestStep::GetComment() const
{
    return std::string();
}

bool TestStep::IsAbortRequested() const
{
    return abort_requested_;
}

std::string TestStep::GetAbortComment() const
{
    return abort_comment_;
}

void TestStep::RequestAbort(const std::string& comment)
{
    abort_requested_ = true;
    abort_comment_ = comment;
}

std::string TestStep::SourceToString(const StepSource& source)
{
    switch (source)
    {
        case StepSource::kTimeline:
            return "TIMELINE";
        case StepSource::kCommandLine:
            return "COMMAND-LINE";
        default:
            return "UNKNOWN";
    }
}

std::string TestStep::StatusToString(const StepStatus& status)
{
    switch (status)
    {
        case StepStatus::kWaiting:
            return "WAITING";
        case StepStatus::kExecuting:
            return "EXECUTING";
        case StepStatus::kDelaying:
            return "DELAYING";
        case StepStatus::kCompleted:
            return "COMPLETED";
        case StepStatus::kTimeout:
            return "TIMEOUT";
        default:
            return "UNKNOWN";
    }
}

std::string TestStep::ExecutionResultToString(const ACL_ExecutionResult& execution_result)
{
    switch (execution_result)
    {
        case ACL_EXEC_PENDING:
            return "PENDING";
        case ACL_EXEC_EXECUTED:
            return "EXECUTED";
        case ACL_EXEC_FAILURE_GENERIC:
            return "FAILURE GENERIC";
        case ACL_EXEC_FAILURE_PARSE_ARGUMENTS:
            return "FAILURE PARSE ARGUMENTS";
        case ACL_EXEC_FAILURE_INVALID_ARGUMENTS:
            return "FAILURE INVALID ARGUMENTS";
        case ACL_EXEC_FAILURE_CONDITIONS_NOT_MET:
            return "FAILURE CONDITIONS NOT MET";
        case ACL_EXEC_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

std::string TestStep::AssertionResultToString(const ACL_AssertionCheckResult& assertion_result)
{
    switch (assertion_result)
    {
        case ACL_ASSERTION_PASSED:
            return "PASSED";
        case ACL_ASSERTION_FAILED:
            return "FAILED";
        case ACL_ASSERTION_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}
