/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Enum representing the result of an assertion's evaluation.
    /// It indicates whether the application meets the specified test criteria.
    /// </summary>
    public enum AssertionResultType
    {
        /// <summary>
        /// The application meets the specified test criteria.
        /// </summary>
        Passed = 0,
        
        /// <summary>
        /// The application does not meet the specified test criteria.
        /// </summary>
        Failed = 1,
        
        /// <summary>
        /// The evaluation could not be carried out.
        /// </summary>
        Error = 2
    }
}