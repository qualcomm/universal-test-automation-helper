/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.PerformanceMetrics
{
    public struct CpuUsageInfo
    {
        public long LifetimeCpuTicks { get; }
        public long LifetimeProcessTicks { get; }
        public float LifetimeUsage { get; }
        public long CpuTicks { get; }
        public long ProcessTicks { get; }
        public float Usage { get; }

        public CpuUsageInfo(long lifetimeCpuTicks, long lifetimeProcessTicks, float lifetimeUsage, long cpuTicks, long processTicks, float usage)
        {
            LifetimeCpuTicks = lifetimeCpuTicks;
            LifetimeProcessTicks = lifetimeProcessTicks;
            LifetimeUsage = lifetimeUsage;
            CpuTicks = cpuTicks;
            ProcessTicks = processTicks;
            Usage = usage;
        }
    }
}
