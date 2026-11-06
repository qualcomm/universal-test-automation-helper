/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Struct representing output information, such as where automation reports are being saved on device.
    /// </summary>
    [StructLayout(LayoutKind.Sequential)]
    public struct OutputInfo
    {
        /// <summary>
        /// Flag indicating if could obtain valid output path.
        /// </summary>
        [MarshalAs(UnmanagedType.I1)]
        public bool ValidOutputPath;

        /// <summary>
        /// <para>Path where reports are saved.</para>
        /// <para>This path can be used by integrating applications to save additional files (such as screenshots) alongside the automation reports.</para>
        /// </summary>
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.LongStringSize)]
        public string OutputPath;

        public OutputInfo(bool validOutputPath = false, string outputPath = "")
        {
            ValidOutputPath = validOutputPath;
            OutputPath = outputPath;
        }
    }
}
