/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Native P/Invoke structure mirroring <c>ACL_Argument</c>: a single key-value argument pair.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeArgument
    {
        /// <summary>Argument key.</summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Key;

        /// <summary>Argument value.</summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public string Value;
    }

    /// <summary>
    /// Native P/Invoke structure mirroring <c>ACL_Arguments</c>: a fixed-size array of key-value
    /// argument pairs together with the count of populated entries.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeArguments
    {
        /// <summary>Fixed-size array of argument pairs (capacity = <see cref="Globals.MaxArgumentsSize"/>).</summary>
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = Globals.MaxArgumentsSize)]
        public NativeArgument[] Arguments;

        /// <summary>Number of populated entries in <see cref="Arguments"/>.</summary>
        public int NumberOfArguments;
    }

    /// <summary>
    /// Native P/Invoke structure containing raw hook data marshalled from the automation core.
    /// Developers should use <see cref="HookData"/> instead, which wraps this with a parsed argument dictionary.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    internal readonly struct NativeHookData
    {
        /// <summary>
        /// The key with which the automation core intends to invoke a particular hook.
        /// </summary>
        public readonly HookKey HookKey;

        /// <summary>
        /// Structured arguments for the invoked hook, pre-parsed by the native layer.
        /// </summary>
        public readonly NativeArguments HookArguments;

        /// <summary>
        /// Optional user-defined label from the timeline JSON sequence item.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string Label;
    }
}
