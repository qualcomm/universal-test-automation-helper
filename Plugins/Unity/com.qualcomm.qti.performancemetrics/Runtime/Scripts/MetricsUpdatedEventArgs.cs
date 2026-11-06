/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;

namespace Qualcomm.QTI.PerformanceMetrics
{
    public class MetricsUpdatedEventArgs : EventArgs
    {
        public MetricsUpdatedEventArgs(float fps, float fpsAverage, SystemMemoryInfo systemMemory, ProcessMemoryInfo processMemory, HardwareTemperatureInfo hardwareTemperature, CpuUsageInfo cpuUsage, DateTime dateTime, bool advancedMetricsSupported, bool isTemperatureSupported, bool isCpuUsageSupported)
        {
            Fps = fps;
            FpsAverage = fpsAverage;
            SystemMemory = systemMemory;
            ProcessMemory = processMemory;
            HardwareTemperature = hardwareTemperature;
            CpuUsage = cpuUsage;
            DateTime = dateTime;
            AdvancedMetricsSupported = advancedMetricsSupported;
            IsTemperatureSupported = isTemperatureSupported;
            IsCpuUsageSupported = isCpuUsageSupported;
        }

        public float Fps { get; }
        public float FpsAverage { get; }
        public SystemMemoryInfo SystemMemory { get; }
        public ProcessMemoryInfo ProcessMemory { get; }
        public HardwareTemperatureInfo HardwareTemperature { get; }
        public CpuUsageInfo CpuUsage { get; }
        public DateTime DateTime { get; }
        public bool AdvancedMetricsSupported { get; }
        public bool IsTemperatureSupported { get; }
        public bool IsCpuUsageSupported { get; }
    }
}
