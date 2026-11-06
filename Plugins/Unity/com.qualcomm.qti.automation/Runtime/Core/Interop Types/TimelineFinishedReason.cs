/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Enum for different timeline finished reasons.
    /// </summary>
    public enum TimelineFinishedReason
    {
        /// <summary>
        /// Timeline finished due to successful execution.
        /// </summary>
        Success = 0,

        /// <summary>
        /// Timeline finished due to abort on failed execution.
        /// </summary>
        Abort = 1,

        /// <summary>
        /// Timeline finished due to user-initiated cancel.
        /// </summary>
        [MarshalAs(UnmanagedType.I1)]
        Cancel = 2
    }
}