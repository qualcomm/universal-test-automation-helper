/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Struct representing the result of the execution of an assertion.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public struct AssertionResult
    {
        /// <summary>
        /// Result of the assertion's execution. <see cref="ExecutionResultType.Executed"/> if the evaluation was carried out, regardless of Pass/Fail status.
        /// </summary>
        public ExecutionResultType ExecutionResultType;
        
        /// <summary>
        /// Result of the assertion's evaluation.
        /// </summary>
        public AssertionResultType AssertionResultType;

        /// <summary>
        /// <para>Arbitrary comment visible in the report. Use this field to provide key information such as reason for failure.</para>
        /// <para>Max length is 512; exceeding this limit will truncate the comment.</para>
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.LongStringSize)]
        public string Comment;

        public AssertionResult(ExecutionResultType executionResultType = ExecutionResultType.Pending, AssertionResultType assertionResultType = AssertionResultType.Passed, string comment = "")
        {
            ExecutionResultType = executionResultType;
            AssertionResultType = assertionResultType;
            Comment = comment;
        }
    }
}