/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Runtime.InteropServices;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
	[StructLayout(LayoutKind.Sequential)]
	internal struct MetricsData
	{
		public float FramesPerSecond;
		
		public float FramesPerSecondAverage;

		public MetricsData(float framesPerSecond, float framesPerSecondAverage)
		{
			FramesPerSecond = framesPerSecond;
			FramesPerSecondAverage = framesPerSecondAverage;
		}
	}
}