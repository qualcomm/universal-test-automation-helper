/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Type of a test step (action, assertion, or delay).
    /// Values are identical to the internal ACL_ETestStepType enum.
    /// </summary>
    public enum TestStepType
    {
        /// <summary>Step is an action.</summary>
        Action = 0,

        /// <summary>Step is an assertion.</summary>
        Assertion = 1,

        /// <summary>Step is a delay.</summary>
        Delay = 2
    }
}