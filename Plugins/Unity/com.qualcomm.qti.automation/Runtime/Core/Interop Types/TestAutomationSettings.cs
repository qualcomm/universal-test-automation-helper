/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    [StructLayout(LayoutKind.Sequential)]
    internal struct TestAutomationSettings
    {
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string AppId;
        
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string AppVersion;
        
        [MarshalAs(UnmanagedType.LPStruct)]
        public readonly TestAutomationSettingsPaths SettingsPaths;
        
        [MarshalAs(UnmanagedType.I1)]
        public readonly bool UseUserDocumentDirAsRootForWindows;
        
        [MarshalAs(UnmanagedType.I1)]
        public readonly bool EnableReporting;
        
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string ReportFormatCulture;
        
        [MarshalAs(UnmanagedType.I1)]
        public readonly bool UseSemicolonSeparator;

        public readonly LogVerbosityType MinLogVerbosityLevel;

        public TestAutomationSettings(string appId, string appVersion, TestAutomationSettingsPaths settingsPaths, bool useUserDocumentDirAsRootForWindows, bool enableReporting, string reportFormatCulture, bool useSemicolonSeparator, LogVerbosityType minLogVerbosityLevel)
        {
            AppId = appId;
            AppVersion = appVersion;
            SettingsPaths = settingsPaths;
            UseUserDocumentDirAsRootForWindows = useUserDocumentDirAsRootForWindows;
            EnableReporting = enableReporting;
            ReportFormatCulture = reportFormatCulture;
            UseSemicolonSeparator = useSemicolonSeparator;
            MinLogVerbosityLevel = minLogVerbosityLevel;
        }
    }
}