/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <filesystem>
#include <string>

#include "manager.h"
#include "parse_structs.h"
#include "parser.h"
#include "report_writer/report_writer_structs.h"
#include "settings/settings.h"
#include "utils/log.h"
#include "utils/string_conversion.h"

using namespace qualcomm::automation_core_library;

#if defined(_WIN32)
#include <shlobj.h>
#include <windows.h>
#endif

#if defined(__ANDROID__)
#define AndroidRootPath "/sdcard"
#endif

bool Manager::Initialize(const ACL_TestAutomationSettings& test_automation_settings)
{
    Settings::GetInstance().SetSettings(test_automation_settings);

    const std::string dictionaries_path =
        (std::filesystem::path(GetRootPath()) / Settings::GetInstance().settings_paths.dictionary_repository).string();
    parser_.ParseDictionaries(dictionaries_path, action_map_, assertion_map_);

    if (assertion_map_.size() == 0 && action_map_.size() == 0)
    {
        LOGW("[Manager::Initialize] No dictionaries entries loaded from path %s", dictionaries_path.c_str());
        return false;
    }

    if (auto_start_timeline_.has_value())
    {
        StartTimeline(*auto_start_timeline_);
    }
    return true;
}

void Manager::SetStartedTimelineDelegate(ACL_StartedTimelineDelegate delegate)
{
    timelines_delegates_data_.started_timeline_delegate = delegate;
}

void Manager::SetFinishedTimelineDelegate(ACL_FinishedTimelineDelegate delegate)
{
    timelines_delegates_data_.finished_timeline_delegate = delegate;
}

void Manager::SetStartedSequenceDelegate(ACL_StartedSequenceDelegate delegate)
{
    timelines_delegates_data_.started_sequence_delegate = delegate;
}

void Manager::SetFinishedSequenceDelegate(ACL_FinishedSequenceDelegate delegate)
{
    timelines_delegates_data_.finished_sequence_delegate = delegate;
}

void Manager::SetTestStepFinishedDelegate(ACL_TestStepFinishedDelegate delegate)
{
    timelines_delegates_data_.test_step_finished_delegate = delegate;
}

void Manager::RegisterPlayActionDelegate(const ACL_HookKey& key, ACL_PlayActionDelegate delegate)
{
    HookKey converted_key = {
        ACL_CHAR_ARRAY_TO_STRING(key.controller),
        ACL_CHAR_ARRAY_TO_STRING(key.type),
    };
    timelines_delegates_data_.play_action_delegate_map[converted_key] = delegate;
}

void Manager::UnregisterPlayActionDelegate(const ACL_HookKey& key)
{
    HookKey converted_key = {
        ACL_CHAR_ARRAY_TO_STRING(key.controller),
        ACL_CHAR_ARRAY_TO_STRING(key.type),
    };
    timelines_delegates_data_.play_action_delegate_map.erase(converted_key);
}

void Manager::RegisterCheckAssertionDelegate(const ACL_HookKey& key, ACL_CheckAssertionDelegate delegate)
{
    HookKey converted_key = {
        ACL_CHAR_ARRAY_TO_STRING(key.controller),
        ACL_CHAR_ARRAY_TO_STRING(key.type),
    };
    timelines_delegates_data_.check_assertion_delegate_map[converted_key] = delegate;
}

void Manager::UnregisterCheckAssertionDelegate(const ACL_HookKey& key)
{
    HookKey converted_key = {
        ACL_CHAR_ARRAY_TO_STRING(key.controller),
        ACL_CHAR_ARRAY_TO_STRING(key.type),
    };
    timelines_delegates_data_.check_assertion_delegate_map.erase(converted_key);
}

const TimelinesDelegatesData& Manager::GetTimelinesDelegatesData() const
{
    return timelines_delegates_data_;
}

void Manager::WritePerformanceReportLine(const ACL_MetricsData& data, const ACL_AdditionalMetricsData& additional_data)
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }

    auto report = timeline_player_.GetTimelineReportData().performance_report;
    if (report == nullptr)
    {
        LOGW("[Manager::WriteAutomationReportLine] Invalid performance automation report");
        return;
    }
    PerformanceReportArgs args;
    args.frames_per_second = data.frames_per_second;
    args.frames_per_second_average = data.frames_per_second_average;

    for (int index = 0; index < ACL_MAX_ADDITIONAL_PERF_METRICS_SIZE; ++index)
    {
        std::string header = ACL_CHAR_ARRAY_TO_STRING(additional_data.headers[index]);
        std::string value = ACL_CHAR_ARRAY_TO_STRING(additional_data.values[index]);

        if (!header.empty() && !value.empty())
        {
            args.additional_performance_args.push_back({ header, value });
        }
    }
    report->WriteContentLine(args);
}

void Manager::WriteAutomationReportLine(const AutomationReportArgs& args)
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }

    auto report = timeline_player_.GetTimelineReportData().sequence_report_data.automation_report;
    if (report == nullptr)
    {
        LOGW("[Manager::WriteAutomationReportLine] Invalid sequence automation report");
        return;
    }
    report->WriteContentLine(args);
}

void Manager::WriteTestReportLine(const TestReportArgs& args)
{
    if (!Settings::GetInstance().enable_reporting)
    {
        return;
    }

    auto report = timeline_player_.GetTimelineReportData().sequence_report_data.test_report;
    if (report == nullptr)
    {
        LOGW("[Manager::WriteAutomationReportLine] Invalid sequence test report");
        return;
    }
    report->WriteContentLine(args);
}

Manager& Manager::GetInstance()
{
    static Manager instance;
    return instance;
}

bool Manager::StartTimeline(const std::string& timeline_filename)
{
    Settings& settings = Settings::GetInstance();
    settings.Print();

    const std::string timeline_file_path =
        (std::filesystem::path(GetRootPath()) / settings.settings_paths.timeline_repository / timeline_filename).string();
    std::optional<TimelineData> timeline = parser_.ParseTimeline(timeline_file_path, action_map_, assertion_map_);
    if (!timeline.has_value())
    {
        LOGW("[Manager::StartTimeline] No Timeline found from filename %s ", timeline_filename.c_str());
        return false;
    }

    timeline_player_.StartTimeline(std::move(*timeline));
    return true;
}

void Manager::SaveAutoStartTimeline(const std::string& timeline_filename)
{
    auto_start_timeline_ = timeline_filename;
}

void Manager::Update(float delta_time)
{
    RetrievePriorityItems();
    timeline_player_.Update(delta_time);
}

Manager::Manager()
    : timelines_delegates_data_({ nullptr, nullptr, nullptr, nullptr, nullptr, {}, {} })
    , action_map_({})
    , assertion_map_({})
{
}

Manager::~Manager() = default;

void Manager::RetrievePriorityItems()
{
    while (!priority_items_.IsEmpty())
    {
        auto item = priority_items_.TryPop();
        if (!item.has_value())
        {
            continue;
        }
        auto priority_item = parser_.ParseSequenceItem(*item, action_map_, assertion_map_);
        if (!priority_item.has_value())
        {
            continue;
        }

        (*priority_item)->SetSource(TestStep::StepSource::kCommandLine);
        timeline_player_.EnqueuePriorityTestStep(*priority_item);
    }
}

std::string Manager::GetRootPath()
{
    /* Resolving the root path on Windows involves a Shell API call (SHGetKnownFolderPath), so the
     * result is cached for the lifetime of the process rather than recomputed on every call. */
    static std::string root_path;
    if (!root_path.empty())
    {
        LOGD("[Manager::GetRootPath] Cached root path: %s ", root_path.c_str());
        return root_path;
    }

    Settings& current_settings = Settings::GetInstance();
    root_path = current_settings.settings_paths.root_folder;
#if defined(__ANDROID__)
    root_path = (std::filesystem::path(AndroidRootPath) / root_path).string();
#elif defined(_WIN32)
    if (current_settings.use_user_document_dir_as_root_for_windows)
    {
        PWSTR user_path = nullptr;
        HRESULT ret = SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &user_path);
        if (SUCCEEDED(ret))
        {
            std::wstring temp_windows_user_dir(user_path);
            std::string user_dir = std::string(temp_windows_user_dir.begin(), temp_windows_user_dir.end());
            LOGD("[Manager::GetRootPath] Win User dir: %s ", user_dir.c_str());
            std::replace(user_dir.begin(), user_dir.end(), '\\', '/');
            root_path = (std::filesystem::path(user_dir) / root_path).string();
            CoTaskMemFree(user_path);
        }
    }
#endif
    return root_path;
}

void Manager::EnqueuePriorityAssert(std::string name, const std::string& args, int duration, int timeout, bool abort_on_fail)
{
    priority_items_.Push({ .delay = 0,
                           .assertion = std::move(name),
                           .arguments = std::move(ParseArgumentsToMap(args)),
                           .duration = duration,
                           .timeout = timeout,
                           .force_timeout = false,
                           .abort_on_fail = abort_on_fail });
}

void Manager::EnqueuePriorityAction(std::string name, const std::string& args, int timeout, bool abort_on_fail)
{
    priority_items_.Push({ .delay = 0,
                           .play = std::move(name),
                           .arguments = std::move(ParseArgumentsToMap(args)),
                           .duration = 0,
                           .timeout = timeout,
                           .force_timeout = false,
                           .abort_on_fail = abort_on_fail });
}

std::vector<TimelineInfo> Manager::GetAvailableTimelines()
{
    std::vector<TimelineInfo> timelines;

    const std::string timeline_path =
        (std::filesystem::path(GetRootPath()) / Settings::GetInstance().settings_paths.timeline_repository).string();

    if (!std::filesystem::exists(timeline_path) || !std::filesystem::is_directory(timeline_path))
    {
        LOGW("[Manager::GetAvailableTimelines] Timeline repository path does not exist or is not a directory: %s",
             timeline_path.c_str());
        return timelines;
    }

    for (const auto& entry : std::filesystem::directory_iterator(timeline_path))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".json")
        {
            std::optional<TimelineInfo> timeline_metadata = parser_.GetTimelineInfo(entry.path().string());
            if (timeline_metadata.has_value())
            {
                timelines.push_back(*timeline_metadata);
            }
        }
    }

    LOGD("[Manager::GetAvailableTimelines] Found %zu timelines in %s", timelines.size(), timeline_path.c_str());
    return timelines;
}

ReportOutputPath Manager::GetReportOutputPath()
{
    ReportOutputPath info;

    /* Prioritize return timeline output info if existing timeline running. */
    if (timeline_player_.IsTimelineInProgress())
    {
        info.valid_output_path = true;
        info.output_path = timeline_player_.GetTimelineOutputPath();
        return info;
    }

    /* Return priority steps output info in case not any timeline running. */
    std::string priority_path = timeline_player_.GetPriorityStepsOutputPath();
    info.valid_output_path = !priority_path.empty();
    info.output_path = priority_path;
    return info;
}

bool Manager::PauseTimeline()
{
    return timeline_player_.Pause();
}

bool Manager::ResumeTimeline()
{
    return timeline_player_.Resume();
}

bool Manager::CancelTimeline(bool canceledby_user, const std::string& comment)
{
    return timeline_player_.Cancel(canceledby_user, comment);
}

ACL_TimelineState Manager::GetTimelineState()
{
    if (!timeline_player_.IsTimelineInProgress())
    {
        return ACL_TIMELINE_IDLE;
    }
    if (timeline_player_.IsPaused())
    {
        return ACL_TIMELINE_PAUSED;
    }
    return ACL_TIMELINE_RUNNING;
}

ACL_TimelineStatus Manager::GetTimelineStatus()
{
    return timeline_player_.GetTimelineStatus();
}
