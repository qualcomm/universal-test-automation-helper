/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "UniversalAutomationSubsystem.h"
#include "UniversalAutomation.h"
#include "UniversalAutomationPerfMetricsSubsystem.h"
#include "UniversalAutomationSettings.h"
#include "UniversalAutomationStringConversion.h"
#include "UniversalAutomationStructs.h"
#include "automation_core_library.h"


#if PLATFORM_ANDROID
#include "Android/AndroidApplication.h"
#endif

void UUniversalAutomationSubsystem::Initialize(FSubsystemCollectionBase& collection)
{
    Super::Initialize(collection);
}

void UUniversalAutomationSubsystem::OnStartedTimeline(const char* timelineName)
{
    UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();

    try
    {
        Subsystem->OnUniversalAutomationTimelineAutomationStart.Broadcast(CharArrayToFString(timelineName));
    }
    catch (...)
    {
        UE_LOG(LogUniversalAutomation, Error, TEXT("[UUniversalAutomationSubsystem::OnStartedTimeline] Unhandled exception in user code."));
    }
}

void UUniversalAutomationSubsystem::OnFinishedTimeline(const char* timelineName, ACL_TimelineFinishedData data)
{
    UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    if (!Subsystem) { return; }

    const FString TimelineName = CharArrayToFString(timelineName);
    const FString Comment = CharArrayToFString(data.comment);
    const EUniversalAutomationTimelineFinishedReason Reason = ConvertFromNativeTimelineFinishedReason(data.finished_reason);

    if (data.finished_reason == ACL_TIMELINE_FINISHED_SUCCESS)
    {
        UE_LOG(LogUniversalAutomation, Log, TEXT("[UUniversalAutomationSubsystem::OnFinishedTimeline][%s] : Timeline finished with Success"),*FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S")));
    }
    else
    {
        UE_LOG(LogUniversalAutomation, Log, TEXT("[UUniversalAutomationSubsystem::OnFinishedTimeline][%s] : Timeline finished with Abort/Cancel - %s"),*FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S")),*Comment);
    }

    try
    {
        Subsystem->OnUniversalAutomationTimelineAutomationFinish.Broadcast(TimelineName, Reason, Comment);
    }
    catch (...)
    {
        UE_LOG(LogUniversalAutomation, Error, TEXT("[UUniversalAutomationSubsystem::OnFinishedTimeline] Unhandled exception in user code."));
    }

    if (Subsystem->_bExitWhenFinished)
    {
        FGenericPlatformMisc::RequestExit(false);
    }
}

void UUniversalAutomationSubsystem::OnStartedSequence(const char* sequenceName)
{
    UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    try
    {
        Subsystem->OnUniversalAutomationSequenceStart.Broadcast(CharArrayToFString(sequenceName));
    }
    catch (...)
    {
        UE_LOG(LogUniversalAutomation, Error, TEXT("[UUniversalAutomationSubsystem::OnStartedSequence] Unhandled exception in user code."));
    }
}

void UUniversalAutomationSubsystem::OnFinishedSequence(const char* sequenceName)
{
    UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    try
    {
        Subsystem->OnUniversalAutomationSequenceFinish.Broadcast(CharArrayToFString(sequenceName));
    }
    catch (...)
    {
        UE_LOG(LogUniversalAutomation, Error, TEXT("[UUniversalAutomationSubsystem::OnFinishedSequence] Unhandled exception in user code."));
    }
}

void UUniversalAutomationSubsystem::OnTestStepFinished(ACL_TestStepFinishedData testStepFinishedData)
{
    UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    if (!Subsystem) { return; }

    try
    {
        Subsystem->OnUniversalAutomationTestStepFinished.Broadcast(FUniversalAutomationTestStepFinishedData(testStepFinishedData));
    }
    catch (...)
    {
        UE_LOG(LogUniversalAutomation, Error, TEXT("[UUniversalAutomationSubsystem::OnTestStepFinished] Unhandled exception in user code."));
    }
}

void UUniversalAutomationSubsystem::SetExitWhenFinished(bool bValue)
{
    _bExitWhenFinished = bValue;
}

ACL_ActionResult UUniversalAutomationSubsystem::OnPlayAction_Generic(ACL_HookData hookData)
{
    const UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    const FUniversalAutomationHookData HookData = FUniversalAutomationHookData(hookData);
    if (!Subsystem->_PlayActionDelegateMap.Contains(HookData.HookKey) || !Subsystem->_PlayActionDelegateMap[HookData.HookKey].IsBound())
    {
        return {ACL_EXEC_ERROR, "Not found any play action delegate"};
    }
    
    const FUniversalAutomationActionResultData ActionResult = Subsystem->_PlayActionDelegateMap[HookData.HookKey].Execute(HookData);
    return ActionResult.ToNativeActionResultData();
}

ACL_AssertionResult UUniversalAutomationSubsystem::OnCheckAssert_Generic(ACL_HookData hookData)
{
    const UUniversalAutomationSubsystem* Subsystem = GEngine->GetEngineSubsystem<UUniversalAutomationSubsystem>();
    const FUniversalAutomationHookData HookData = FUniversalAutomationHookData(hookData);
    if (!Subsystem->_CheckAssertDelegateMap.Contains(HookData.HookKey) || !Subsystem->_CheckAssertDelegateMap[HookData.HookKey].IsBound())
    {
        return {ACL_EXEC_ERROR, ACL_ASSERTION_ERROR, "Not found any play action delegate"};
    }
    
    const FUniversalAutomationAssertionResultData AssertResult = Subsystem->_CheckAssertDelegateMap[HookData.HookKey].Execute(HookData);
    return AssertResult.ToNativeAssertResultData();
}

bool UUniversalAutomationSubsystem::InitializeAutomationCore()
{
    if (_bAutomationCoreInitialized) { return true; }

#if PLATFORM_ANDROID
    if (!IsManageExternalStoragePermissionGranted())
    {
        static bool bHasLaunchedPermissionIntent = false;
        if (!bHasLaunchedPermissionIntent)
        {
            UE_LOG(LogUniversalAutomation, Error,
                   TEXT("[UUniversalAutomationSubsystem::InitializeAutomationCore] "
                        "MANAGE_EXTERNAL_STORAGE permission is not granted. "
                        "Launching system settings screen to request permission..."));
            LaunchIntentManageExternalStoragePermission();
            bHasLaunchedPermissionIntent = true;
        }
        return false;
    }
#endif

    _bAutomationCoreInitialized = true;

    UE_LOG(LogUniversalAutomation, Log, TEXT("[UUniversalAutomationSubsystem::InitializeAutomationCore][%s]"),*FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S")));
    ACL_RegisterStartedTimelineDelegate(&UUniversalAutomationSubsystem::OnStartedTimeline);
    ACL_RegisterFinishedTimelineDelegate(&UUniversalAutomationSubsystem::OnFinishedTimeline);
    ACL_RegisterStartedSequenceDelegate(&UUniversalAutomationSubsystem::OnStartedSequence);
    ACL_RegisterFinishedSequenceDelegate(&UUniversalAutomationSubsystem::OnFinishedSequence);
    ACL_RegisterTestStepFinishedDelegate(&UUniversalAutomationSubsystem::OnTestStepFinished);
    ACL_RegisterPlayActionDelegate({"",""},&UUniversalAutomationSubsystem::OnPlayAction_Generic);
    ACL_RegisterCheckAssertionDelegate({"",""},&UUniversalAutomationSubsystem::OnCheckAssert_Generic);
    
    UUniversalAutomationSettings* Settings = GetMutableDefault<UUniversalAutomationSettings>();

    FString AppVersionStr;
    GConfig->GetString(
        TEXT("/Script/EngineSettings.GeneralProjectSettings"),
        TEXT("ProjectVersion"),
        AppVersionStr,
        GGameIni
    );

    ACL_TestAutomationSettings TestAutomationSettings = {};
    FStringToCharArray(TestAutomationSettings.app_id, Settings->AppId);
    FStringToCharArray(TestAutomationSettings.app_version, AppVersionStr);
    FStringToCharArray(TestAutomationSettings.settings_paths.root_folder, Settings->SettingsPaths.RootFolder);
    FStringToCharArray(TestAutomationSettings.settings_paths.dictionary_repository, Settings->SettingsPaths.DictionaryRepository);
    FStringToCharArray(TestAutomationSettings.settings_paths.timeline_repository, Settings->SettingsPaths.TimelineRepository);
    FStringToCharArray(TestAutomationSettings.settings_paths.output_folder, Settings->SettingsPaths.OutputFolder);
    FStringToCharArray(TestAutomationSettings.report_format_culture, Settings->ReportFormatCulture);

    TestAutomationSettings.use_user_document_dir_as_root_for_windows = Settings->bUseUserDocumentDirAsRootForWindows;
    TestAutomationSettings.enable_reporting = Settings->bEnableReporting;
    TestAutomationSettings.use_semicolon_separator = Settings->bUseSemicolonSeparator;
    TestAutomationSettings.min_log_verbosity_level = static_cast<ACL_LogVerbosity>(static_cast<uint8>(Settings->MinLogLevelVerbosity));

    _bPollTimelineStatus = Settings->bPollTimelineStatus;
    _bExitWhenFinished = Settings->bExitWhenFinished;

    ACL_Initialize(&TestAutomationSettings);

    StartPerformanceReport();
    return true;
}

void UUniversalAutomationSubsystem::UpdatePerformanceData()
{
    UUniversalAutomationPerfMetricsSubsystem* PerfMetricsSubsystem = GEngine->GetEngineSubsystem<UUniversalAutomationPerfMetricsSubsystem>();

    const FUniversalAutomationPerformanceMetricsData PerfMetricsData = PerfMetricsSubsystem->GetMetricsData();
    ACL_MetricsData MetricsData = {};
    MetricsData.frames_per_second = PerfMetricsData.FPS;
    MetricsData.frames_per_second_average = PerfMetricsData.AverageFPS;

    TArray<TPair<FString,FString>> OriginalAdditionalData =
    {
        TPair<FString, FString>("UsedPhysicalMemory", FString::Printf(TEXT("%.2f"),PerfMetricsData.UsedPhysicalMemory)),
        TPair<FString, FString>("PeakUsedPhysicalMemory", FString::Printf(TEXT("%.2f"),PerfMetricsData.PeakUsedPhysicalMemory)),
        TPair<FString, FString>("UsedVirtualMemory", FString::Printf(TEXT("%.2f"),PerfMetricsData.UsedVirtualMemory)),
        TPair<FString, FString>("PeakUsedVirtualMemory", FString::Printf(TEXT("%.2f"),PerfMetricsData.PeakUsedVirtualMemory)),
        TPair<FString, FString>("GameThreadTime", FString::Printf(TEXT("%.2f"),PerfMetricsData.GameThreadTime)),
        TPair<FString, FString>("RenderThreadTime", FString::Printf(TEXT("%.2f"),PerfMetricsData.RenderThreadTime)),
        TPair<FString, FString>("RHIThreadTime", FString::Printf(TEXT("%.2f"),PerfMetricsData.RHIThreadTime))
    };
    
    ACL_AdditionalMetricsData AdditionalMetricsData = {};
    for (int i = 0; i < OriginalAdditionalData.Num(); i++)
    {
        FStringToCharArray(AdditionalMetricsData.headers[i], OriginalAdditionalData[i].Key);
        FStringToCharArray(AdditionalMetricsData.values[i], OriginalAdditionalData[i].Value);
    }
    ACL_SubmitPerformanceMetrics(&MetricsData, &AdditionalMetricsData);
}

void UUniversalAutomationSubsystem::StartPerformanceReport()
{
    if (!GEngine->GameViewport || !GEngine->GameViewport->GetWorld()) { return; }
    const UWorld* World =  GEngine->GameViewport->GetWorld();
    World->GetTimerManager().SetTimer(_PerformanceMetricsTimerHandle, this, &UUniversalAutomationSubsystem::UpdatePerformanceData, 1.f, true);
}

void UUniversalAutomationSubsystem::FinishPerformanceReport()
{
    if (!GEngine->GameViewport || !GEngine->GameViewport->GetWorld()) { return; }
    const UWorld* World =  GEngine->GameViewport->GetWorld();
    World->GetTimerManager().ClearTimer(_PerformanceMetricsTimerHandle);
}

TOptional<FString> UUniversalAutomationSubsystem::GetCommandLineAutomationTestFile() const
{
    /* Parse the command line string to extract the automated test file argument for non-Android platforms */
    const FString CommandLineStr = FCommandLine::Get();
    UE_LOG(LogUniversalAutomation, VeryVerbose, TEXT("[UUniversalAutomationSubsystem::GetCommandLineAutomationTestFile] CommandLineStr=%s"),*CommandLineStr);
    TArray<FString> CommandLineOptions;
    CommandLineStr.ParseIntoArray(CommandLineOptions,TEXT(" "));
    const FString AutomationTestOption = TEXT("timeline");
    for(auto Option:CommandLineOptions)
    {
        if(!Option.Contains(AutomationTestOption)) { continue; }
        FString OptionLeft, OptionRight;
        Option.Split(TEXT("="),&OptionLeft,&OptionRight);
        if(OptionRight.IsEmpty())
        {
            UE_LOG(LogUniversalAutomation, Warning, TEXT("[UUniversalAutomationSubsystem::GetCommandLineAutomationTestFile] No Automated Test filename in Command line - The format is -timeline=YourAutomatedTestFile"));
            return TOptional<FString>();
        }
        return OptionRight;
    }
    UE_LOG(LogUniversalAutomation, Warning, TEXT("[UUniversalAutomationSubsystem::GetCommandLineAutomationTestFile] Not found any -timeline=FilePath"));
    return TOptional<FString>();
}

void UUniversalAutomationSubsystem::BeginDestroy()
{
    FinishPerformanceReport();
    Super::BeginDestroy();
}

bool UUniversalAutomationSubsystem::IsManageExternalStoragePermissionGranted() const
{
#if PLATFORM_ANDROID
    JNIEnv* Env = FAndroidApplication::GetJavaEnv();
    jclass CoreAPIClass = FAndroidApplication::FindJavaClass("com/qualcomm/qti/automation/CoreAPI");
    jmethodID MethodID = Env->GetStaticMethodID(CoreAPIClass, "isManageExternalStoragePermissionGranted", "()Z");
    jboolean Result = Env->CallStaticBooleanMethod(CoreAPIClass, MethodID);
    Env->DeleteLocalRef(CoreAPIClass);
    return (bool)Result;
#else
    return true;
#endif
}

bool UUniversalAutomationSubsystem::LaunchIntentManageExternalStoragePermission()
{
#if PLATFORM_ANDROID
    JNIEnv* Env = FAndroidApplication::GetJavaEnv();
    jclass CoreAPIClass = FAndroidApplication::FindJavaClass("com/qualcomm/qti/automation/CoreAPI");
    jobject Activity = FAndroidApplication::GetGameActivityThis();
    jmethodID MethodID = Env->GetStaticMethodID(CoreAPIClass, "launchIntentManageExternalStoragePermission", "(Landroid/content/Context;)Z");
    jboolean Result = Env->CallStaticBooleanMethod(CoreAPIClass, MethodID, Activity);
    Env->DeleteLocalRef(CoreAPIClass);
    return (bool)Result;
#else
    return false;
#endif
}

void UUniversalAutomationSubsystem::StartTimeline(const FString& timelineFilename)
{
    UE_LOG(LogUniversalAutomation, Log, TEXT("[UUniversalAutomationSubsystem::StartTimeline][%s] timelineFilename: %s"),*FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S")),*timelineFilename);
    /* Ensures automation core is initialized before starting a timeline. */
    if (!InitializeAutomationCore()) { return; }
    ACL_StartTimeline(FStringToCharPointer(timelineFilename));
}

bool UUniversalAutomationSubsystem::RegisterOnPlayAction(const FUniversalAutomationHookKey& hookKey,FOnUniversalAutomationPlayAction onPlayAction)
{
    /* Ensures automation core is initialized before registering a play action delegate. */
    if (!InitializeAutomationCore()) { return false; }
    if (_PlayActionDelegateMap.Contains(hookKey))
    {
        UE_LOG(LogUniversalAutomation, Warning, TEXT("[UUniversalAutomationSubsystem::RegisterOnPlayAction]: Already existing Play Action delegate for %s - %s"),*hookKey.Controller,*hookKey.Type);
        return false;
    }
    _PlayActionDelegateMap.Add(hookKey,onPlayAction);
    return true;
}

bool UUniversalAutomationSubsystem::RegisterOnCheckAssert(const FUniversalAutomationHookKey& hookKey,FOnUniversalAutomationCheckAssert onCheckAssert)
{
    /* Ensures automation core is initialized before registering an assertion delegate. */
    if (!InitializeAutomationCore()) { return false; }
    if (_CheckAssertDelegateMap.Contains(hookKey))
    {
        UE_LOG(LogUniversalAutomation, Warning, TEXT("[UUniversalAutomationSubsystem::RegisterOnCheckAssert]: Already existing Play Action delegate for %s - %s"),*hookKey.Controller,*hookKey.Type);
        return false;
    }
    _CheckAssertDelegateMap.Add(hookKey,onCheckAssert);
    return true;
}

TStatId UUniversalAutomationSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UUniversalAutomationSubsystem, STATGROUP_Tickables);
}

bool UUniversalAutomationSubsystem::IsTickable() const
{
    return !HasAnyFlags(RF_ClassDefaultObject); 
}

ETickableTickType UUniversalAutomationSubsystem::GetTickableTickType() const
{
	return ETickableTickType::Conditional;
}

bool UUniversalAutomationSubsystem::IsAllowedToTick() const
{
	return true;
}

bool UUniversalAutomationSubsystem::IsTickableWhenPaused() const
{
	return true;
}

void UUniversalAutomationSubsystem::Tick(float DeltaTime)
{
    /* Ensures automation core is initialized before ticking (covers the case where no public API was called first). */
    if (!InitializeAutomationCore()) { return; }
    ACL_Update(DeltaTime);

    if (_bPollTimelineStatus)
    {
        _CachedTimelineStatus = FUniversalAutomationTimelineStatus(ACL_GetTimelineStatus());
    }
}

FUniversalAutomationOutputInfo UUniversalAutomationSubsystem::GetCurrentOutputInfo()
{
    /* Ensures automation core is initialized before querying output info. */
    if (!InitializeAutomationCore()) { return FUniversalAutomationOutputInfo(); }
    ACL_OutputInfo NativeOutputInfo = ACL_GetCurrentOutputInfo();
    return FUniversalAutomationOutputInfo(NativeOutputInfo);
}

TArray<FUniversalAutomationTimelineInfo> UUniversalAutomationSubsystem::GetAvailableTimelines()
{
    /* Ensures automation core is initialized before querying available timelines. */
    if (!InitializeAutomationCore()) { return TArray<FUniversalAutomationTimelineInfo>(); }
    ACL_AvailableTimelines NativeTimelines = ACL_GetAvailableTimelines();
    TArray<FUniversalAutomationTimelineInfo> Timelines;
    for (int i = 0; i < NativeTimelines.timelines_count; i++)
    {
        Timelines.Add(FUniversalAutomationTimelineInfo(NativeTimelines.timelines[i]));
    }
    return Timelines;
}

bool UUniversalAutomationSubsystem::PauseTimeline()
{
    /* Ensures automation core is initialized before pausing. */
    if (!InitializeAutomationCore()) { return false; }
    return ACL_PauseTimeline();
}

bool UUniversalAutomationSubsystem::ResumeTimeline()
{
    /* Ensures automation core is initialized before resuming. */
    if (!InitializeAutomationCore()) { return false; }
    return ACL_ResumeTimeline();
}

bool UUniversalAutomationSubsystem::CancelTimeline()
{
    /* Ensures automation core is initialized before cancelling. */
    if (!InitializeAutomationCore()) { return false; }
    return ACL_CancelTimeline();
}

FUniversalAutomationTimelineStatus UUniversalAutomationSubsystem::GetTimelineStatus()
{
    /* Ensures automation core is initialized before querying timeline status. */
    if (!InitializeAutomationCore()) { return FUniversalAutomationTimelineStatus(); }
    /* Return cached value if available (populated every Tick() when polling is enabled). */
    if (_CachedTimelineStatus.IsSet())
    {
        return _CachedTimelineStatus.GetValue();
    }
    /* Polling disabled: call the native API directly. */
    return FUniversalAutomationTimelineStatus(ACL_GetTimelineStatus());
}
