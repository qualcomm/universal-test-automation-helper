/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    [StructLayout(LayoutKind.Sequential)]
    internal struct TestAutomationSettingsPaths
    {
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string RootFolder;
        
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string DictionaryRepository;
        
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string TimelineRepository;
        
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string OutputFolder;

        public TestAutomationSettingsPaths(string rootFolder, string dictionaryRepository, string timelineRepository, string outputFolder)
        {
            RootFolder = rootFolder;
            DictionaryRepository = dictionaryRepository;
            TimelineRepository = timelineRepository;
            OutputFolder = outputFolder;
        }
    }
}