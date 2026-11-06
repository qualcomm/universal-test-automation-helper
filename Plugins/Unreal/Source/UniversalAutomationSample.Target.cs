/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnrealBuildTool;
using System.Collections.Generic;

public class UniversalAutomationSampleTarget : TargetRules
{
    public UniversalAutomationSampleTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;

        ExtraModuleNames.AddRange( new string[] { "UniversalAutomationSample" } );
    }
}
