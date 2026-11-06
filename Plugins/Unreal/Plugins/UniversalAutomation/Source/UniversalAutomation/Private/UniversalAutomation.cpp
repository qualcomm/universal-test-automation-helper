/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "UniversalAutomation.h"
#include "Interfaces/IPluginManager.h"

#define LOCTEXT_NAMESPACE "FUniversalAutomationModule"

DEFINE_LOG_CATEGORY(LogUniversalAutomation)

void FUniversalAutomationModule::StartupModule()
{
}

void FUniversalAutomationModule::ShutdownModule()
{
}


#undef LOCTEXT_NAMESPACE
IMPLEMENT_MODULE(FUniversalAutomationModule, UniversalAutomation)