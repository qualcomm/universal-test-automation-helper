/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Data for a test step (action, assertion, or delay) that has finished execution.
    /// Mirrors the native ACL_TestStepFinishedData struct.
    /// </summary>
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
    public struct TestStepFinishedData
    {
        /// <summary>
        /// Type of the test step that finished (Action, Assertion, or Delay).
        /// </summary>
        public TestStepType Type;

        /// <summary>
        /// Raw hook data for this step, mirroring the native ACL_HookData struct.
        /// Use <see cref="HookData"/> for a parsed, user-friendly representation.
        /// </summary>
        internal NativeHookData NativeHookData;

        /// <summary>
        /// Flag indicating whether the test step finished successfully.
        /// </summary>
        [MarshalAs(UnmanagedType.I1)]
        public bool HasSuccess;

        /// <summary>
        /// Comment regarding the test step result.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.LongStringSize)]
        public string Comment;

        /// <summary>
        /// Hook data for this step, containing the hook key (controller/type),
        /// pre-parsed arguments as a dictionary, and the optional user-defined label.
        /// </summary>
        public HookData HookData => new HookData(NativeHookData);
    }
}