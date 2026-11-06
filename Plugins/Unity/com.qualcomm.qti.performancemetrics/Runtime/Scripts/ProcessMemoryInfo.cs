/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.PerformanceMetrics
{
    public struct ProcessMemoryInfo
    {
        // Proportional set size (Private + Shared memory. Shared memory is scaled by process count) in Bytes
        public long Pss { get; }

        // Unique set size (Private memory) in Bytes
        public long UssTotal { get; }

        // Dirty private memory (Private memory not backed by disk, indicator of memory leaks) in Bytes
        public long UssDirty { get; }

        // Clean private memory (Private memory backed by disk, safe to evict) in Bytes
        public long UssClean { get; }

        // Resident set size peak (Private + Shared memory. Shared memory can be overestimated, not scaled by process count) in Bytes
        public long RssPeak { get; }

        public ProcessMemoryInfo(long pss, long ussTotal, long ussDirty, long ussClean, long rssPeak)
        {
            Pss = pss;
            UssTotal = ussTotal;
            UssDirty = ussDirty;
            UssClean = ussClean;
            RssPeak = rssPeak;
        }
    }
}
