/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "UniversalAutomationSettings.h"
#define LOCTEXT_NAMESPACE "FUniversalAutomationModule"

UUniversalAutomationSettings::UUniversalAutomationSettings(const FObjectInitializer& objectInitializer)
    : Super(objectInitializer)
    , AppId(TEXT("com.qualcomn.yourappID"))
    , SettingsPaths({TEXT("yourappID"),TEXT("Repositories/Dictionaries"),TEXT("Repositories/Timelines"),TEXT("Output/Unreal")})
    , bUseUserDocumentDirAsRootForWindows(true)
    , bEnableReporting(true)
    , ReportFormatCulture(TEXT("en-US"))
    , bUseSemicolonSeparator(false)
    , bExitWhenFinished(true)
    , MinLogLevelVerbosity(EUniversalAutomationLogVerbosity::INFO)
{}

#if WITH_EDITOR

FName UUniversalAutomationSettings::GetContainerName() const
{
    return FName("Project");
}

FName UUniversalAutomationSettings::GetCategoryName() const
{
    return FName("Plugins");
}

FName UUniversalAutomationSettings::GetSectionName() const
{
    return FName("Universal Automation");
}

FText UUniversalAutomationSettings::GetSectionText() const
{
    return LOCTEXT("UniversalAutomationSettingsName","Universal Automation");
}

FText UUniversalAutomationSettings::GetSectionDescription() const
{
    return LOCTEXT("UniversalAutomationDescription","Configure Universal Automation Settings.");
}

#endif