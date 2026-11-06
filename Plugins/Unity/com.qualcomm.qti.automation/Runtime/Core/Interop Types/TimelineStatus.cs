/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Complete snapshot of the active timeline execution status.
    /// All numeric fields are zero and CurrentTestStep is empty when State == Idle.
    /// Mirrors the native ACL_TimelineStatus struct.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public struct TimelineStatus
    {
        /// <summary>Current execution state of the timeline.</summary>
        public TimelineState State;

        /// <summary>Metadata for the currently active timeline (filename, name, description, estimated time).</summary>
        public TimelineInfo TimelineInfo;

        /// <summary>Total number of test steps in the timeline (actions + assertions + delays).</summary>
        public int TotalSteps;

        /// <summary>
        /// Number of timeline test steps that have completed execution.
        /// Capped at TotalSteps. Priority-queue steps are not counted.
        /// </summary>
        public int CompletedSteps;

        /// <summary>
        /// Elapsed execution time in seconds since the timeline started.
        /// Frozen while the timeline is paused.
        /// </summary>
        public float RunningTime;

        /// <summary>
        /// Worst-case estimated total execution time in seconds, computed at parse time.
        /// Per step: (timeout + duration + delay) / 1000.
        /// </summary>
        public float EstimatedTimeWorstCaseSeconds;

        /// <summary>
        /// Best-case estimated total execution time in seconds, computed at parse time.
        /// Per step: ((forceTimeout ? timeout : 0) + duration + delay) / 1000.
        /// </summary>
        public float EstimatedTimeBestCaseSeconds;

        /// <summary>Data for the currently executing test step.</summary>
        public CurrentTestStepData CurrentTestStep;
    }
}