/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Data for the currently active test step.
    /// All string fields are empty and Status is Waiting when no step is executing.
    /// Mirrors the native ACL_CurrentTestStepData struct.
    /// </summary>
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
    public struct CurrentTestStepData
    {
        /// <summary>
        /// Step alias — the action or assertion name as defined in the dictionary.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Name;

        /// <summary>
        /// Human-readable description of the step from the dictionary.
        /// Empty for delay steps.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Description;

        /// <summary>
        /// Raw hook data for this step, mirroring the native ACL_HookData struct.
        /// Use <see cref="HookData"/> for a parsed, user-friendly representation.
        /// </summary>
        internal NativeHookData NativeHookData;

        /// <summary>
        /// Current execution status of the step.
        /// </summary>
        public TestStepStatus Status;

        /// <summary>
        /// Hook data for this step, containing the hook key (controller/type),
        /// pre-parsed arguments as a dictionary, and the optional user-defined label.
        /// HookKey and Arguments are empty/zero for delay steps.
        /// </summary>
        public HookData HookData => new HookData(NativeHookData);
    }
}
