/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Enum representing the result of a handler's execution.
    /// It indicates whether the call completed execution correctly, regardless of test criteria.
    /// </summary>
    public enum ExecutionResultType
    {
        /// <summary>
        /// The step is pending execution.
        /// </summary>
        Pending = 0,
        
        /// <summary>
        /// The step was executed correctly.
        /// </summary>
        Executed = 1,
        
        /// <summary>
        /// The step failed for unspecified reasons.
        /// </summary>
        FailureGeneric = 2,
        
        /// <summary>
        /// The step failed to execute because one or more arguments are incorrectly formatted.
        /// </summary>
        FailureParseArguments = 3,
        
        /// <summary>
        /// The step failed to execute because one or more of the arguments does not satisfy the test criteria.
        /// </summary>
        FailureInvalidArguments = 4,
        
        /// <summary>
        /// The application cannot perform the requested action at this time. One or more conditions required to perform this step was not met. The step was interrupted.
        /// </summary>
        FailureConditionsNotMet = 5,

        /// <summary>
        /// The step failed to execute due to an unhandled exception.
        /// </summary>
        Error = 6
    }
}