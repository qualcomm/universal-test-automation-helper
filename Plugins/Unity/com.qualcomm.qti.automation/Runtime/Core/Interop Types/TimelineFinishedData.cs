/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Structure describing a timeline finished event triggered by the automation system.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public readonly struct TimelineFinishedData
    {
        /// <summary>
        /// Reason for the timeline finishing.
        /// </summary>
        public readonly TimelineFinishedReason FinishedReason;
        
        /// <summary>
        /// Additional comments regarding the timeline finish event.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string Comment;

        public TimelineFinishedData(TimelineFinishedReason finishedReason, string comment)
        {
            FinishedReason = finishedReason;
            Comment = comment;
        }
    }
}