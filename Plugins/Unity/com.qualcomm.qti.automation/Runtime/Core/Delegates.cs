/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    internal static class Delegates
    {
        public delegate void StartedTimelineDelegate(string timelineName);
        public delegate void FinishedTimelineDelegate(string timelineName, TimelineFinishedData data);
        public delegate void StartedSequenceDelegate(string sequenceName);
        public delegate void FinishedSequenceDelegate(string sequenceName);
        public delegate void TestStepFinishedDelegate(TestStepFinishedData data);
        
        public delegate ActionResult PlayActionDelegate(NativeHookData data);
        public delegate AssertionResult CheckAssertionDelegate(NativeHookData data);
    }
}
