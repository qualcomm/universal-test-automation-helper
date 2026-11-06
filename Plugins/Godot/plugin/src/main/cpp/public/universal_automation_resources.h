/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <automation_core_library.h>
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/templates/hash_map.hpp>

/**
 * Enum representing the result of an action execution.
 */
enum ExecutionResultCategory
{
    GD_EXEC_PENDING,
    GD_EXEC_EXECUTED,
    GD_EXEC_FAILURE_GENERIC,
    GD_EXEC_FAILURE_PARSE_ARGUMENTS,
    GD_EXEC_FAILURE_INVALID_ARGUMENTS,
    GD_EXEC_FAILURE_CONDITIONS_NOT_MET,
    GD_EXEC_ERROR
};

/**
 * Enum representing the result of an assertion check.
 */
enum AssertionResultCategory
{
    GD_ASSERT_PASSED,
    GD_ASSERT_FAILED,
    GD_ASSERT_ERROR
};

/**
 * Enum representing the current execution state of the active timeline.
 */
enum TimelineStateCategory
{
    GD_TIMELINE_IDLE = 0,    /**< No timeline is currently loaded or running. */
    GD_TIMELINE_RUNNING = 1, /**< A timeline is actively executing. */
    GD_TIMELINE_PAUSED = 2   /**< A timeline is loaded but execution is paused. */
};

/**
 * Converts a TimelineStateCategory enum value to its Godot String name.
 * @param state     Timeline state value to convert.
 * @return String representation (e.g. "IDLE", "RUNNING", "PAUSED").
 */
godot::String TimelineStateCategoryToString(TimelineStateCategory state);

/**
 * Enum representing the execution status of the currently active test step.
 */
enum TestStepStatusCategory
{
    GD_STEP_WAITING = 0,   /**< Step is waiting to be executed. */
    GD_STEP_EXECUTING = 1, /**< Step is actively executing. */
    GD_STEP_DELAYING = 2,  /**< Step has finished executing and is in its post-execution delay. */
    GD_STEP_COMPLETED = 3, /**< Step has fully completed. */
    GD_STEP_TIMEOUT = 4    /**< Step timed out before completing. */
};

/**
 * Converts a TestStepStatusCategory enum value to its Godot String name.
 * @param status    Test step status value to convert.
 * @return String representation (e.g. "WAITING", "EXECUTING", "COMPLETED").
 */
godot::String TestStepStatusCategoryToString(TestStepStatusCategory status);

/**
 * Enum representing the type of a test step.
 */
enum TestStepTypeCategory
{
    GD_STEP_TYPE_ACTION = 0,    /**< Step is an action. */
    GD_STEP_TYPE_ASSERTION = 1, /**< Step is an assertion. */
    GD_STEP_TYPE_DELAY = 2      /**< Step is a delay. */
};

/**
 * Converts a TestStepTypeCategory enum value to its Godot String name.
 * @param type    Test step type value to convert.
 * @return String representation (e.g. "ACTION", "ASSERTION", "DELAY").
 */
godot::String TestStepTypeCategoryToString(TestStepTypeCategory type);

/**
 * Enum representing the reason the automation system triggered a shutdown.
 */
enum TimelineFinishedReasonCategory
{
    GD_TIMELINE_FINISHED_SUCCESS = 0, /**< Timeline finished due to successful execution. */
    GD_TIMELINE_FINISHED_ABORT = 1,   /**< Timeline finished due to abort on failed execution. */
    GD_TIMELINE_FINISHED_CANCEL = 2   /**< Timeline finished due to user-initiated cancel. */
};

/**
 * Converts a TimelineFinishedReasonCategory enum value to its Godot String name.
 * @param reason    Timeline finished reason value to convert.
 * @return String representation (e.g. "SUCCESS", "ABORT", "CANCEL").
 */
godot::String TimelineFinishedReasonCategoryToString(TimelineFinishedReasonCategory reason);

VARIANT_ENUM_CAST(ExecutionResultCategory);
VARIANT_ENUM_CAST(AssertionResultCategory);
VARIANT_ENUM_CAST(TimelineStateCategory);
VARIANT_ENUM_CAST(TestStepStatusCategory);
VARIANT_ENUM_CAST(TimelineFinishedReasonCategory);
VARIANT_ENUM_CAST(TestStepTypeCategory);

namespace godot
{
    /**
     * Resource class that stores the result of an automation action.
     * Includes execution result category and optional comments.
     */
    class UniversalAutomationActionResultData : public Resource
    {
        GDCLASS(UniversalAutomationActionResultData, Resource);

    private:
        /**
         * Category describing the result of the action execution.
         */
        ExecutionResultCategory execution_result_category_ = GD_EXEC_PENDING;

        /**
         * Optional comments describing the result or context.
         */
        String comments_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Sets the execution result category.
         * @param category    Result category to assign.
         */
        void SetExecutionResultCategory(ExecutionResultCategory category);

        /**
         * Gets the execution result category.
         * @return Current result category.
         */
        ExecutionResultCategory GetExecutionResultCategory() const;

        /**
         * Sets the comments for the result.
         * @param comments    Text describing the result.
         */
        void SetComments(const String& comments);

        /**
         * Gets the comments for the result.
         * @return Text describing the result.
         */
        String GetComments() const;

        /**
         * Converts this object to a native ACL action result structure.
         * @return Native ACL_ActionResult representation.
         */
        ACL_ActionResult ToNativeActionResultData() const;
    };

    /**
     * Resource class that stores the result of an automation assertion.
     * Includes both execution and assertion result categories and optional comments.
     */
    class UniversalAutomationAssertionResultData : public Resource
    {
        GDCLASS(UniversalAutomationAssertionResultData, Resource);

    private:
        /**
         * Category describing the result of the assertion execution.
         */
        ExecutionResultCategory execution_result_category_ = GD_EXEC_PENDING;

        /**
         * Category describing the result of the assertion check.
         */
        AssertionResultCategory assertion_result_category_ = GD_ASSERT_PASSED;

        /**
         * Optional comments describing the result or context.
         */
        String comments_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Sets the execution result category.
         * @param category    Result category to assign.
         */
        void SetExecutionResultCategory(ExecutionResultCategory category);

        /**
         * Gets the execution result category.
         * @return Current result category.
         */
        ExecutionResultCategory GetExecutionResultCategory() const;

        /**
         * Sets the assertion result category.
         * @param category    Assertion result category to assign.
         */
        void SetAssertionResultCategory(AssertionResultCategory category);

        /**
         * Gets the assertion result category.
         * @return Current assertion result category.
         */
        AssertionResultCategory GetAssertionResultCategory() const;

        /**
         * Sets the comments for the result.
         * @param comments    Text describing the result.
         */
        void SetComments(const String& comments);

        /**
         * Gets the comments for the result.
         * @return Text describing the result.
         */
        String GetComments() const;

        /**
         * Converts this object to a native ACL assertion result structure.
         * @return Native ACL_AssertionResult representation.
         */
        ACL_AssertionResult ToNativeAssertionResultData() const;
    };

    /**
     * Resource class representing a unique key for identifying automation hooks.
     * Composed of a controller and type string.
     */
    class UniversalAutomationHookKey : public Resource
    {
        GDCLASS(UniversalAutomationHookKey, Resource);

    private:
        /**
         * Name of the controller.
         */
        String controller_;

        /**
         * Type of the hook.
         */
        String type_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Sets the controller name.
         * @param controller    Name of the controller.
         */
        void SetController(const String& controller);

        /**
         * Gets the controller name.
         * @return Name of the controller.
         */
        String GetController() const;

        /**
         * Sets the hook type.
         * @param type    Type of the hook.
         */
        void SetType(const String& type);

        /**
         * Gets the hook type.
         * @return Type of the hook.
         */
        String GetType() const;

        /**
         * Generates a unique dictionary key combining controller and type.
         * @return Unique string key.
         */
        String GetDictionaryKey() const;
    };

    /**
     * Resource class representing data passed to automation hooks.
     * Includes a hook key and argument string.
     */
    class UniversalAutomationHookData : public Resource
    {
        GDCLASS(UniversalAutomationHookData, Resource);

    private:
        /**
         * Key identifying the hook.
         */
        Ref<UniversalAutomationHookKey> hook_key_;

        /**
         * Arguments parsed into a key-value dictionary, populated automatically by Init().
         */
        Dictionary arguments_;

        /**
         * Optional user-defined label from the timeline JSON sequence item.
         */
        String label_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL hook data structure.
         * @param native_hook_data    Native ACL_HookData to initialize from.
         */
        void Init(const ACL_HookData& native_hook_data);

        /**
         * Sets the hook key.
         * @param key    Reference to the hook key.
         */
        void SetHookKey(const Ref<UniversalAutomationHookKey>& key);

        /**
         * Gets the hook key.
         * @return Reference to the hook key.
         */
        Ref<UniversalAutomationHookKey> GetHookKey() const;

        /**
         * Gets the arguments as a key-value dictionary.
         * @return Dictionary mapping argument keys to their string values.
         */
        Dictionary GetArguments() const;

        /**
         * Gets the optional user-defined label from the timeline JSON sequence item.
         * @return Label string, empty if absent.
         */
        String GetLabel() const;
    };

    /**
     * Resource class holding metadata for a single timeline entry.
     */
    class UniversalAutomationTimelineInfo : public Resource
    {
        GDCLASS(UniversalAutomationTimelineInfo, Resource);

    private:
        /**
         * Filename including extension. Pass this value directly to start_timeline.
         */
        String file_name_;

        /**
         * Human-readable name from the timeline JSON metadata.name field.
         * Empty string if the field is absent.
         */
        String name_;

        /**
         * Description from the timeline JSON metadata.description field.
         * Empty string if the field is absent.
         */
        String description_;

        /**
         * Estimated duration from the timeline JSON metadata.estimatedTime field.
         * Empty string if the field is absent.
         */
        String estimated_time_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL timeline info structure.
         * @param native_timeline_info    Native ACL_TimelineInfo to initialize from.
         */
        void Init(const ACL_TimelineInfo& native_timeline_info);

        /**
         * Gets the filename including extension.
         * @return Filename string.
         */
        String GetFileName() const;

        /**
         * Gets the human-readable name from the timeline metadata.
         * @return Name string, empty if absent.
         */
        String GetName() const;

        /**
         * Gets the description from the timeline metadata.
         * @return Description string, empty if absent.
         */
        String GetDescription() const;

        /**
         * Gets the estimated duration from the timeline metadata.
         * @return EstimatedTime string, empty if absent.
         */
        String GetEstimatedTime() const;
    };

    /**
     * Resource class holding data for the currently active test step.
     */
    class UniversalAutomationCurrentTestStepData : public Resource
    {
        GDCLASS(UniversalAutomationCurrentTestStepData, Resource);

    private:
        String name_;
        String description_;
        Ref<UniversalAutomationHookData> hook_data_;
        TestStepStatusCategory status_ = GD_STEP_WAITING;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL current test step data structure.
         * @param native_data    Native ACL_CurrentTestStepData to initialize from.
         */
        void Init(const ACL_CurrentTestStepData& native_data);

        /**
         * Gets the step alias name as defined in the dictionary.
         * @return Step name string.
         */
        String GetName() const;

        /**
         * Gets the human-readable description of the step.
         * @return Description string, empty for delay steps.
         */
        String GetDescription() const;

        /**
         * Gets the hook data for this step.
         * @return Reference to the hook data resource.
         */
        Ref<UniversalAutomationHookData> GetHookData() const;

        /**
         * Gets the current execution status of the step.
         * @return Current TestStepStatusCategory value.
         */
        TestStepStatusCategory GetStatus() const;
    };

    /**
     * Resource class holding data for a test step that has finished execution.
     */
    class UniversalAutomationTestStepFinishedData : public Resource
    {
        GDCLASS(UniversalAutomationTestStepFinishedData, Resource);

    private:
        TestStepTypeCategory type_ = GD_STEP_TYPE_ACTION;
        Ref<UniversalAutomationHookData> hook_;
        bool has_success_ = false;
        String comment_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL test step finished data structure.
         * @param native_data    Native ACL_TestStepFinishedData to initialize from.
         */
        void Init(const ACL_TestStepFinishedData& native_data);

        /**
         * Gets the type of the finished test step (action, assertion, or delay).
         * @return TestStepTypeCategory value.
         */
        TestStepTypeCategory GetType() const;

        /**
         * Gets the hook data associated with the finished step.
         * @return Reference to the hook data resource.
         */
        Ref<UniversalAutomationHookData> GetHook() const;

        /**
         * Gets whether the test step finished successfully.
         * @return True if the step succeeded, false otherwise.
         */
        bool GetHasSuccess() const;

        /**
         * Gets the comment describing the step result.
         * @return Comment string.
         */
        String GetComment() const;
    };

    /**
     * Resource class holding a complete snapshot of the active timeline execution status.
     */
    class UniversalAutomationTimelineStatus : public Resource
    {
        GDCLASS(UniversalAutomationTimelineStatus, Resource);

    private:
        TimelineStateCategory state_ = GD_TIMELINE_IDLE;
        Ref<UniversalAutomationTimelineInfo> timeline_info_;
        int total_steps_ = 0;
        int completed_steps_ = 0;
        float running_time_ = 0.f;
        float estimated_time_worst_case_seconds_ = 0.f;
        float estimated_time_best_case_seconds_ = 0.f;
        Ref<UniversalAutomationCurrentTestStepData> current_test_step_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL timeline status structure.
         * @param native_status    Native ACL_TimelineStatus to initialize from.
         */
        void Init(const ACL_TimelineStatus& native_status);

        /**
         * Gets the current execution state of the timeline.
         * @return Current TimelineStateCategory value.
         */
        TimelineStateCategory GetState() const;

        /**
         * Gets the metadata for the currently active timeline.
         * @return Reference to the timeline info resource.
         */
        Ref<UniversalAutomationTimelineInfo> GetTimelineInfo() const;

        /**
         * Gets the total number of test steps in the timeline.
         * @return Total step count.
         */
        int GetTotalSteps() const;

        /**
         * Gets the number of completed test steps.
         * @return Completed step count.
         */
        int GetCompletedSteps() const;

        /**
         * Gets the elapsed execution time in seconds since the timeline started.
         * @return Running time in seconds.
         */
        float GetRunningTime() const;

        /**
         * Gets the worst-case estimated total execution time in seconds.
         * @return Worst-case estimated time in seconds.
         */
        float GetEstimatedTimeWorstCaseSeconds() const;

        /**
         * Gets the best-case estimated total execution time in seconds.
         * @return Best-case estimated time in seconds.
         */
        float GetEstimatedTimeBestCaseSeconds() const;

        /**
         * Gets the data for the currently executing test step.
         * @return Reference to the current test step data resource.
         */
        Ref<UniversalAutomationCurrentTestStepData> GetCurrentTestStep() const;
    };

    /**
     * Resource class representing output information, such as where automation reports are being saved.
     */
    class UniversalAutomationOutputInfo : public Resource
    {
        GDCLASS(UniversalAutomationOutputInfo, Resource);

    private:
        /**
         * Flag indicating if could obtain valid output path.
         */
        bool valid_output_path_ = false;

        /**
         * Path where reports are saved.
         */
        String output_path_;

    protected:
        /**
         * Binds methods and properties to Godot's scripting API.
         */
        static void _bind_methods();

    public:
        /**
         * Initializes this object from a native ACL output info structure.
         * @param native_output_info    Native ACL_OutputInfo to initialize from.
         */
        void Init(const ACL_OutputInfo& native_output_info);

        /**
         * Sets the valid output path flag.
         * @param valid    Whether the output path is valid.
         */
        void SetValidOutputPath(bool valid);

        /**
         * Gets the valid output path flag.
         * @return Whether the output path is valid.
         */
        bool GetValidOutputPath() const;

        /**
         * Sets the output path.
         * @param path    Path where reports are saved.
         */
        void SetOutputPath(const String& path);

        /**
         * Gets the output path.
         * @return Path where reports are saved.
         */
        String GetOutputPath() const;
    };
}
