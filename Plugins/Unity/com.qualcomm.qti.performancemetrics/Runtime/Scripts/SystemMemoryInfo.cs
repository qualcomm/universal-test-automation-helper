/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.PerformanceMetrics
{
    public struct SystemMemoryInfo
    {
        public long Used { get; }
        public long Available { get; }
        public long Capacity { get; }
        public long LowMemoryThreshold { get; }

        public SystemMemoryInfo(long used, long available, long capacity, long lowMemoryThreshold)
        {
            Used = used;
            Available = available;
            Capacity = capacity;
            LowMemoryThreshold = lowMemoryThreshold;
        }
    }
}
