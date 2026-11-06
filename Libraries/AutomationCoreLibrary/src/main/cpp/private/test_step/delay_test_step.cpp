/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "test_step/delay_test_step.h"
#include "report_writer/automation_report.h"
#include "report_writer/report_writer_structs.h"

using namespace qualcomm::automation_core_library;

DelayTestStep::DelayTestStep(int id, const std::string& label, float delay_seconds)
    : TestStep(id, std::string("DELAY"), std::string(""), label, StepType::kDelay)
    , delay_seconds_(delay_seconds)
    , delay_seconds_remaining_(delay_seconds)
{
    status_ = StepStatus::kDelaying;
}

void DelayTestStep::PlayImplementation(float elapsed_seconds)
{
    delay_seconds_remaining_ -= elapsed_seconds;
}

void DelayTestStep::StopImplementation()
{
    /* Intentionally Left Blank -> delay steps have no external execution to cancel;
     * the remaining delay time is cleared by UpdateStatus() after Stop() returns. */
}

void DelayTestStep::UpdateStatus()
{
    status_ = delay_seconds_remaining_ > 0.0f ? StepStatus::kDelaying : StepStatus::kCompleted;
}

AutomationReportArgs DelayTestStep::GetSequenceAutomationReportArgs()
{
    return {
        elapsed_seconds_,
        id_,
        SourceToString(source_),
        alias_,
        { "", "", {} },
        StatusToString(status_),
        "EXECUTED",
        ""
    };
}