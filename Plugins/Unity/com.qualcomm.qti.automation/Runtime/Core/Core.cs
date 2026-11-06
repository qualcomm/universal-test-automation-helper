/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    internal static class Core
    {
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_Update")]
        public static extern void Update(float deltaTime);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_SubmitPerformanceMetrics")]
        public static extern void SubmitPerformanceMetrics(ref MetricsData data, AdditionalMetricsData additionalData);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_StartTimeline")]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool StartTimeline(string timelineName);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_Initialize")]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool Initialize(ref TestAutomationSettings testAutomationSettings);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterStartedTimelineDelegate")]
        public static extern void RegisterStartedTimelineDelegate(Delegates.StartedTimelineDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterFinishedTimelineDelegate")]
        public static extern void RegisterFinishedTimelineDelegate(Delegates.FinishedTimelineDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterStartedSequenceDelegate")]
        public static extern void RegisterStartedSequenceDelegate(Delegates.StartedSequenceDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterFinishedSequenceDelegate")]
        public static extern void RegisterFinishedSequenceDelegate(Delegates.FinishedSequenceDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterTestStepFinishedDelegate")]
        public static extern void RegisterTestStepFinishedDelegate(Delegates.TestStepFinishedDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterPlayActionDelegate")]
        public static extern void RegisterPlayActionDelegate(ref HookKey key, Delegates.PlayActionDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_RegisterCheckAssertionDelegate")]
        public static extern void RegisterCheckAssertionDelegate(ref HookKey key, Delegates.CheckAssertionDelegate handler);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_UnregisterPlayActionDelegate")]
        public static extern void UnregisterPlayActionDelegate(ref HookKey key);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_UnregisterCheckAssertionDelegate")]
        public static extern void UnregisterCheckAssertionDelegate(ref HookKey key);
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_GetCurrentOutputInfo")]
        public static extern OutputInfo GetCurrentOutputInfo();
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_GetAvailableTimelines")]
        public static extern AvailableTimelines GetAvailableTimelines();
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_PauseTimeline")]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool PauseTimeline();
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_ResumeTimeline")]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool ResumeTimeline();
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_CancelTimeline")]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool CancelTimeline();
        
        [DllImport("AutomationCoreLibrary", EntryPoint = "ACL_GetTimelineStatus")]
        public static extern TimelineStatus GetTimelineStatus();
    }
}
