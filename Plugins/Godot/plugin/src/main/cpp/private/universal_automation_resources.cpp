/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <godot_cpp/core/class_db.hpp>
#include <universal_automation_resources.h>
#include <universal_automation_string_conversion.h>

using namespace godot;

ACL_ExecutionResult ConvertToNativeExecutionResult(ExecutionResultCategory result)
{
    switch (result)
    {
        case ExecutionResultCategory::GD_EXEC_PENDING:
            return ACL_EXEC_PENDING;
        case ExecutionResultCategory::GD_EXEC_EXECUTED:
            return ACL_EXEC_EXECUTED;
        case ExecutionResultCategory::GD_EXEC_FAILURE_GENERIC:
            return ACL_EXEC_FAILURE_GENERIC;
        case ExecutionResultCategory::GD_EXEC_FAILURE_PARSE_ARGUMENTS:
            return ACL_EXEC_FAILURE_PARSE_ARGUMENTS;
        case ExecutionResultCategory::GD_EXEC_FAILURE_INVALID_ARGUMENTS:
            return ACL_EXEC_FAILURE_INVALID_ARGUMENTS;
        case ExecutionResultCategory::GD_EXEC_FAILURE_CONDITIONS_NOT_MET:
            return ACL_EXEC_FAILURE_CONDITIONS_NOT_MET;
        case ExecutionResultCategory::GD_EXEC_ERROR:
            return ACL_EXEC_ERROR;
        default:
            return ACL_EXEC_ERROR;
    }
}

ACL_AssertionCheckResult ConvertToNativeAssertionResult(AssertionResultCategory result)
{
    /* Converts assertion result categories to native ACL equivalents for compatibility. */
    switch (result)
    {
        case AssertionResultCategory::GD_ASSERT_PASSED:
            return ACL_ASSERTION_PASSED;
        case AssertionResultCategory::GD_ASSERT_FAILED:
            return ACL_ASSERTION_FAILED;
        case AssertionResultCategory::GD_ASSERT_ERROR:
            return ACL_ASSERTION_ERROR;
        default:
            return ACL_ASSERTION_ERROR;
    }
}

void UniversalAutomationActionResultData::_bind_methods()
{
    /* Registers methods and properties for Godot's scripting system. Enables editor integration. */
    ClassDB::bind_method(D_METHOD("set_execution_result_category", "category"), &UniversalAutomationActionResultData::SetExecutionResultCategory);
    ClassDB::bind_method(D_METHOD("get_execution_result_category"), &UniversalAutomationActionResultData::GetExecutionResultCategory);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "execution_result_category", PROPERTY_HINT_ENUM, "Pending,Executed,Failure Generic,Failure Parse Arguments,Failure Invalid Arguments,Failure Conditions Not Met,Error"), "set_execution_result_category", "get_execution_result_category");

    ClassDB::bind_method(D_METHOD("set_comments", "comments"), &UniversalAutomationActionResultData::SetComments);
    ClassDB::bind_method(D_METHOD("get_comments"), &UniversalAutomationActionResultData::GetComments);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "comments"), "set_comments", "get_comments");

    /* Exposes enum constants to the scripting environment for use in GDScript. */
    BIND_ENUM_CONSTANT(GD_EXEC_PENDING);
    BIND_ENUM_CONSTANT(GD_EXEC_EXECUTED);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_GENERIC);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_PARSE_ARGUMENTS);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_INVALID_ARGUMENTS);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_CONDITIONS_NOT_MET);
    BIND_ENUM_CONSTANT(GD_EXEC_ERROR);
}

void UniversalAutomationActionResultData::SetExecutionResultCategory(ExecutionResultCategory category)
{
    execution_result_category_ = category;
}

ExecutionResultCategory UniversalAutomationActionResultData::GetExecutionResultCategory() const
{
    return execution_result_category_;
}

void UniversalAutomationActionResultData::SetComments(const String& comments)
{
    comments_ = comments;
}

String UniversalAutomationActionResultData::GetComments() const
{
    return comments_;
}

ACL_ActionResult UniversalAutomationActionResultData::ToNativeActionResultData() const
{
    /* Converts internal data to native ACL format for interoperability with external systems. */
    ACL_ActionResult result = {};
    result.execution_result = ConvertToNativeExecutionResult(execution_result_category_);
    UA_GD_STRING_TO_CHAR_ARRAY(result.comment, comments_);
    return result;
}

void UniversalAutomationAssertionResultData::_bind_methods()
{
    /* Registers methods and properties for Godot's scripting system. Enables editor integration. */
    ClassDB::bind_method(D_METHOD("set_execution_result_category", "category"), &UniversalAutomationAssertionResultData::SetExecutionResultCategory);
    ClassDB::bind_method(D_METHOD("get_execution_result_category"), &UniversalAutomationAssertionResultData::GetExecutionResultCategory);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "execution_result_category", PROPERTY_HINT_ENUM, "Pending,Executed,Failure Generic,Failure Parse Arguments,Failure Invalid Arguments,Failure Conditions Not Met,Error"), "set_execution_result_category", "get_execution_result_category");

    ClassDB::bind_method(D_METHOD("set_assertion_result_category", "category"), &UniversalAutomationAssertionResultData::SetAssertionResultCategory);
    ClassDB::bind_method(D_METHOD("get_assertion_result_category"), &UniversalAutomationAssertionResultData::GetExecutionResultCategory); /* TODO(AS): Possible bug – should this call GetAssertionResultCategory instead? */

    ADD_PROPERTY(PropertyInfo(Variant::INT, "assertion_result_category", PROPERTY_HINT_ENUM, "Passed,Failed,Error"), "set_assertion_result_category", "get_assertion_result_category");

    ClassDB::bind_method(D_METHOD("set_comments", "comments"), &UniversalAutomationAssertionResultData::SetComments);
    ClassDB::bind_method(D_METHOD("get_comments"), &UniversalAutomationAssertionResultData::GetComments);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "comments"), "set_comments", "get_comments");

    /* Exposes execution and assertion result enums to the scripting environment. */
    BIND_ENUM_CONSTANT(GD_EXEC_PENDING);
    BIND_ENUM_CONSTANT(GD_EXEC_EXECUTED);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_GENERIC);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_PARSE_ARGUMENTS);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_INVALID_ARGUMENTS);
    BIND_ENUM_CONSTANT(GD_EXEC_FAILURE_CONDITIONS_NOT_MET);
    BIND_ENUM_CONSTANT(GD_EXEC_ERROR);

    BIND_ENUM_CONSTANT(GD_ASSERT_PASSED);
    BIND_ENUM_CONSTANT(GD_ASSERT_FAILED);
    BIND_ENUM_CONSTANT(GD_ASSERT_ERROR);
}

void UniversalAutomationAssertionResultData::SetExecutionResultCategory(ExecutionResultCategory category)
{
    execution_result_category_ = category;
}

ExecutionResultCategory UniversalAutomationAssertionResultData::GetExecutionResultCategory() const
{
    return execution_result_category_;
}

void UniversalAutomationAssertionResultData::SetAssertionResultCategory(AssertionResultCategory category)
{
    assertion_result_category_ = category;
}

AssertionResultCategory UniversalAutomationAssertionResultData::GetAssertionResultCategory() const
{
    return assertion_result_category_;
}

void UniversalAutomationAssertionResultData::SetComments(const String& comments)
{
    comments_ = comments;
}

String UniversalAutomationAssertionResultData::GetComments() const
{
    return comments_;
}

ACL_AssertionResult UniversalAutomationAssertionResultData::ToNativeAssertionResultData() const
{
    /* Converts internal assertion result data to native ACL format for external use. */
    ACL_AssertionResult result = {};
    result.execution_result = ConvertToNativeExecutionResult(execution_result_category_);
    result.assertion_check_result = ConvertToNativeAssertionResult(assertion_result_category_);
    UA_GD_STRING_TO_CHAR_ARRAY(result.comment, comments_);
    return result;
}

void UniversalAutomationHookKey::_bind_methods()
{
    /* Registers hook key properties for use in Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("set_controller", "controller"), &UniversalAutomationHookKey::SetController);
    ClassDB::bind_method(D_METHOD("get_controller"), &UniversalAutomationHookKey::GetController);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "controller"), "set_controller", "get_controller");

    ClassDB::bind_method(D_METHOD("set_type", "type"), &UniversalAutomationHookKey::SetType);
    ClassDB::bind_method(D_METHOD("get_type"), &UniversalAutomationHookKey::GetType);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "type"), "set_type", "get_type");
}

void UniversalAutomationHookKey::SetController(const String& controller)
{
    controller_ = controller;
}

String UniversalAutomationHookKey::GetController() const
{
    return controller_;
}

void UniversalAutomationHookKey::SetType(const String& type)
{
    type_ = type;
}

String UniversalAutomationHookKey::GetType() const
{
    return type_;
}

String UniversalAutomationHookKey::GetDictionaryKey() const
{
    /* Constructs a unique dictionary key by combining controller and type. */
    return String(controller_ + String("::") + type_);
}

void UniversalAutomationHookData::_bind_methods()
{
    /* Registers hook key setter and getter for Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("set_hook_key", "hook_key"), &UniversalAutomationHookData::SetHookKey);
    ClassDB::bind_method(D_METHOD("get_hook_key"), &UniversalAutomationHookData::GetHookKey);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "hook_key", PROPERTY_HINT_RESOURCE_TYPE, "UniversalAutomationHookKey"), "set_hook_key", "get_hook_key");

    /* Registers arguments getter for Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("get_arguments"), &UniversalAutomationHookData::GetArguments);
    ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "arguments"), "", "get_arguments");
    /* Registers label getter for Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("get_label"), &UniversalAutomationHookData::GetLabel);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "label"), "", "get_label");
}

void UniversalAutomationHookData::Init(const ACL_HookData& native_hook_data)
{
    /* Instantiates and populates hook key from native structure. */
    hook_key_.instantiate();
    hook_key_->SetController(UA_CHAR_ARRAY_TO_GD_STRING(native_hook_data.hook_key.controller));
    hook_key_->SetType(UA_CHAR_ARRAY_TO_GD_STRING(native_hook_data.hook_key.type));
    label_ = UA_CHAR_ARRAY_TO_GD_STRING(native_hook_data.label);

    /* Build the arguments dictionary directly from the pre-parsed ACL_Arguments struct. */
    for (int index = 0; index < native_hook_data.hook_arguments.number_of_arguments; ++index)
    {
        const ACL_Argument& argument = native_hook_data.hook_arguments.arguments[index];
        arguments_[UA_CHAR_ARRAY_TO_GD_STRING(argument.key)] = UA_CHAR_ARRAY_TO_GD_STRING(argument.value);
    }
}

void UniversalAutomationHookData::SetHookKey(const Ref<UniversalAutomationHookKey>& key)
{
    hook_key_ = key;
}

Ref<UniversalAutomationHookKey> UniversalAutomationHookData::GetHookKey() const
{
    return hook_key_;
}

String UniversalAutomationHookData::GetLabel() const
{
    return label_;
}

Dictionary UniversalAutomationHookData::GetArguments() const
{
    return arguments_;
}

void UniversalAutomationTimelineInfo::_bind_methods()
{
    /* Registers timeline info properties for use in Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("get_file_name"), &UniversalAutomationTimelineInfo::GetFileName);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "file_name"), "", "get_file_name");

    ClassDB::bind_method(D_METHOD("get_name"), &UniversalAutomationTimelineInfo::GetName);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "name"), "", "get_name");

    ClassDB::bind_method(D_METHOD("get_description"), &UniversalAutomationTimelineInfo::GetDescription);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"), "", "get_description");

    ClassDB::bind_method(D_METHOD("get_estimated_time"), &UniversalAutomationTimelineInfo::GetEstimatedTime);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "estimated_time"), "", "get_estimated_time");
}

void UniversalAutomationTimelineInfo::Init(const ACL_TimelineInfo& native_timeline_info)
{
    /* Initializes internal state from native ACL timeline info structure. */
    file_name_ = UA_CHAR_ARRAY_TO_GD_STRING(native_timeline_info.file_name);
    name_ = UA_CHAR_ARRAY_TO_GD_STRING(native_timeline_info.name);
    description_ = UA_CHAR_ARRAY_TO_GD_STRING(native_timeline_info.description);
    estimated_time_ = UA_CHAR_ARRAY_TO_GD_STRING(native_timeline_info.estimated_time);
}

String UniversalAutomationTimelineInfo::GetFileName() const
{
    return file_name_;
}

String UniversalAutomationTimelineInfo::GetName() const
{
    return name_;
}

String UniversalAutomationTimelineInfo::GetDescription() const
{
    return description_;
}

String UniversalAutomationTimelineInfo::GetEstimatedTime() const
{
    return estimated_time_;
}

void UniversalAutomationOutputInfo::_bind_methods()
{
    /* Registers output info properties for use in Godot's scripting system. */
    ClassDB::bind_method(D_METHOD("set_valid_output_path", "valid"), &UniversalAutomationOutputInfo::SetValidOutputPath);
    ClassDB::bind_method(D_METHOD("get_valid_output_path"), &UniversalAutomationOutputInfo::GetValidOutputPath);
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "valid_output_path"), "set_valid_output_path", "get_valid_output_path");

    ClassDB::bind_method(D_METHOD("set_output_path", "path"), &UniversalAutomationOutputInfo::SetOutputPath);
    ClassDB::bind_method(D_METHOD("get_output_path"), &UniversalAutomationOutputInfo::GetOutputPath);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "output_path"), "set_output_path", "get_output_path");
}

godot::String TimelineStateCategoryToString(TimelineStateCategory state)
{
    switch (state)
    {
        case GD_TIMELINE_IDLE:
            return "IDLE";
        case GD_TIMELINE_RUNNING:
            return "RUNNING";
        case GD_TIMELINE_PAUSED:
            return "PAUSED";
        default:
            return "UNKNOWN";
    }
}

godot::String TestStepStatusCategoryToString(TestStepStatusCategory status)
{
    switch (status)
    {
        case GD_STEP_WAITING:
            return "WAITING";
        case GD_STEP_EXECUTING:
            return "EXECUTING";
        case GD_STEP_DELAYING:
            return "DELAYING";
        case GD_STEP_COMPLETED:
            return "COMPLETED";
        case GD_STEP_TIMEOUT:
            return "TIMEOUT";
        default:
            return "UNKNOWN";
    }
}

godot::String TestStepTypeCategoryToString(TestStepTypeCategory type)
{
    switch (type)
    {
        case GD_STEP_TYPE_ACTION:
            return "ACTION";
        case GD_STEP_TYPE_ASSERTION:
            return "ASSERTION";
        case GD_STEP_TYPE_DELAY:
            return "DELAY";
        default:
            return "UNKNOWN";
    }
}

godot::String TimelineFinishedReasonCategoryToString(TimelineFinishedReasonCategory reason)
{
    switch (reason)
    {
        case GD_TIMELINE_FINISHED_SUCCESS:
            return "SUCCESS";
        case GD_TIMELINE_FINISHED_ABORT:
            return "ABORT";
        case GD_TIMELINE_FINISHED_CANCEL:
            return "CANCEL";
        default:
            return "UNKNOWN";
    }
}

void UniversalAutomationCurrentTestStepData::Init(const ACL_CurrentTestStepData& native_data)
{
    name_ = String(native_data.name);
    description_ = String(native_data.description);
    hook_data_.instantiate();
    hook_data_->Init(native_data.hook_data);
    status_ = static_cast<TestStepStatusCategory>(native_data.status);
}

String UniversalAutomationCurrentTestStepData::GetName() const
{
    return name_;
}

String UniversalAutomationCurrentTestStepData::GetDescription() const
{
    return description_;
}

Ref<UniversalAutomationHookData> UniversalAutomationCurrentTestStepData::GetHookData() const
{
    return hook_data_;
}

TestStepStatusCategory UniversalAutomationCurrentTestStepData::GetStatus() const
{
    return status_;
}

void UniversalAutomationCurrentTestStepData::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("get_name"), &UniversalAutomationCurrentTestStepData::GetName);
    ClassDB::bind_method(D_METHOD("get_description"), &UniversalAutomationCurrentTestStepData::GetDescription);
    ClassDB::bind_method(D_METHOD("get_hook_data"), &UniversalAutomationCurrentTestStepData::GetHookData);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "hook_data", PROPERTY_HINT_RESOURCE_TYPE, "UniversalAutomationHookData"), "", "get_hook_data");
    ClassDB::bind_method(D_METHOD("get_status"), &UniversalAutomationCurrentTestStepData::GetStatus);
}

void UniversalAutomationTestStepFinishedData::Init(const ACL_TestStepFinishedData& native_data)
{
    type_ = static_cast<TestStepTypeCategory>(native_data.type);

    Ref<UniversalAutomationHookData> hook;
    hook.instantiate();
    hook->Init(native_data.hook);
    hook_ = hook;

    has_success_ = native_data.has_success;
    comment_ = UA_CHAR_ARRAY_TO_GD_STRING(native_data.comment);
}

TestStepTypeCategory UniversalAutomationTestStepFinishedData::GetType() const
{
    return type_;
}

Ref<UniversalAutomationHookData> UniversalAutomationTestStepFinishedData::GetHook() const
{
    return hook_;
}

bool UniversalAutomationTestStepFinishedData::GetHasSuccess() const
{
    return has_success_;
}

String UniversalAutomationTestStepFinishedData::GetComment() const
{
    return comment_;
}

void UniversalAutomationTestStepFinishedData::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("get_type"), &UniversalAutomationTestStepFinishedData::GetType);
    ClassDB::bind_method(D_METHOD("get_hook"), &UniversalAutomationTestStepFinishedData::GetHook);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "hook", PROPERTY_HINT_RESOURCE_TYPE, "UniversalAutomationHookData"), "", "get_hook");
    ClassDB::bind_method(D_METHOD("get_has_success"), &UniversalAutomationTestStepFinishedData::GetHasSuccess);
    ClassDB::bind_method(D_METHOD("get_comment"), &UniversalAutomationTestStepFinishedData::GetComment);

    BIND_ENUM_CONSTANT(GD_STEP_TYPE_ACTION);
    BIND_ENUM_CONSTANT(GD_STEP_TYPE_ASSERTION);
    BIND_ENUM_CONSTANT(GD_STEP_TYPE_DELAY);
}

void UniversalAutomationTimelineStatus::Init(const ACL_TimelineStatus& native_status)
{
    state_ = static_cast<TimelineStateCategory>(native_status.state);

    Ref<UniversalAutomationTimelineInfo> timeline_info;
    timeline_info.instantiate();
    timeline_info->Init(native_status.timeline_info);
    timeline_info_ = timeline_info;

    total_steps_ = native_status.total_steps;
    completed_steps_ = native_status.completed_steps;
    running_time_ = native_status.running_time;
    estimated_time_worst_case_seconds_ = native_status.estimated_time_worst_case_seconds;
    estimated_time_best_case_seconds_ = native_status.estimated_time_best_case_seconds;

    Ref<UniversalAutomationCurrentTestStepData> step_data;
    step_data.instantiate();
    step_data->Init(native_status.current_test_step);
    current_test_step_ = step_data;
}

TimelineStateCategory UniversalAutomationTimelineStatus::GetState() const
{
    return state_;
}

Ref<UniversalAutomationTimelineInfo> UniversalAutomationTimelineStatus::GetTimelineInfo() const
{
    return timeline_info_;
}

int UniversalAutomationTimelineStatus::GetTotalSteps() const
{
    return total_steps_;
}

int UniversalAutomationTimelineStatus::GetCompletedSteps() const
{
    return completed_steps_;
}

float UniversalAutomationTimelineStatus::GetRunningTime() const
{
    return running_time_;
}

float UniversalAutomationTimelineStatus::GetEstimatedTimeWorstCaseSeconds() const
{
    return estimated_time_worst_case_seconds_;
}

float UniversalAutomationTimelineStatus::GetEstimatedTimeBestCaseSeconds() const
{
    return estimated_time_best_case_seconds_;
}

Ref<UniversalAutomationCurrentTestStepData> UniversalAutomationTimelineStatus::GetCurrentTestStep() const
{
    return current_test_step_;
}

void UniversalAutomationTimelineStatus::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("get_state"), &UniversalAutomationTimelineStatus::GetState);
    ClassDB::bind_method(D_METHOD("get_timeline_info"), &UniversalAutomationTimelineStatus::GetTimelineInfo);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "timeline_info", PROPERTY_HINT_RESOURCE_TYPE, "UniversalAutomationTimelineInfo"), "", "get_timeline_info");
    ClassDB::bind_method(D_METHOD("get_total_steps"), &UniversalAutomationTimelineStatus::GetTotalSteps);
    ClassDB::bind_method(D_METHOD("get_completed_steps"), &UniversalAutomationTimelineStatus::GetCompletedSteps);
    ClassDB::bind_method(D_METHOD("get_running_time"), &UniversalAutomationTimelineStatus::GetRunningTime);
    ClassDB::bind_method(D_METHOD("get_estimated_time_worst_case_seconds"), &UniversalAutomationTimelineStatus::GetEstimatedTimeWorstCaseSeconds);
    ClassDB::bind_method(D_METHOD("get_estimated_time_best_case_seconds"), &UniversalAutomationTimelineStatus::GetEstimatedTimeBestCaseSeconds);
    ClassDB::bind_method(D_METHOD("get_current_test_step"), &UniversalAutomationTimelineStatus::GetCurrentTestStep);
}

void UniversalAutomationOutputInfo::Init(const ACL_OutputInfo& native_output_info)
{
    /* Initializes internal state from native ACL output info structure. */
    valid_output_path_ = native_output_info.valid_output_path;
    output_path_ = UA_CHAR_ARRAY_TO_GD_STRING(native_output_info.output_path);
}

void UniversalAutomationOutputInfo::SetValidOutputPath(bool valid)
{
    valid_output_path_ = valid;
}

bool UniversalAutomationOutputInfo::GetValidOutputPath() const
{
    return valid_output_path_;
}

void UniversalAutomationOutputInfo::SetOutputPath(const String& path)
{
    output_path_ = path;
}

String UniversalAutomationOutputInfo::GetOutputPath() const
{
    return output_path_;
}
