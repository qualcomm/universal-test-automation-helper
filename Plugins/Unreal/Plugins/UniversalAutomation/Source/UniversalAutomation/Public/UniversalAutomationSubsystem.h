/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "CoreMinimal.h"
#include "automation_core_library.h"
#include "UniversalAutomationStructs.h"
#include "Subsystems/EngineSubsystem.h"
#include "UniversalAutomationSubsystem.generated.h"

class UUniversalAutomationTestController;
struct FUniversalAutomationAssertionResultData;
struct FUniversalAutomationActionResultData;
struct FUniversalAutomationHookData;
/**
 * Delegate for when an automated test sequence starts.
 * @param SequenceName      Name of the sequence.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUniversalAutomationSequenceStart, const FString&, SequenceName);

/**
 * Delegate for when an automated test sequence finishes.
 * @param SequenceName      Name of the sequence.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUniversalAutomationSequenceFinish, const FString&, SequenceName);

/**
 * Delegate for when an automated test starts.
 * @param TimelineName       Name of the timeline.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUniversalAutomationTimelineStart, const FString&, TimelineName);

/**
 * Delegate for when an automated test finishes.
 * @param TimelineName      Name of the timeline.
 * @param FinishedReason    Reason the timeline finished.
 * @param Comment           Optional comment describing the finish cause.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnUniversalAutomationTimelineFinish, const FString&, TimelineName, EUniversalAutomationTimelineFinishedReason, FinishedReason, const FString&, Comment);

/**
 * Delegate for when a test step (action, assertion, or delay) has finished.
 * @param TestStepFinishedData     Data describing the finished test step.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUniversalAutomationTestStepFinished, const FUniversalAutomationTestStepFinishedData&, TestStepFinishedData);

/**
 * Delegate for playing a test step action.
 * @param testStepData    Data for the test step.
 * @return Optional result data of the test action.
 */
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(FUniversalAutomationActionResultData, FOnUniversalAutomationPlayAction, const FUniversalAutomationHookData&, hookData);

/**
 * Delegate for checking a test step assertion.
 * @param testStepData    Data for the test step.
 * @return Optional result data of the test assertion.
 */
DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(FUniversalAutomationAssertionResultData, FOnUniversalAutomationCheckAssert, const FUniversalAutomationHookData&, hookData);

/**
 * Subsystem for managing universal automation.
 * This class integrates with the Unreal Engine subsystem and tickable game object functionalities.
 */
UCLASS()
class UNIVERSALAUTOMATION_API UUniversalAutomationSubsystem : public UEngineSubsystem, public FTickableGameObject
{
    GENERATED_BODY()

    /** Tracks whether InitializeAutomationCore() has already been called. */
    bool _bAutomationCoreInitialized = false;

    /**
     * Whether to poll timeline status every Tick().
     */
    bool _bPollTimelineStatus = true;

    /**
     * When true (default), the application will quit automatically when the timeline finishes.
     * Set to false via SetExitWhenFinished() to handle the finish yourself.
     */
    bool _bExitWhenFinished = true;

    /**
     * Cached timeline status, updated every Tick() when _bPollTimelineStatus is true.
     */
    TOptional<FUniversalAutomationTimelineStatus> _CachedTimelineStatus;

    /**
     * Timer handle for performance metrics updates.
     */
    UPROPERTY()
    FTimerHandle _PerformanceMetricsTimerHandle;

    /**
     * Map storing delegates to be executed when a play action is triggered.
     */
    UPROPERTY()
    TMap<FUniversalAutomationHookKey, FOnUniversalAutomationPlayAction> _PlayActionDelegateMap;

    /**
     * Map storing delegates to be executed when an assert check is triggered.
     */
    UPROPERTY()
    TMap<FUniversalAutomationHookKey, FOnUniversalAutomationCheckAssert> _CheckAssertDelegateMap;

    /**
     * Get the statistical ID for this tickable object.
     * @return The statistical ID.
     */
    virtual TStatId GetStatId() const override;

    /**
     * Determines whether this object is eligible to be ticked.
     * @return True if the object can be ticked, false otherwise.
     */
    virtual bool IsTickable() const override;

    /**
     * Specifies the tick type for this object.
     * @return The tickable tick type.
     */
    virtual ETickableTickType GetTickableTickType() const override;

    /**
     * Indicates whether this object is allowed to tick.
     * @return True if ticking is allowed, false otherwise.
     */
    virtual bool IsAllowedToTick() const override;

    /**
     * Determines whether this object should continue ticking when the game is paused.
     * @return True if the object ticks while paused, false otherwise.
     */
    virtual bool IsTickableWhenPaused() const override;

    /**
     * Tick function called every frame.
     * @param deltaTime    Time elapsed since the last frame.
     */
    virtual void Tick(float deltaTime) override;

    /**
     * Initialize the subsystem.
     * @param collection    Collection of subsystems.
     */
    virtual void Initialize(FSubsystemCollectionBase& collection) override;

    /**
     * Static function called when a timeline starts.
     * @param timelineName    Name of the started timeline.
     */
    static void OnStartedTimeline(const char* timelineName);

    /**
     * Static function called when a timeline finishes.
     * @param timelineName    Name of the finished timeline.
     * @param data            Data describing the reason and comment for the finish.
     */
    static void OnFinishedTimeline(const char* timelineName, ACL_TimelineFinishedData data);

    /**
     * Static function called when a sequence starts.
     * @param timelineName    Name of the started sequence.
     */
    static void OnStartedSequence(const char* sequenceName);

    /**
     * Static function called when a sequence finish.
     * @param timelineName    Name of the finished sequence.
     */
    static void OnFinishedSequence(const char* sequenceName);

    /**
     * Static function called when a test step (action, assertion, or delay) has finished.
     * @param testStepFinishedData    Data describing the finished test step.
     */
    static void OnTestStepFinished(ACL_TestStepFinishedData testStepFinishedData);

    /**
     * Native callback registered for the empty ("", "") hook key, acting as a catch-all handler
     * that looks up and forwards to the correct game-side delegate in _PlayActionDelegateMap.
     * @param hookData    Info of hook that will be played.
     */
    static ACL_ActionResult OnPlayAction_Generic(ACL_HookData hookData);

    /**
     * Native callback registered for the empty ("", "") hook key, acting as a catch-all handler
     * that looks up and forwards to the correct game-side delegate in _CheckAssertDelegateMap.
     * @param hookData    Info of hook that will be checked.
     */
    static ACL_AssertionResult OnCheckAssert_Generic(ACL_HookData hookData);

    /**
     * Initialize the automation core.
     * Idempotent — safe to call from multiple sites; only executes once.
     */
    UFUNCTION()
	bool InitializeAutomationCore();

    /**
     * Reads the current frame's performance metrics subsystem and submits them to the automation
     * core. Invoked periodically by the timer started in StartPerformanceReport().
     */
    UFUNCTION()
    void UpdatePerformanceData();

    /**
     * Start the performance report.
     */
    UFUNCTION()
    void StartPerformanceReport();

    /**
     * Finish the performance report.
     */
    UFUNCTION()
    void FinishPerformanceReport();
    
    /**
     * Retrieves the command line automated test file.
     * @return Optional containing the file name if found.
     */
    TOptional<FString> GetCommandLineAutomationTestFile() const;

    /**
     * Clear data and timers before shutdown.
     */
    virtual void BeginDestroy() override;

public:
    /**
     * Returns whether the MANAGE_EXTERNAL_STORAGE permission is granted.
     * Always returns true on non-Android platforms.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    bool IsManageExternalStoragePermissionGranted() const;

    /**
     * Launches the system settings screen to let the user grant MANAGE_EXTERNAL_STORAGE.
     * Returns false if the permission is already granted or on non-Android platforms.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    bool LaunchIntentManageExternalStoragePermission();

    /**
     * Start a timeline.
     * @param timelineFilename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
     * @note Use GetAvailableTimelines() to retrieve the list of valid filenames.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    void StartTimeline(const FString& timelineFilename);

    /**
     * Delegate for automated test actions.
     */
    UPROPERTY(BlueprintAssignable , Category = "Universal Automation Subsystem | Delegates")
    FOnUniversalAutomationSequenceStart OnUniversalAutomationSequenceStart;

    /**
     * Delegate for automated test actions.
     */
    UPROPERTY(BlueprintAssignable , Category = "Universal Automation Subsystem | Delegates")
    FOnUniversalAutomationSequenceFinish OnUniversalAutomationSequenceFinish;

    /**
     * Delegate for automated test actions.
     */
    UPROPERTY(BlueprintAssignable , Category = "Universal Automation Subsystem | Delegates")
    FOnUniversalAutomationTimelineStart OnUniversalAutomationTimelineAutomationStart;

    /**
     * Delegate broadcast when the timeline finishes, providing the name, reason and comment.
     */
    UPROPERTY(BlueprintAssignable , Category = "Universal Automation Subsystem | Delegates")
    FOnUniversalAutomationTimelineFinish OnUniversalAutomationTimelineAutomationFinish;

    /**
     * Delegate broadcast when a test step (action, assertion, or delay) has finished execution.
     */
    UPROPERTY(BlueprintAssignable , Category = "Universal Automation Subsystem | Delegates")
    FOnUniversalAutomationTestStepFinished OnUniversalAutomationTestStepFinished;

    /**
     * Registers a delegate to be executed when a play action is triggered for the specified hook key.
     * @param hookKey        Unique identifier for the automation hook.
     * @param onPlayAction   Delegate to be executed when the play action occurs.
     * @return True if the delegate was successfully registered, false otherwise.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem | Delegates")
    bool RegisterOnPlayAction(const FUniversalAutomationHookKey& hookKey, FOnUniversalAutomationPlayAction onPlayAction);

    /**
     * Registers a delegate to be executed when an assert check is triggered for the specified hook key.
     * @param hookKey          Unique identifier for the automation hook.
     * @param onCheckAssert    Delegate to be executed when the assert check occurs.
     * @return True if the delegate was successfully registered, false otherwise.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem | Delegates")
    bool RegisterOnCheckAssert(const FUniversalAutomationHookKey& hookKey, FOnUniversalAutomationCheckAssert onCheckAssert);

    /**
     * Gets the current output information where reports are being saved.
     * This path can be used by integrating applications to save additional files
     * alongside the automation reports. Works for both timeline reports and command-line reports.
     * @return Output information containing active status and output path.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    FUniversalAutomationOutputInfo GetCurrentOutputInfo();

    /**
     * Gets the list of available timelines from the configured timeline repository.
     * @return Array of timeline info entries for each valid timeline found.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    TArray<FUniversalAutomationTimelineInfo> GetAvailableTimelines();

    /**
     * Pauses the active timeline execution.
     * @return True if successfully paused, false if no timeline is running or already paused.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    bool PauseTimeline();

    /**
     * Resumes a previously paused timeline execution.
     * @return True if successfully resumed, false if no timeline is running or not paused.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    bool ResumeTimeline();

    /**
     * Cancels the active timeline execution.
     * Fires OnUniversalAutomationTimelineAutomationFinish with Cancel reason.
     * @return True if a timeline was cancelled, false if no timeline was in progress.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    bool CancelTimeline();

    /**
     * Gets the current timeline execution status.
     * When poll_timeline_status is true in project settings, returns the value cached during
     * the last Tick() at no extra native-call cost.
     * When polling is disabled, calls ACL_GetTimelineStatus() directly.
     * @return FUniversalAutomationTimelineStatus snapshot of the current execution state.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    FUniversalAutomationTimelineStatus GetTimelineStatus();

    /**
     * Sets whether the application should quit automatically when the timeline finishes.
     * Defaults to the value configured in project settings (bExitWhenFinished).
     * @param bValue    true to quit when finished (default); false to suppress the quit.
     */
    UFUNCTION(BlueprintCallable, Category = "Universal Automation Subsystem")
    void SetExitWhenFinished(bool bValue);
};
