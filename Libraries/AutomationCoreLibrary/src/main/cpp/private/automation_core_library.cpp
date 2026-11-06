/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "automation_core_library.h"
#include "manager.h"
#include "settings/settings.h"
#include "utils/log.h"
#include "utils/string_conversion.h"
#include "version.h"
#include <algorithm>
#include <vector>

using namespace qualcomm::automation_core_library;

void ACL_Update(float delta_time)
{
    Manager::GetInstance().Update(delta_time);
}

void ACL_SubmitPerformanceMetrics(const ACL_MetricsData* data, const ACL_AdditionalMetricsData* additional_data)
{
    Manager::GetInstance().WritePerformanceReportLine(*data, *additional_data);
}

bool ACL_StartTimeline(const char* timeline_filename)
{
    std::string sanitized_timeline_filename = (timeline_filename != nullptr ? timeline_filename : std::string());
    LOGD("[ACL_StartTimeline] timeline_filename: %s", sanitized_timeline_filename.c_str());
    return Manager::GetInstance().StartTimeline(sanitized_timeline_filename);
}

bool ACL_Initialize(const ACL_TestAutomationSettings* test_automation_settings)
{
    LOGI("[ACL_Initialize] AutomationCoreLibrary version: %s", ACL_VERSION);
    LOGD("[ACL_Initialize] TestAutomationSettings app_id - %s", test_automation_settings->app_id);
    return Manager::GetInstance().Initialize(*test_automation_settings);
}

void ACL_RegisterStartedTimelineDelegate(ACL_StartedTimelineDelegate delegate)
{
    LOGD("[ACL_RegisterStartedTimelineDelegate] delegate: %p", (void*)delegate);
    Manager::GetInstance().SetStartedTimelineDelegate(delegate);
}

void ACL_RegisterFinishedTimelineDelegate(ACL_FinishedTimelineDelegate delegate)
{
    LOGD("[ACL_RegisterFinishedTimelineDelegate] delegate: %p", (void*)delegate);
    Manager::GetInstance().SetFinishedTimelineDelegate(delegate);
}

void ACL_RegisterStartedSequenceDelegate(ACL_StartedSequenceDelegate delegate)
{
    LOGD("[ACL_RegisterStartedSequenceDelegate] delegate: %p", (void*)delegate);
    Manager::GetInstance().SetStartedSequenceDelegate(delegate);
}

void ACL_RegisterFinishedSequenceDelegate(ACL_FinishedSequenceDelegate delegate)
{
    LOGD("[ACL_RegisterFinishedSequenceDelegate] delegate: %p", (void*)delegate);
    Manager::GetInstance().SetFinishedSequenceDelegate(delegate);
}

void ACL_RegisterTestStepFinishedDelegate(ACL_TestStepFinishedDelegate delegate)
{
    LOGD("[ACL_RegisterTestStepFinishedDelegate] delegate: %p", (void*)delegate);
    Manager::GetInstance().SetTestStepFinishedDelegate(delegate);
}

void ACL_RegisterPlayActionDelegate(ACL_HookKey key, ACL_PlayActionDelegate delegate)
{
    LOGD("[ACL_RegisterPlayActionDelegate] action: %s - %s, delegate: %p", key.controller, key.type,
         (void*)delegate);
    Manager::GetInstance().RegisterPlayActionDelegate(key, delegate);
}

void ACL_RegisterCheckAssertionDelegate(ACL_HookKey key, ACL_CheckAssertionDelegate delegate)
{
    LOGD("[ACL_RegisterCheckAssertionDelegate] assertion:  %s - %s, delegate: %p", key.controller, key.type,
         (void*)delegate);
    Manager::GetInstance().RegisterCheckAssertionDelegate(key, delegate);
}

void ACL_UnregisterPlayActionDelegate(ACL_HookKey key)
{
    LOGD("[ACL_UnregisterPlayActionDelegate] action: %s - %s", key.controller, key.type);
    Manager::GetInstance().UnregisterPlayActionDelegate(key);
}

void ACL_UnregisterCheckAssertionDelegate(ACL_HookKey key)
{
    LOGD("[ACL_UnregisterCheckAssertDelegate] assertion: %s - %s", key.controller, key.type);
    Manager::GetInstance().UnregisterCheckAssertionDelegate(key);
}

ACL_OutputInfo ACL_GetCurrentOutputInfo()
{
    ACL_OutputInfo result = {};

    ReportOutputPath info = Manager::GetInstance().GetReportOutputPath();

    result.valid_output_path = info.valid_output_path;

    ACL_STRING_TO_CHAR_ARRAY(info.output_path, result.output_path);
    LOGD("[ACL_GetCurrentOutputInfo] Valid Path: %s, Path: %s",
         result.valid_output_path ? "true" : "false", result.output_path);

    return result;
}

ACL_AvailableTimelines ACL_GetAvailableTimelines()
{
    ACL_AvailableTimelines result = {};

    std::vector<TimelineInfo> timelines = Manager::GetInstance().GetAvailableTimelines();
    LOGD("[ACL_GetAvailableTimelines] Found %zu timelines", timelines.size());

    if (timelines.size() > static_cast<size_t>(ACL_MAX_TIMELINES_SIZE))
    {
        LOGW("[ACL_GetAvailableTimelines] Found %zu timelines but result is capped at ACL_MAX_TIMELINES_SIZE (%d). Some timelines will be omitted.",
             timelines.size(), ACL_MAX_TIMELINES_SIZE);
    }

    int count = static_cast<int>(std::min(timelines.size(), static_cast<size_t>(ACL_MAX_TIMELINES_SIZE)));
    result.timelines_count = count;
    for (int i = 0; i < count; ++i)
    {
        ACL_STRING_TO_CHAR_ARRAY(timelines[i].file_name, result.timelines[i].file_name);
        ACL_STRING_TO_CHAR_ARRAY(timelines[i].name, result.timelines[i].name);
        ACL_STRING_TO_CHAR_ARRAY(timelines[i].description, result.timelines[i].description);
        ACL_STRING_TO_CHAR_ARRAY(timelines[i].estimated_time, result.timelines[i].estimated_time);
    }

    return result;
}

bool ACL_PauseTimeline()
{
    LOGD("[ACL_PauseTimeline]");
    return Manager::GetInstance().PauseTimeline();
}

bool ACL_ResumeTimeline()
{
    LOGD("[ACL_ResumeTimeline]");
    return Manager::GetInstance().ResumeTimeline();
}

bool ACL_CancelTimeline()
{
    LOGD("[ACL_CancelTimeline]");
    return Manager::GetInstance().CancelTimeline(true, "Timeline execution canceled by the user");
}

ACL_TimelineState ACL_GetTimelineState()
{
    return Manager::GetInstance().GetTimelineState();
}

ACL_TimelineStatus ACL_GetTimelineStatus()
{
    return Manager::GetInstance().GetTimelineStatus();
}
