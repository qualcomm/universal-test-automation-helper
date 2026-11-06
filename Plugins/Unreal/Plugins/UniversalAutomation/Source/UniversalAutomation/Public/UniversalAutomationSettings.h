/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UniversalAutomationSettings.generated.h"

/**
 * Struct to store paths for test automation.
 */
USTRUCT()
struct FUniversalAutomationSettingsPaths
{
    GENERATED_BODY()

    /**
     * Path for device root folder
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Root Folder", meta=(Tooltip="Path to root Automation folder from 'sdcard'."))
    FString RootFolder;

    /**
     * Path for the dictionary repository.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Dictionary Repository", meta=(Tooltip="Path to Dictionary folder from Automation root. Default is 'Repositories/Dictionaries'."))
    FString DictionaryRepository;

    /**
     * Path for the timeline repository.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Timeline Repository", meta=(Tooltip="Path to Timeline folder from Automation root. Default is 'Repositories/Timelines'."))
    FString TimelineRepository;

    /**
     * Path for the output folder.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Output Folder", meta=(Tooltip="Path to Report & Output folder from Automation root. Default is 'Output/Unreal'."))
    FString OutputFolder;
};

/**
 * Enum for defining verbosity levels for logging.
 */
UENUM(BlueprintType)
enum class EUniversalAutomationLogVerbosity  : uint8
{
    VERBOSE = 0,    /** Most detailed logging level, useful for deep debugging. */
    DEBUG = 1,      /** Debug-level messages for development diagnostics. */
    INFO = 2,       /** Informational messages about normal application operation. */
    WARNING = 3,    /** Warnings about potential issues that do not interrupt execution. */
    ERROR = 4,      /** Errors that occurred but allow the application to continue. */
    FATAL = 5       /** Critical errors that cause immediate termination. */
};

/**
 * @see UDeveloperSettings
 */
UCLASS(Config = Engine, defaultconfig)
class UNIVERSALAUTOMATION_API UUniversalAutomationSettings : public UDeveloperSettings
{
    GENERATED_BODY()

    public:
    /**
     * Constructor for UUniversalAutomationSettings.
     * @param objectInitializer    Object initializer for the settings.
     */
    UUniversalAutomationSettings(const FObjectInitializer& objectInitializer);

    /**
     * Application identifier.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "General" ,DisplayName="Application Identifier", meta=(Tooltip="Identifier of the application as it appears in the test resources. Used for compatibility checks."))
    FString AppId;

    /**
     * Paths for test automation.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Settings Paths", meta=(Tooltip="Settings relative paths to read and write data."))
    FUniversalAutomationSettingsPaths SettingsPaths;

    /**
    * Use Documents folder as starting path on Windows.
    */
    UPROPERTY(Config, EditDefaultsOnly, Category= "File system" ,DisplayName="Use user document directory as root for Windows", meta=(Tooltip="Settings relative paths will be from uses document direrctory in windows."))
    bool bUseUserDocumentDirAsRootForWindows;

    /**
     * Enable or disable reporting.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Reporting" ,DisplayName="Enable Reporting", meta=(Tooltip="Generate reports in the Report & Output folder when launching test automation."))
    bool bEnableReporting;

    /**
     * Culture format for the report.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Reporting" ,DisplayName="Report format culture", meta=(Tooltip="Culture used to format reports. Affects fields such as Date & Time."))
    FString ReportFormatCulture;

    /**
     * Use semicolon as a separator in the report.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Reporting" ,DisplayName="Use semicolon separator", meta=(Tooltip="If enabled, uses semicolon separator (;) instead of comma separator (,) to separate values in report .csv file."))
    bool bUseSemicolonSeparator;

    /**
     * Exit the application when finished.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Miscellaneous" ,DisplayName="Exit when finished", meta=(Tooltip="Close the application automatically when the timeline has finished playing."))
    bool bExitWhenFinished;

    /**
    * Controls the lowest level of log messages to be recorded.
    */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Logging" ,DisplayName="Verbosity Level", meta=(Tooltip="Controls the lowest level of log messages to be recorded."))
    EUniversalAutomationLogVerbosity MinLogLevelVerbosity;

    /**
     * When true, the subsystem polls ACL_GetTimelineStatus() every Tick() and caches the result.
     */
    UPROPERTY(Config, EditDefaultsOnly, Category= "Miscellaneous" ,DisplayName="Poll Timeline Status", meta=(Tooltip="Poll timeline status every frame and cache the result. Enables zero-cost GetTimelineStatus() calls."))
    bool bPollTimelineStatus = true;
    
#if WITH_EDITOR

    /**
     * Getter for the container name. UDeveloperSettings implementation.
     * @return Name hardcoded for container name.
     */
    virtual FName GetContainerName() const override;

    /**
     * Getter for the category name. UDeveloperSettings implementation.
     * @return Name hardcoded for category name.
     */
    virtual FName GetCategoryName() const override;

    /**
     * Getter for the section name. UDeveloperSettings implementation.
     * @return Text hardcoded for section name.
     */
    virtual FName GetSectionName() const override;

    /**
     * Getter for the section text. UDeveloperSettings implementation.
     * @return Text hardcoded for section text.
     */
    virtual FText GetSectionText() const override;

    /**
     * Getter for the container name. UDeveloperSettings implementation.
     * @return Text hardcoded for description text.
     */
    virtual FText GetSectionDescription() const override;
#endif
};
