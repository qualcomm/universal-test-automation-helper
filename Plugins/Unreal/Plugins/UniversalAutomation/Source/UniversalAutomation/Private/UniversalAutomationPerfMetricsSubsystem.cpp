/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "UniversalAutomationPerfMetricsSubsystem.h"

#include "UniversalAutomation.h"

void UUniversalAutomationPerfMetricsSubsystem::SetUpdateFrequencyInSeconds(float updateFrequencyInSeconds)
{
    _UpdateFrequencyInSeconds = updateFrequencyInSeconds;
}

void FUniversalAutomationPerformanceMetricsData::PrintMetricsData() const
{
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] FPS: %f ms"), FPS);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] AverageFPS: %f ms"), AverageFPS);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] FrameTime: %f ms"), FrameTime);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] GameThreadTime: %f ms"), GameThreadTime);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] RenderThreadTime: %f ms"), RenderThreadTime);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] RHIThreadTime: %f ms"), RHIThreadTime);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] Memory Physical Used: %f MB"), UsedPhysicalMemory);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] Memory Physical Peak: %f MB"), PeakUsedPhysicalMemory);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] Memory Virtual Used: %f MB"), UsedVirtualMemory);
    UE_LOG(LogUniversalAutomation, Log, TEXT("[FUniversalAutomationPerformanceMetricsData::PrintMetricsData] Memory Virtual Peak: %f MB"), PeakUsedVirtualMemory);	
}

float UUniversalAutomationPerfMetricsSubsystem::CalculateAverage(const TArray<float>& floatArray)
{
    if (floatArray.Num() == 0) { return 0.0f; }

    float Sum = 0.0f;
    for (const float Value : floatArray)
    {
        Sum += Value;
    }

    return Sum / static_cast<float>(floatArray.Num());
}

FUniversalAutomationPerformanceMetricsData UUniversalAutomationPerfMetricsSubsystem::GetMetricsData()
{
    if (!IsValid(GEngine) || !IsValid(GEngine->GameViewport) || !IsValid(GEngine->GameViewport->GetWorld()))
    {
        UE_LOG(LogUniversalAutomation, Error , TEXT("[FUniversalAutomationPerformanceMetricsData::GetMetricsData] Could not obtain world"))
        return FUniversalAutomationPerformanceMetricsData{};
    }
    const UWorld* World =  GEngine->GameViewport->GetWorld();
    FUniversalAutomationPerformanceMetricsData UniversalAutomationPerformanceMetricsData;
    UniversalAutomationPerformanceMetricsData.FPS = 1.f / World->GetDeltaSeconds();
    UniversalAutomationPerformanceMetricsData.AverageFPS = _LastFPSAverage < 0.f ? CalculateAverage(_FpsHistory) : _LastFPSAverage;
    UniversalAutomationPerformanceMetricsData.FrameTime = World->GetDeltaSeconds()*1000.f;
    UniversalAutomationPerformanceMetricsData.GameThreadTime = FPlatformTime::ToMilliseconds(GGameThreadTime);
    UniversalAutomationPerformanceMetricsData.RenderThreadTime = FPlatformTime::ToMilliseconds(GRenderThreadTime);
    UniversalAutomationPerformanceMetricsData.RHIThreadTime = FPlatformTime::ToMilliseconds(GRHIThreadTime);
    const FPlatformMemoryStats Stats = FPlatformMemory::GetStats();
    UniversalAutomationPerformanceMetricsData.UsedPhysicalMemory = Stats.UsedPhysical*0.000001;
    UniversalAutomationPerformanceMetricsData.PeakUsedPhysicalMemory = Stats.PeakUsedPhysical*0.000001;
    UniversalAutomationPerformanceMetricsData.UsedVirtualMemory = Stats.UsedVirtual*0.000001;
    UniversalAutomationPerformanceMetricsData.PeakUsedVirtualMemory = Stats.PeakUsedVirtual*0.000001;

    return UniversalAutomationPerformanceMetricsData;
}

UUniversalAutomationPerfMetricsSubsystem::UUniversalAutomationPerfMetricsSubsystem()
    : _FpsHistory({})
    , _UpdateFrequencyInSeconds(1.f)
    , _UpdateTimer(_UpdateFrequencyInSeconds)
    , _LastFPSAverage(-1.f)
{
}

TStatId UUniversalAutomationPerfMetricsSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UUniversalAutomationPerfMetricsSubsystem,STATGROUP_Tickables);
}

void UUniversalAutomationPerfMetricsSubsystem::Tick(float deltaTime)
{
    if (!IsValid(GEngine) || !IsValid(GEngine->GameViewport) || !IsValid(GEngine->GameViewport->GetWorld()))
    {
        return;
    }
    const UWorld* World =  GEngine->GameViewport->GetWorld();

    _FpsHistory.Add(1.f/World->GetDeltaSeconds());
    _UpdateTimer -= World->GetDeltaSeconds();
    if(_UpdateTimer <= 0.f)
    {
        _LastFPSAverage =  CalculateAverage(_FpsHistory);
        _FpsHistory.Empty();
        _UpdateTimer = _UpdateFrequencyInSeconds;
    }
}
