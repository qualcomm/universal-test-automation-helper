/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// P/Invoke structure holding metadata for a single timeline entry.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public struct TimelineInfo
    {
        /// <summary>
        /// The timeline's filename (without path). Pass this directly to <c>AutomationManager.StartTimeline</c> to start the timeline.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string FileName;

        /// <summary>
        /// The human-readable display name of the timeline, as defined in the timeline JSON metadata block.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Name;

        /// <summary>
        /// A brief description of what the timeline tests, as defined in the timeline JSON metadata block.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Description;

        /// <summary>
        /// The estimated duration of the timeline, as defined in the timeline JSON metadata block (e.g. "&lt;2min").
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string EstimatedTime;
    }

    /// <summary>
    /// Struct containing the list of available timelines on the device.
    /// Use <see cref="GetTimelines"/> to retrieve the populated entries.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    internal struct AvailableTimelines
    {
        /// <summary>
        /// Number of valid timeline entries populated in the Timelines array.
        /// </summary>
        public int TimelinesCount;

        // TimelineInfo wraps the four ByValTStr strings so the marshaller can handle each element correctly.
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = Globals.MaxTimelinesSize)]
        private TimelineInfo[] _timelines;

        /// <summary>
        /// Returns an array of <see cref="TimelineInfo"/> containing the <see cref="TimelinesCount"/> valid entries.
        /// </summary>
        public TimelineInfo[] GetTimelines()
        {
            TimelineInfo[] result = new TimelineInfo[TimelinesCount];
            for (int i = 0; i < TimelinesCount; i++)
            {
                result[i] = _timelines[i];
            }
            return result;
        }
    }
}
