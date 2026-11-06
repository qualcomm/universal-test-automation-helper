/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Execution status of the currently active test step.
    /// Values are identical to the internal ACL_ETestStepStatus enum.
    /// </summary>
    public enum TestStepStatus
    {
        /// <summary>Step is waiting to be executed (delegate not yet called).</summary>
        Waiting   = 0,

        /// <summary>Step is actively executing (assertion is being checked over time).</summary>
        Executing = 1,

        /// <summary>Step has finished executing and is in its post-execution delay.</summary>
        Delaying  = 2,

        /// <summary>Step has fully completed.</summary>
        Completed = 3,

        /// <summary>Step timed out before completing.</summary>
        Timeout   = 4
    }
}