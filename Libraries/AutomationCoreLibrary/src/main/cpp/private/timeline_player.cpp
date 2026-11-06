/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "manager.h"
#include "settings/settings.h"
#include "timeline_player.h"
#include "utils/log.h"
#include "utils/string_conversion.h"

using namespace qualcomm::automation_core_library;

TimelinePlayer::TimelinePlayer()
    : timeline_player_data_(std::nullopt)
    , timeline_report_data_({})
    , paused_(false)
{
}

bool TimelinePlayer::StartTimeline(TimelineData timeline_data)
{
    if (IsTimelineInProgress())
    {
        LOGW("[TimelinePlayer::StartTimeline] Already some Automation Test in progress");
        return false;
    }
    completed_steps_ = 0;
    running_time_seconds_ = 0.f;
    estimated_time_worst_case_seconds_ = timeline_data.estimated_time_worst_case_seconds;
    estimated_time_best_case_seconds_ = timeline_data.estimated_time_best_case_seconds;
    timeline_player_data_ = {
        .start_date_timeline = std::chrono::system_clock::now(),
        .active_sequence_data = std::nullopt,
        .active_sequence_start_time = std::nullopt,
        .timeline_data = std::move(timeline_data)
    };

    std::ostringstream string_stream;
    std::time_t time = std::chrono::system_clock::to_time_t(timeline_player_data_->start_date_timeline);
    string_stream << std::put_time(std::localtime(&time), "%Y%m%d-%H%M%S_") << timeline_player_data_->timeline_data.GetTimelineName();
    timeline_output_path_ = (std::filesystem::path(Manager::GetInstance().GetRootPath()) / Settings::GetInstance().settings_paths.output_folder / string_stream.str()).string();

    if (Manager::GetInstance().GetTimelinesDelegatesData().started_timeline_delegate != nullptr)
    {
        LOGD("[TimelinePlayer::StartTimeline] Running StartedTimelineDelegate");
        Manager::GetInstance().GetTimelinesDelegatesData().started_timeline_delegate(timeline_player_data_->timeline_data.GetTimelineName().c_str());
    }

    CreatePerformanceReport();
    return true;
}

void TimelinePlayer::Update(float delta_time)
{
    if (paused_)
    {
        return;
    }

    while (!active_test_step_)
    {
        if (!priority_steps_.empty())
        {
            /* Priority steps get their own reports only when no timeline is running;
             * otherwise they're written to the timeline's existing reports. */
            if (!IsTimelineInProgress())
            {
                if (!priority_steps_report_data_.has_value())
                {
                    CreateReportsForPrioritySteps();
                }
            }
            active_test_step_ = priority_steps_.front();
            priority_steps_.pop();
            continue;
        }

        if (!IsTimelineInProgress())
        {
            return;
        }

        if (!UpdateTimeline())
        {
            return;
        }
    }
    /* Local reference keeps the step alive for the duration of this call. */
    std::shared_ptr<TestStep> active_step_ref = active_test_step_;

    if (!active_step_ref->IsFirstPlayDone())
    {
        active_step_ref->Play(0.f);
    }
    else
    {
        active_step_ref->Play(delta_time);
    }

    if (active_step_ref->IsFinished())
    {
        /* Only count steps that originate from the timeline, not priority-queue steps,
         * so that completed_steps_ never exceeds TotalSteps. */
        if (active_step_ref->GetSource() == TestStep::StepSource::kTimeline)
        {
            completed_steps_++;
        }

        NotifyTestStepFinished(active_step_ref);
        active_test_step_ = nullptr;
    }

    if (IsTimelineInProgress())
    {
        running_time_seconds_ += delta_time;
    }

    /* Cancel the timeline after notifying the step finished, so that TestStepFinishedDelegate
     * always fires before FinishedTimelineDelegate when a step aborts. */
    if (active_step_ref->IsAbortRequested())
    {
        Manager::GetInstance().CancelTimeline(false, active_step_ref->GetAbortComment());
    }
}

const TimelineReportData& TimelinePlayer::GetTimelineReportData()
{
    /* Return priority reports if no timeline is running and priority reports exist. */
    if (!IsTimelineInProgress() && priority_steps_report_data_.has_value())
    {
        return *priority_steps_report_data_;
    }
    return timeline_report_data_;
}

void TimelinePlayer::EnqueuePriorityTestStep(const std::shared_ptr<TestStep>& step)
{
    priority_steps_.push(step);
}

bool TimelinePlayer::IsTimelineInProgress()
{
    return timeline_player_data_.has_value();
}

bool TimelinePlayer::UpdateTimeline()
{
    if (!timeline_player_data_.has_value())
    {
        return false;
    }
    TimelinePlayerData& player_data = *timeline_player_data_;

    while (!NextTestStep())
    {
        player_data.active_sequence_data = std::nullopt;

        if (!NextSequence())
        {
            const TimelinesDelegatesData& timelines_delegates_data = Manager::GetInstance().GetTimelinesDelegatesData();
            if (timelines_delegates_data.finished_timeline_delegate != nullptr)
            {
                LOGD("[TimelinePlayer::UpdateTimeline] Running FinishedTimelineDelegate");
                ACL_TimelineFinishedData finished_data = {};
                finished_data.finished_reason = ACL_TIMELINE_FINISHED_SUCCESS;
                ACL_STRING_TO_CHAR_ARRAY(std::string("Success Exit when finished timeline"), finished_data.comment);
                timelines_delegates_data.finished_timeline_delegate(
                    player_data.timeline_data.GetTimelineName().c_str(), finished_data);
            }
            timeline_player_data_ = std::nullopt;

            return false;
        }

        if (!player_data.active_sequence_data.has_value())
        {
            return false;
        }
        LOGI("[TimelinePlayer::UpdateTimeline] Started Sequence %s", player_data.active_sequence_data->sequence_name.c_str());
    }
    return true;
}

bool TimelinePlayer::NextSequence()
{
    if (!timeline_player_data_.has_value())
    {
        return false;
    }
    TimelinePlayerData& player_data = *timeline_player_data_;

    if (player_data.timeline_data.sequences_queue.empty())
    {
        LOGI("[TimelinePlayer::NextSequence] Finished all sequences in timeline");
        return false;
    }

    player_data.active_sequence_data = player_data.timeline_data.sequences_queue.front();
    player_data.timeline_data.sequences_queue.pop();
    player_data.active_sequence_start_time = std::chrono::system_clock::now();

    if (!player_data.active_sequence_data.has_value())
    {
        return false;
    }
    CreateReportsForSequence(player_data.active_sequence_data->sequence_name);

    if (Manager::GetInstance().GetTimelinesDelegatesData().started_sequence_delegate != nullptr)
    {
        LOGD("[TimelinePlayer::NextSequence] Running StartedSequenceDelegate");
        Manager::GetInstance().GetTimelinesDelegatesData().started_sequence_delegate(
            player_data.active_sequence_data->sequence_name.c_str());
    }

    return true;
}

bool TimelinePlayer::NextTestStep()
{
    if (!timeline_player_data_.has_value())
    {
        return false;
    }
    TimelinePlayerData& player_data = *timeline_player_data_;

    if (!player_data.active_sequence_data.has_value())
    {
        return false;
    }
    SequenceData& active_sequence = *player_data.active_sequence_data;

    if (active_sequence.test_steps_queue.empty())
    {
        LOGI("[TimelinePlayer::NextTestStep] Finished sequence %s", active_sequence.sequence_name.c_str());

        if (Manager::GetInstance().GetTimelinesDelegatesData().finished_sequence_delegate != nullptr)
        {
            LOGD("[TimelinePlayer::NextTestStep] Running FinishedSequenceDelegate");
            Manager::GetInstance().GetTimelinesDelegatesData().finished_sequence_delegate(active_sequence.sequence_name.c_str());
        }
        active_test_step_ = nullptr;
        return false;
    }

    active_test_step_ = active_sequence.test_steps_queue.front();
    active_sequence.test_steps_queue.pop();

    return active_test_step_ != nullptr;
}

std::string TimelinePlayer::GetTimelineOutputPath()
{
    return timeline_output_path_;
}

bool TimelinePlayer::IsPaused() const
{
    return paused_;
}

bool TimelinePlayer::Pause()
{
    if (!timeline_player_data_.has_value())
    {
        LOGW("[TimelinePlayer::Pause] Cannot pause: no timeline is in progress");
        return false;
    }
    if (paused_)
    {
        LOGW("[TimelinePlayer::Pause] Cannot pause: timeline is already paused");
        return false;
    }
    paused_ = true;
    LOGI("[TimelinePlayer::Pause] Timeline paused: %s", timeline_player_data_->timeline_data.GetTimelineName().c_str());
    return true;
}

bool TimelinePlayer::Resume()
{
    if (!timeline_player_data_.has_value())
    {
        LOGW("[TimelinePlayer::Resume] Cannot resume: no timeline is in progress");
        return false;
    }
    if (!paused_)
    {
        LOGW("[TimelinePlayer::Resume] Cannot resume: timeline is not paused");
        return false;
    }
    paused_ = false;
    LOGI("[TimelinePlayer::Resume] Timeline resumed: %s", timeline_player_data_->timeline_data.GetTimelineName().c_str());
    return true;
}

bool TimelinePlayer::Cancel(bool canceledby_user, const std::string& comment)
{
    if (!timeline_player_data_.has_value())
    {
        LOGW("[TimelinePlayer::Cancel] Cannot cancel: no timeline is in progress");
        return false;
    }

    const std::string timeline_name = timeline_player_data_->timeline_data.GetTimelineName();
    LOGI("[TimelinePlayer::Cancel] Cancelling timeline: %s", timeline_name.c_str());

    if (active_test_step_ != nullptr)
    {
        active_test_step_->Stop();
        active_test_step_ = nullptr;
    }

    while (!priority_steps_.empty())
    {
        priority_steps_.pop();
    }

    timeline_player_data_ = std::nullopt;
    paused_ = false;
    completed_steps_ = 0;
    running_time_seconds_ = 0.f;
    estimated_time_worst_case_seconds_ = 0.f;
    estimated_time_best_case_seconds_ = 0.f;

    const TimelinesDelegatesData& timelines_delegates_data = Manager::GetInstance().GetTimelinesDelegatesData();

    if (timelines_delegates_data.finished_timeline_delegate != nullptr)
    {
        LOGD("[TimelinePlayer::Cancel] Running FinishedTimelineDelegate");
        ACL_TimelineFinishedData timeline_finished_data = {};
        timeline_finished_data.finished_reason = canceledby_user ? ACL_TIMELINE_FINISHED_CANCEL
                                                                 : ACL_TIMELINE_FINISHED_ABORT;
        ACL_STRING_TO_CHAR_ARRAY(comment, timeline_finished_data.comment);
        timelines_delegates_data.finished_timeline_delegate(timeline_name.c_str(), timeline_finished_data);
    }

    return true;
}

void TimelinePlayer::CreateReportsForSequence(const std::string& sequence_name)
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }

    const std::string output_path = GetTimelineOutputPath();
    const std::string automation_report_file_name = sequence_name + "_AutomationReport.csv";
    const std::string test_report_file_name = sequence_name + "_TestReport.csv";
    timeline_report_data_.sequence_report_data = {
        std::make_shared<AutomationReport>(AutomationReport::CreateWriter<AutomationReport>(
            (std::filesystem::path(output_path) / automation_report_file_name).string())),
        std::make_shared<TestReport>(
            TestReport::CreateWriter<TestReport>((std::filesystem::path(output_path) / test_report_file_name).string()))
    };
}

void TimelinePlayer::CreateReportsForPrioritySteps()
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }

    /* Priority steps have no timeline name to derive a folder from, so the output
     * path is timestamp-only. */
    std::ostringstream string_stream;
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    string_stream << std::put_time(std::localtime(&time), "%Y%m%d-%H%M%S");
    priority_steps_output_path_ = (std::filesystem::path(Manager::GetInstance().GetRootPath()) /
                                   Settings::GetInstance().settings_paths.output_folder / string_stream.str())
                                      .string();

    const std::string automation_report_file_name = "AutomationReport.csv";
    const std::string test_report_file_name = "TestReport.csv";
    const std::string performance_report_file_name = "PerformanceReport.csv";

    priority_steps_report_data_ = TimelineReportData{
        { std::make_shared<AutomationReport>(AutomationReport::CreateWriter<AutomationReport>(
              (std::filesystem::path(priority_steps_output_path_) / automation_report_file_name).string())),
          std::make_shared<TestReport>(TestReport::CreateWriter<TestReport>(
              (std::filesystem::path(priority_steps_output_path_) / test_report_file_name).string())) },
        std::make_shared<PerformanceReport>(PerformanceReport::CreateWriter<PerformanceReport>(
            (std::filesystem::path(priority_steps_output_path_) / performance_report_file_name).string()))
    };
}

void TimelinePlayer::CreatePerformanceReport()
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }
    if (!timeline_player_data_.has_value())
    {
        return;
    }
    const std::string timeline_name = timeline_player_data_->timeline_data.GetTimelineName();

    const std::string output_path = GetTimelineOutputPath();
    const std::string performance_report_file_name = timeline_name + "_PerformanceReport.csv";

    timeline_report_data_.performance_report =
        std::make_shared<PerformanceReport>(PerformanceReport::CreateWriter<PerformanceReport>(
            (std::filesystem::path(output_path) / performance_report_file_name).string()));
}

std::string TimelinePlayer::GetPriorityStepsOutputPath()
{
    return priority_steps_output_path_;
}

static ACL_TestStepStatus StepStatusToACLStatus(TestStep::StepStatus status)
{
    switch (status)
    {
        case TestStep::StepStatus::kWaiting:
            return ACL_STEP_STATUS_WAITING;
        case TestStep::StepStatus::kExecuting:
            return ACL_STEP_STATUS_EXECUTING;
        case TestStep::StepStatus::kDelaying:
            return ACL_STEP_STATUS_DELAYING;
        case TestStep::StepStatus::kCompleted:
            return ACL_STEP_STATUS_COMPLETED;
        case TestStep::StepStatus::kTimeout:
            return ACL_STEP_STATUS_TIMEOUT;
        default:
            return ACL_STEP_STATUS_WAITING;
    }
}

static ACL_TestStepType StepTypeToACLType(TestStep::StepType type)
{
    switch (type)
    {
        case TestStep::StepType::kAction:
            return ACL_STEP_TYPE_ACTION;
        case TestStep::StepType::kAssertion:
            return ACL_STEP_TYPE_ASSERTION;
        case TestStep::StepType::kDelay:
            return ACL_STEP_TYPE_DELAY;
        default:
            return ACL_STEP_TYPE_ACTION;
    }
}

void TimelinePlayer::NotifyTestStepFinished(const std::shared_ptr<TestStep>& step)
{
    if (step == nullptr)
    {
        return;
    }

    const TimelinesDelegatesData& timelines_delegates_data = Manager::GetInstance().GetTimelinesDelegatesData();
    if (timelines_delegates_data.test_step_finished_delegate == nullptr)
    {
        return;
    }

    LOGD("[TimelinePlayer::NotifyTestStepFinished] Running TestStepFinishedDelegate");

    ACL_TestStepFinishedData test_step_finished_data = {};
    test_step_finished_data.type = StepTypeToACLType(step->GetStepType());

    const Hook step_hook = step->GetHook();
    ACL_STRING_TO_CHAR_ARRAY(step_hook.controller, test_step_finished_data.hook.hook_key.controller);
    ACL_STRING_TO_CHAR_ARRAY(step_hook.type, test_step_finished_data.hook.hook_key.type);
    MapToACLArguments(step_hook.arguments, test_step_finished_data.hook.hook_arguments);
    ACL_STRING_TO_CHAR_ARRAY(step->GetLabel(), test_step_finished_data.hook.label);

    test_step_finished_data.has_success = step->HasSuccess();
    ACL_STRING_TO_CHAR_ARRAY(step->GetComment(), test_step_finished_data.comment);

    timelines_delegates_data.test_step_finished_delegate(test_step_finished_data);
}

ACL_TimelineStatus TimelinePlayer::GetTimelineStatus()
{
    ACL_TimelineStatus status = {};

    if (!IsTimelineInProgress())
    {
        status.state = ACL_TIMELINE_IDLE;
        return status;
    }

    if (!timeline_player_data_.has_value())
    {
        status.state = ACL_TIMELINE_IDLE;
        return status;
    }

    status.state = paused_ ? ACL_TIMELINE_PAUSED : ACL_TIMELINE_RUNNING;
    ACL_STRING_TO_CHAR_ARRAY(timeline_player_data_->timeline_data.file_name, status.timeline_info.file_name);
    ACL_STRING_TO_CHAR_ARRAY(timeline_player_data_->timeline_data.name, status.timeline_info.name);
    ACL_STRING_TO_CHAR_ARRAY(timeline_player_data_->timeline_data.description, status.timeline_info.description);
    ACL_STRING_TO_CHAR_ARRAY(timeline_player_data_->timeline_data.estimated_time, status.timeline_info.estimated_time);
    status.total_steps = timeline_player_data_->timeline_data.total_steps;
    status.completed_steps = std::min(completed_steps_, status.total_steps);
    status.running_time = running_time_seconds_;
    status.estimated_time_worst_case_seconds = estimated_time_worst_case_seconds_;
    status.estimated_time_best_case_seconds = estimated_time_best_case_seconds_;

    if (active_test_step_ != nullptr)
    {
        ACL_STRING_TO_CHAR_ARRAY(active_test_step_->GetAlias(), status.current_test_step.name);
        ACL_STRING_TO_CHAR_ARRAY(active_test_step_->GetDescription(), status.current_test_step.description);
        const Hook step_hook = active_test_step_->GetHook();
        ACL_STRING_TO_CHAR_ARRAY(step_hook.controller, status.current_test_step.hook_data.hook_key.controller);
        ACL_STRING_TO_CHAR_ARRAY(step_hook.type, status.current_test_step.hook_data.hook_key.type);
        MapToACLArguments(step_hook.arguments, status.current_test_step.hook_data.hook_arguments);
        ACL_STRING_TO_CHAR_ARRAY(active_test_step_->GetLabel(), status.current_test_step.hook_data.label);
        status.current_test_step.status = StepStatusToACLStatus(active_test_step_->GetStepStatus());
    }

    return status;
}
