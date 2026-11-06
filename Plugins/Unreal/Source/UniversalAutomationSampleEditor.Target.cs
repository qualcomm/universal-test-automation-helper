/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnrealBuildTool;
using System.Collections.Generic;

public class UniversalAutomationSampleEditorTarget : TargetRules
{
    public UniversalAutomationSampleEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;

        ExtraModuleNames.AddRange( new string[] { "UniversalAutomationSample" } );
    }
}
