/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.PerformanceMetrics
{
    public struct HardwareTemperatureInfo
    {
        public float CpuTemperature { get; }

        public HardwareTemperatureInfo(float cpuTemperature)
        {
            CpuTemperature = cpuTemperature;
        }
    }
}
