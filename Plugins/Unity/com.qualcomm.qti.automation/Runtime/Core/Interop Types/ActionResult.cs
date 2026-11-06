/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Struct representing the result of the execution of an action.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public struct ActionResult
    {
        /// <summary>
        /// Result of the action's execution.
        /// </summary>
        public ExecutionResultType ExecutionResultType;

        /// <summary>
        /// <para>Arbitrary comment visible in the report. Use this field to provide key information such as reason for failure.</para>
        /// <para>Max length is 512; exceeding this limit will truncate the comment.</para>
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.LongStringSize)]
        public string Comment;

        public ActionResult(ExecutionResultType executionResultType = ExecutionResultType.Pending, string comment = "")
        {
            ExecutionResultType = executionResultType;
            Comment = comment;
        }
    }
}