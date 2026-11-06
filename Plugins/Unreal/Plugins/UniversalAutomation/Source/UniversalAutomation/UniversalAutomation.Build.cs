/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnrealBuildTool;
using System.IO;

public class UniversalAutomation : ModuleRules
{
    public UniversalAutomation(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
        bEnableExceptions = true;
        CppStandard = CppStandardVersion.Cpp17;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "RenderCore",
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore",
                "Projects",
                "DeveloperSettings"
            }
        );
        
        string ThirdPartyPath = Path.Combine(ModuleDirectory, "ThirdParty");
        PublicIncludePaths.Add(Path.Combine(ThirdPartyPath, "include"));
        string ModulePath = Utils.MakePathRelativeTo(ModuleDirectory, Target.RelativeEnginePath);

        if (Target.Platform == UnrealTargetPlatform.Android)
        {
            PrivateDependencyModuleNames.AddRange(
                new string[]
                {
                    "Launch"
                });
            
            PublicAdditionalLibraries.Add(Path.Combine(ThirdPartyPath, "android", "RelWithDebInfo", "aarch64", "libAutomationCoreLibrary.so"));
            RuntimeDependencies.Add(Path.Combine(ThirdPartyPath, "android", "RelWithDebInfo", "aarch64", "libAutomationCoreLibrary.so"));
            AdditionalPropertiesForReceipt.Add("AndroidPlugin", Path.Combine(ModulePath, "UniversalAutomation_UPL.xml"));
        }
        else 
        if (Target.Platform == UnrealTargetPlatform.Win64)
        {
            PublicAdditionalLibraries.Add(Path.Combine(ThirdPartyPath, "windows", "Release", "x86_64", "AutomationCoreLibrary.lib"));
            
            /* In case of dynamic library in windows*/
            string DllSource = Path.Combine(ThirdPartyPath, "windows", "Release", "x86_64", "AutomationCoreLibrary.dll");
            string DllDest = Path.Combine(ModuleDirectory, "../../Binaries/Win64", "AutomationCoreLibrary.dll");

            /* Ensure the destination directory exists */
            Directory.CreateDirectory(Path.GetDirectoryName(DllDest));

            /* Copy the file, overwriting if it already exists */
            File.Copy(DllSource, DllDest, true);
        }
    }
}