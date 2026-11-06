/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "CoreMinimal.h"
#include "automation_core_library.h"
#include "UniversalAutomationStructs.generated.h"

/**
 * Enum representing the current execution state of the active timeline.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationTimelineState : uint8
{
    IDLE    UMETA(DisplayName = "Idle",    Tooltip = "No timeline is currently loaded or running."),
    RUNNING UMETA(DisplayName = "Running", Tooltip = "A timeline is actively executing."),
    PAUSED  UMETA(DisplayName = "Paused",  Tooltip = "A timeline is loaded but execution is paused.")
};

/**
 * Enum representing the reason the timeline finished.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationTimelineFinishedReason : uint8
{
    SUCCESS UMETA(DisplayName = "Success", Tooltip = "Timeline finished due to successful execution."),
    ABORT   UMETA(DisplayName = "Abort",   Tooltip = "Timeline finished due to abort on failed execution."),
    CANCEL  UMETA(DisplayName = "Cancel",  Tooltip = "Timeline finished due to user-initiated cancel.")
};

/**
 * Converts a native ACL_ETimelineFinishedReason to EUniversalAutomationTimelineFinishedReason.
 * @param Reason     Native timeline finished reason value.
 * @return Corresponding Unreal enum value.
 */
EUniversalAutomationTimelineFinishedReason ConvertFromNativeTimelineFinishedReason(ACL_TimelineFinishedReason Reason);

/**
 * Enum representing the result of Action.
 * It indicates whether the call completed execution correctly, regardless of test criteria.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationExecutionResultCategory : uint8
{
    PENDING                         UMETA(DisplayName = "Pending", Tooltip = "The step is pending execution."),
    EXECUTED                        UMETA(DisplayName = "Executed", Tooltip = "The step was executed correctly."),
    FAILURE_GENERIC                 UMETA(DisplayName = "Failure Generic", Tooltip = "The step failed for unspecified reasons."),
    FAILURE_PARSE_ARGUMENTS         UMETA(DisplayName = "Failure Parse Arguments", Tooltip = "The step failed to execute because one or more arguments are incorrectly formatted."),
    FAILURE_INVALID_ARGUMENTS       UMETA(DisplayName = "Failure Invalid Arguments", Tooltip = "The step failed to execute because one or more of the arguments does not satisfy the test criteria."),
    FAILURE_CONDITIONS_NOT_MET      UMETA(DisplayName = "Failure Conditions Not Met", Tooltip = "The application cannot perform the requested action at this time. One or more conditions required to perform this step was not met. The step was not executed."),
    ERROR                           UMETA(DisplayName = "Error", Tooltip = "The step failed to execute due to an unhandled exception.")
};

/**
 * Enum representing the result of Assertion.
 * It indicates whether the application meets the specified test criteria.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationAssertionResultCategory : uint8
{
    PASSED                          UMETA(DisplayName = "Passed", Tooltip = "The application meets the specified test criteria."),
    FAILED                          UMETA(DisplayName = "Failed", Tooltip = "The application does not meet the specified test criteria."),
    ERROR                           UMETA(DisplayName = "Error", Tooltip = "The evaluation could not be carried out.")
};

/**
 * Struct to store the result data of a Universal Automation action.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationActionResultData
{
    GENERATED_BODY()

    /**
     * Category enum of the Universal Automation execution result.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    EUniversalAutomationExecutionResultCategory ExecutionResultCategory;

    /**
     * Comments related to the Universal Automation Action result. It will be written in test report.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString Comments;

    ACL_ActionResult ToNativeActionResultData() const;
};

/**
 * Struct to store the result data of a Universal Automation Assertion.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationAssertionResultData
{
    GENERATED_BODY()

    /**
     * Category enum of the Universal Automation execution result.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    EUniversalAutomationExecutionResultCategory ExecutionResultCategory;

    /**
     * Category enum of the Universal Automation Assertion result.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    EUniversalAutomationAssertionResultCategory AssertionResultCategory;

    /**
     * Comments related to the Universal Automation Assertion result. It will be written in test report.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString Comments;

    ACL_AssertionResult ToNativeAssertResultData() const;
};

/**
 * Struct that defines a unique key for identifying a Universal Automation hook.
 * Combines controller and type to form a unique identifier for automation steps.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationHookKey
{
    GENERATED_BODY()

    /**
     * Controller associated with the hook.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Controller;

    /**
     * Type of the hook
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Type;

    /**
     * Equality operator to compare two hook keys.
     * @param Other     Hook key to compare with.
     * @return True if both controller and type match.
     */
    bool operator==(const FUniversalAutomationHookKey& Other) const
    {
        return Controller.Equals(Other.Controller) && Type.Equals(Other.Type);
    }

    /**
     * Hash function for the hook key.
     * Combines controller and type into a single hash value.
     * @param Other     Hook key to hash.
     * @return Hash value for the hook key.
     */
    friend uint32 GetTypeHash(const FUniversalAutomationHookKey& Other)
    {
        return GetTypeHash(FName(Other.Controller + Other.Type));
    }
};

/**
 * Struct that stores the data associated with a Universal Automation hook.
 * Used to pass arguments and identify the hook during automated testing.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationHookData
{
    GENERATED_BODY()

    /**
     * Unique key identifying the hook by controller and type.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FUniversalAutomationHookKey HookKey;

    /**
     * Arguments parsed into a key-value map, populated automatically on construction.
     */
    UPROPERTY(BlueprintReadOnly)
    TMap<FString, FString> Arguments;

    /**
     * Default constructor.
     */
    FUniversalAutomationHookData() = default;

    /**
     * Constructs hook data from native ACL_HookData.
     * @param nativeHookData     Native hook data to convert.
     */
    FUniversalAutomationHookData(const ACL_HookData& nativeHookData);

    /**
     * Optional user-defined label from the timeline JSON sequence item.
     */
    UPROPERTY(BlueprintReadOnly, Category = "Universal Automation")
    FString Label;

     /**
     * Converts this struct to native ACL_HookData format.
     * @return Native ACL_HookData representation.
     */
    ACL_HookData ToNativeHookData() const;
};

/**
 * Struct holding metadata for a single timeline entry.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationTimelineInfo
{
    GENERATED_BODY()

    /**
     * Filename including extension. Pass this value directly to StartTimeline.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString FileName;

    /**
     * Human-readable name from the timeline JSON metadata.name field.
     * Empty string if the field is absent.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString Name;

    /**
     * Description from the timeline JSON metadata.description field.
     * Empty string if the field is absent.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString Description;

    /**
     * Estimated duration from the timeline JSON metadata.estimatedTime field.
     * Empty string if the field is absent.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString EstimatedTime;

    /**
     * Default constructor.
     */
    FUniversalAutomationTimelineInfo() = default;

    /** Constructs timeline info from native ACL_TimelineInfo. */
    FUniversalAutomationTimelineInfo(const ACL_TimelineInfo& nativeTimelineInfo);
};

/**
 * Converts a native ACL_ETimelineState to EUniversalAutomationTimelineState.
 * @param State     Native timeline state value.
 * @return Corresponding Unreal enum value.
 */
EUniversalAutomationTimelineState ConvertFromNativeTimelineState(ACL_TimelineState State);

/**
 * Enum representing the execution status of the currently active test step.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationTestStepStatus : uint8
{
    WAITING   UMETA(DisplayName = "Waiting",   Tooltip = "Step is waiting to be executed (delegate not yet called)."),
    EXECUTING UMETA(DisplayName = "Executing", Tooltip = "Step is actively executing (assertion is being checked over time)."),
    DELAYING  UMETA(DisplayName = "Delaying",  Tooltip = "Step has finished executing and is in its post-execution delay."),
    COMPLETED UMETA(DisplayName = "Completed", Tooltip = "Step has fully completed."),
    TIMEOUT   UMETA(DisplayName = "Timeout",   Tooltip = "Step timed out before completing.")
};

    /**
     * Struct holding data for the currently active test step.
     */
    USTRUCT(BlueprintType)
    struct FUniversalAutomationCurrentTestStepData
    {
        GENERATED_BODY()

        /**
         * Step alias — the action or assertion name as defined in the dictionary.
         */
        UPROPERTY(BlueprintReadOnly, EditAnywhere)
        FString Name;

        /**
         * Human-readable description of the step from the dictionary.
         */
        UPROPERTY(BlueprintReadOnly, EditAnywhere)
        FString Description;

        /**
         * Hook data for this step, containing the hook key (controller/type),
         * pre-parsed arguments, and the optional user-defined label.
         */
        UPROPERTY(BlueprintReadOnly, EditAnywhere)
        FUniversalAutomationHookData HookData;

        /**
         * Current execution status of the step.
         */
        UPROPERTY(BlueprintReadOnly, EditAnywhere)
        EUniversalAutomationTestStepStatus Status = EUniversalAutomationTestStepStatus::WAITING;

        /**
         * Default constructor.
         */
        FUniversalAutomationCurrentTestStepData() = default;

        /**
         * Constructs step data from native ACL_CurrentTestStepData.
         * @param nativeData     Native step data to convert.
         */
        FUniversalAutomationCurrentTestStepData(const ACL_CurrentTestStepData& nativeData);
    };

/**
 * Converts a native ACL_ETestStepStatus to EUniversalAutomationTestStepStatus.
 * @param Status     Native test step status value.
 * @return Corresponding Unreal enum value.
 */
EUniversalAutomationTestStepStatus ConvertFromNativeTestStepStatus(ACL_TestStepStatus Status);

/**
 * Enum representing the type of a test step (action, assertion, or delay).
 */
UENUM(BlueprintType)
enum class EUniversalAutomationTestStepType : uint8
{
    ACTION    UMETA(DisplayName = "Action",    Tooltip = "Step is an action."),
    ASSERTION UMETA(DisplayName = "Assertion", Tooltip = "Step is an assertion."),
    DELAY     UMETA(DisplayName = "Delay",     Tooltip = "Step is a delay.")
};

/**
 * Converts a native ACL_ETestStepType to EUniversalAutomationTestStepType.
 * @param Type     Native test step type value.
 * @return Corresponding Unreal enum value.
 */
EUniversalAutomationTestStepType ConvertFromNativeTestStepType(ACL_TestStepType Type);

/**
 * Struct holding data for a test step that has finished execution.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationTestStepFinishedData
{
    GENERATED_BODY()

    /**
     * Type of the test step that finished (Action, Assertion, or Delay).
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    EUniversalAutomationTestStepType Type = EUniversalAutomationTestStepType::ACTION;

    /**
     * Hook data for this step, containing the hook key (controller/type),
     * pre-parsed arguments, and the optional user-defined label.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FUniversalAutomationHookData Hook;

    /**
     * Flag indicating whether the test step finished successfully.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    bool bHasSuccess = false;

    /**
     * Comment regarding the test step result.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FString Comment;

    /**
     * Default constructor.
     */
    FUniversalAutomationTestStepFinishedData() = default;

    /**
     * Constructs test step finished data from native ACL_TestStepFinishedData.
     * @param nativeData     Native test step finished data to convert.
     */
    FUniversalAutomationTestStepFinishedData(const ACL_TestStepFinishedData& nativeData);
};

/**
 * Struct holding a complete snapshot of the active timeline execution status.
 * All numeric fields are zero and CurrentTestStep is default when State == IDLE.
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationTimelineStatus
{
    GENERATED_BODY()

    /**
     * Current execution state of the timeline.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    EUniversalAutomationTimelineState State = EUniversalAutomationTimelineState::IDLE;

    /**
     * Metadata for the currently active timeline (filename, name, description, estimated time).
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FUniversalAutomationTimelineInfo TimelineInfo;

    /**
     * Total number of test steps in the timeline (actions + assertions + delays).
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    int32 TotalSteps = 0;

    /**
     * Number of timeline steps completed. Capped at TotalSteps. Priority-queue steps excluded.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    int32 CompletedSteps = 0;

    /**
     * Elapsed execution time in seconds since the timeline started. Frozen while paused.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float RunningTime = 0.f;

    /**
     * Worst-case estimated total execution time in seconds, computed at parse time.
     * Per step: (timeout + duration + delay) / 1000.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float EstimatedTimeWorstCaseSeconds = 0.f;

    /**
     * Best-case estimated total execution time in seconds, computed at parse time.
     * Per step: ((forceTimeout ? timeout : 0) + duration + delay) / 1000.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float EstimatedTimeBestCaseSeconds = 0.f;

    /**
     * Data for the currently executing test step.
     */
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FUniversalAutomationCurrentTestStepData CurrentTestStep;

    /**
     * Default constructor.
     */
    FUniversalAutomationTimelineStatus() = default;

    /**
     * Constructs timeline status from native ACL_TimelineStatus.
     * @param nativeStatus     Native timeline status to convert.
     */
    FUniversalAutomationTimelineStatus(const ACL_TimelineStatus& nativeStatus);
};

/**
 * Struct representing current automation output information
 */
USTRUCT(BlueprintType)
struct FUniversalAutomationOutputInfo
{
    GENERATED_BODY()

    /**
     * Flag indicating if could obtain valid output path.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    bool bValidOutputPath;

    /**
     * Path where reports are saved.
     * This path can be used by integrating applications to save additional files alongside the automation reports.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString OutputPath;

    /**
     * Default constructor.
     */
    FUniversalAutomationOutputInfo() = default;

    /**
     * Constructs output info from native ACL_OutputInfo.
     * @param nativeOutputInfo     Native output info to convert.
     */
    FUniversalAutomationOutputInfo(const ACL_OutputInfo& nativeOutputInfo);
};
