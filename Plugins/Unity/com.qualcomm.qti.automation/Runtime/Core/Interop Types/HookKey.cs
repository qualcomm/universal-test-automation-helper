/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Structure describing the automation hook for a particular handler.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public readonly struct HookKey
    {
        /// <summary>
        /// Null-representation of a HookKey.
        /// </summary>
        public static HookKey Null => new(string.Empty, string.Empty);

        /// <summary>
        /// Name of the targeted TestController.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string Controller;
        
        /// <summary>
        /// Name of the function type targeted within the TestController.
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
        public readonly string Type;

        public HookKey(string controller, string type)
        {
            Controller = controller;
            Type = type;
        }
    }
}