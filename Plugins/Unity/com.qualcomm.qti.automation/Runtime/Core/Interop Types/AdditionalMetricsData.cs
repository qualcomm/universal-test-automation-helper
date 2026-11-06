/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    [StructLayout(LayoutKind.Sequential)]
    internal struct AdditionalMetricsData
    {
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = Globals.MaxAdditionalPerformanceMetrics)]
        private ShortString[] _headers;

        [MarshalAs(UnmanagedType.ByValArray, SizeConst = Globals.MaxAdditionalPerformanceMetrics)]
        private ShortString[] _values;

        public AdditionalMetricsData(string[] headers, string[] values)
        {
            _headers = new ShortString[Globals.MaxAdditionalPerformanceMetrics];
            _values = new ShortString[Globals.MaxAdditionalPerformanceMetrics];
            
            for (int i = 0; i < headers.Length; i++)
            {
                _headers[i] = new ShortString { Text = headers[i] };
                _values[i] = new ShortString { Text = values[i] };
            }
        }

        [StructLayout(LayoutKind.Sequential)]
        private struct ShortString
        {
            [MarshalAs(UnmanagedType.ByValTStr, SizeConst = Globals.ShortStringSize)]
            public string Text;
        }
    }
}