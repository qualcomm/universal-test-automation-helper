/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "UniversalAutomationPerfMetricsSubsystem.generated.h"

/**
* Structure for storing performance metrics data.
*/
USTRUCT(BlueprintType)
struct FUniversalAutomationPerformanceMetricsData
{
    GENERATED_BODY()

    /**
    * Frames per second.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float FPS = 0.f; // ms

    /**
    * Frames per second in a fixed timestamp average (default 1 second).
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float AverageFPS = 0.f; // ms

    /**
    * Frame time in milliseconds.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float FrameTime = 0.f; // ms

    /**
    * Game thread time in milliseconds.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float GameThreadTime = 0.f; // ms

    /**
    * Render thread time in milliseconds.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float RenderThreadTime = 0.f; // ms

    /**
    * RHI thread time in milliseconds.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float RHIThreadTime = 0.f; // ms

    /**
    * Used physical memory in megabytes.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float UsedPhysicalMemory = 0.f; // MB

    /**
    * Peak used physical memory in megabytes.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float PeakUsedPhysicalMemory = 0.f; // MB

    /**
    * Used virtual memory in megabytes.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float UsedVirtualMemory = 0.f; // MB

    /**
    * Peak used virtual memory in megabytes.
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float PeakUsedVirtualMemory = 0.f; // MB

    /**
    * Prints the performance metrics data to the log.
    */
    void PrintMetricsData() const;
};

/**
* Function library for retrieving performance metrics data.
*/
UCLASS()
class UNIVERSALAUTOMATION_API UUniversalAutomationPerfMetricsSubsystem : public UEngineSubsystem, public FTickableGameObject
{
    GENERATED_BODY()

    /**
    * Array storing the history of FPS values.
    */
    TArray<float> _FpsHistory;

    /**
     * Frequency in seconds at which the FPS should be updated.
     */
    float _UpdateFrequencyInSeconds;

    /**
     * Timer to track the time elapsed since the last update.
     */
    float _UpdateTimer;

    /**
     * Stores the last calculated average FPS.
     */
    float _LastFPSAverage;

    /**
     * Calculates the average of the values in the provided array.
     * @param floatArray    Array of float values for which the average is to be calculated.
     * @return The average of the float values in the array.
     */
    static float CalculateAverage(const TArray<float>& floatArray);

public:
    /**
    * Retrieves the performance metrics data.
    * @return Performance metrics data.
    */
    UFUNCTION(BlueprintCallable)
    FUniversalAutomationPerformanceMetricsData GetMetricsData();

    /**
    * Sets a new update time for performance metrics.
    * @param newUpdateFrequencyInSeconds    New update frequency for performance metrics. Default is 1 second.
    */
    UFUNCTION(BlueprintCallable)
    void SetUpdateFrequencyInSeconds(float newUpdateFrequencyInSeconds);

    /**
    * Constructor for UUniversalAutomationPerfMetricsSubsystem.
    */
    UUniversalAutomationPerfMetricsSubsystem();

    /**
    * Gets the stat ID for the subsystem.
    * @return Stat ID.
    */
    virtual TStatId GetStatId() const override;

    /**
    * Ticks the subsystem.
    * @param deltaTime       Time since the last tick.
    */
    virtual void Tick(float deltaTime) override;
};
