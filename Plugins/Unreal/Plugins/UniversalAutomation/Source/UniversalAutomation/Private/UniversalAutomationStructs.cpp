/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "UniversalAutomationStructs.h"
#include "UniversalAutomationStringConversion.h"

ACL_HookData FUniversalAutomationHookData::ToNativeHookData() const
{
    ACL_HookData NativeHookData = {};
    FStringToCharArray(NativeHookData.hook_key.controller, HookKey.Controller);
    FStringToCharArray(NativeHookData.hook_key.type, HookKey.Type);
    return NativeHookData;
}

ACL_ExecutionResult ConvertToNativeExecutionResult(EUniversalAutomationExecutionResultCategory Result)
{
    switch (Result)
    {
    case EUniversalAutomationExecutionResultCategory::PENDING: return ACL_EXEC_PENDING;
    case EUniversalAutomationExecutionResultCategory::EXECUTED: return ACL_EXEC_EXECUTED;
    case EUniversalAutomationExecutionResultCategory::FAILURE_GENERIC: return ACL_EXEC_FAILURE_GENERIC;
    case EUniversalAutomationExecutionResultCategory::FAILURE_PARSE_ARGUMENTS: return ACL_EXEC_FAILURE_PARSE_ARGUMENTS;
    case EUniversalAutomationExecutionResultCategory::FAILURE_INVALID_ARGUMENTS: return ACL_EXEC_FAILURE_INVALID_ARGUMENTS;
    case EUniversalAutomationExecutionResultCategory::FAILURE_CONDITIONS_NOT_MET: return ACL_EXEC_FAILURE_CONDITIONS_NOT_MET;
    case EUniversalAutomationExecutionResultCategory::ERROR: return ACL_EXEC_ERROR;
    default: return ACL_EXEC_ERROR;
    }
}

ACL_AssertionCheckResult ConvertToNativeAssertResult(EUniversalAutomationAssertionResultCategory Result)
{
    switch (Result)
    {
    case EUniversalAutomationAssertionResultCategory::PASSED: return ACL_ASSERTION_PASSED;
    case EUniversalAutomationAssertionResultCategory::FAILED: return ACL_ASSERTION_FAILED;
    case EUniversalAutomationAssertionResultCategory::ERROR: return ACL_ASSERTION_ERROR;
    default: return ACL_ASSERTION_ERROR;
    }
}

EUniversalAutomationTimelineState ConvertFromNativeTimelineState(ACL_TimelineState State)
{
    switch (State)
    {
    case ACL_TIMELINE_IDLE:    return EUniversalAutomationTimelineState::IDLE;
    case ACL_TIMELINE_RUNNING: return EUniversalAutomationTimelineState::RUNNING;
    case ACL_TIMELINE_PAUSED:  return EUniversalAutomationTimelineState::PAUSED;
    default: return EUniversalAutomationTimelineState::IDLE;
    }
}

EUniversalAutomationTimelineFinishedReason ConvertFromNativeTimelineFinishedReason(ACL_TimelineFinishedReason Reason)
{
    switch (Reason)
    {
    case ACL_TIMELINE_FINISHED_SUCCESS: return EUniversalAutomationTimelineFinishedReason::SUCCESS;
    case ACL_TIMELINE_FINISHED_ABORT:   return EUniversalAutomationTimelineFinishedReason::ABORT;
    case ACL_TIMELINE_FINISHED_CANCEL:  return EUniversalAutomationTimelineFinishedReason::CANCEL;
    default: return EUniversalAutomationTimelineFinishedReason::SUCCESS;
    }
}

ACL_ActionResult FUniversalAutomationActionResultData::ToNativeActionResultData() const
{
    ACL_ActionResult NativeActionResult = {};
    NativeActionResult.execution_result = ConvertToNativeExecutionResult(ExecutionResultCategory);
    FStringToCharArray(NativeActionResult.comment, Comments);
    return NativeActionResult;
}

ACL_AssertionResult FUniversalAutomationAssertionResultData::ToNativeAssertResultData() const
{
    ACL_AssertionResult NativeActionResult = {};
    NativeActionResult.execution_result = ConvertToNativeExecutionResult(ExecutionResultCategory);
    NativeActionResult.assertion_check_result = ConvertToNativeAssertResult(AssertionResultCategory);
    FStringToCharArray(NativeActionResult.comment, Comments);
    return NativeActionResult;
}

FUniversalAutomationHookData::FUniversalAutomationHookData(const ACL_HookData& nativeHookData)
    : HookKey({CharArrayToFString(nativeHookData.hook_key.controller), CharArrayToFString(nativeHookData.hook_key.type)})
    , Label(CharArrayToFString(nativeHookData.label))
{
    /* Build the Arguments map directly from the pre-parsed ACL_Arguments struct. */
    for (int32 i = 0; i < nativeHookData.hook_arguments.number_of_arguments; i++)
    {
        const ACL_Argument& Arg = nativeHookData.hook_arguments.arguments[i];
        Arguments.Add(CharArrayToFString(Arg.key), CharArrayToFString(Arg.value));
    }
}

FUniversalAutomationTimelineInfo::FUniversalAutomationTimelineInfo(const ACL_TimelineInfo& nativeTimelineInfo)
    : FileName(CharArrayToFString(nativeTimelineInfo.file_name))
    , Name(CharArrayToFString(nativeTimelineInfo.name))
    , Description(CharArrayToFString(nativeTimelineInfo.description))
    , EstimatedTime(CharArrayToFString(nativeTimelineInfo.estimated_time))
{
}

EUniversalAutomationTestStepStatus ConvertFromNativeTestStepStatus(ACL_TestStepStatus Status)
{
    switch (Status)
    {
    case ACL_STEP_STATUS_WAITING:   return EUniversalAutomationTestStepStatus::WAITING;
    case ACL_STEP_STATUS_EXECUTING: return EUniversalAutomationTestStepStatus::EXECUTING;
    case ACL_STEP_STATUS_DELAYING:  return EUniversalAutomationTestStepStatus::DELAYING;
    case ACL_STEP_STATUS_COMPLETED: return EUniversalAutomationTestStepStatus::COMPLETED;
    case ACL_STEP_STATUS_TIMEOUT:   return EUniversalAutomationTestStepStatus::TIMEOUT;
    default: return EUniversalAutomationTestStepStatus::WAITING;
    }
}

FUniversalAutomationCurrentTestStepData::FUniversalAutomationCurrentTestStepData(const ACL_CurrentTestStepData& nativeData)
    : Name(CharArrayToFString(nativeData.name))
    , Description(CharArrayToFString(nativeData.description))
    , HookData(FUniversalAutomationHookData(nativeData.hook_data))
    , Status(ConvertFromNativeTestStepStatus(nativeData.status))
{
}

EUniversalAutomationTestStepType ConvertFromNativeTestStepType(ACL_TestStepType Type)
{
    switch (Type)
    {
    case ACL_STEP_TYPE_ACTION:    return EUniversalAutomationTestStepType::ACTION;
    case ACL_STEP_TYPE_ASSERTION: return EUniversalAutomationTestStepType::ASSERTION;
    case ACL_STEP_TYPE_DELAY:     return EUniversalAutomationTestStepType::DELAY;
    default: return EUniversalAutomationTestStepType::ACTION;
    }
}

FUniversalAutomationTestStepFinishedData::FUniversalAutomationTestStepFinishedData(const ACL_TestStepFinishedData& nativeData)
    : Type(ConvertFromNativeTestStepType(nativeData.type))
    , Hook(FUniversalAutomationHookData(nativeData.hook))
    , bHasSuccess(nativeData.has_success)
    , Comment(CharArrayToFString(nativeData.comment))
{
}

FUniversalAutomationTimelineStatus::FUniversalAutomationTimelineStatus(const ACL_TimelineStatus& nativeStatus)
    : State(ConvertFromNativeTimelineState(nativeStatus.state))
    , TimelineInfo(FUniversalAutomationTimelineInfo(nativeStatus.timeline_info))
    , TotalSteps(nativeStatus.total_steps)
    , CompletedSteps(nativeStatus.completed_steps)
    , RunningTime(nativeStatus.running_time)
    , EstimatedTimeWorstCaseSeconds(nativeStatus.estimated_time_worst_case_seconds)
    , EstimatedTimeBestCaseSeconds(nativeStatus.estimated_time_best_case_seconds)
    , CurrentTestStep(FUniversalAutomationCurrentTestStepData(nativeStatus.current_test_step))
{
}

FUniversalAutomationOutputInfo::FUniversalAutomationOutputInfo(const ACL_OutputInfo& nativeOutputInfo)
    : bValidOutputPath(nativeOutputInfo.valid_output_path)
    , OutputPath(CharArrayToFString(nativeOutputInfo.output_path))
{
}
