/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Enum representing the current execution state of the active timeline.
    /// </summary>
    public enum TimelineState
    {
        /// <summary>
        /// No timeline is currently loaded or running.
        /// </summary>
        Idle = 0,

        /// <summary>
        /// A timeline is actively executing.
        /// </summary>
        Running = 1,

        /// <summary>
        /// A timeline is loaded but execution is paused.
        /// </summary>
        Paused = 2
    }
}
