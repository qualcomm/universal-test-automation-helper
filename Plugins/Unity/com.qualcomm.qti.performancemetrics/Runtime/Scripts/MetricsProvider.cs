/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using UnityEngine;
using UnityEngine.Profiling;
using Debug = UnityEngine.Debug;

namespace Qualcomm.QTI.PerformanceMetrics
{
    public class MetricsProvider : MonoBehaviour
    {
        public delegate void MetricsUpdatedEventHandler(object sender, MetricsUpdatedEventArgs args);
        public event MetricsUpdatedEventHandler OnMetricsUpdatedEvent;

        public float UpdateFrequencyInSeconds;
        public bool UseAndroidPerformanceMetrics;

        public bool IsCpuUsageSupported => _isCpuUsageSupported;
        public bool IsTemperatureSupported => _isTemperatureSupported;
        
        private AndroidJavaObject _activity;

        private bool _preferAdvancedMetrics;
        private bool _forceAdvancedMetrics;
        private bool _advancedMetrics;
        private bool _isCpuUsageSupported;
        private bool _isTemperatureSupported;
        private int _appPid;

        private long _lastCpuLifetimeTicks;
        private CpuUsageInfo _lastCpuUsage;
        private HardwareTemperatureInfo _lastHardwareTemperature;
        private long _lastProcessLifetimeTicks;
        private ProcessMemoryInfo _lastProcessMemory;

        private SystemMemoryInfo _lastSystemMemory;
        private AndroidJavaObject _performanceMetrics;
        private bool _canUseAndroidPerformanceMetrics;
        private Process _process;
        private float _updateTimer;
        private List<float> _fpsHistory;
        private float _lastFps;
        private float _lastFpsAverage;

        private void Start()
        {
            _updateTimer = 0;

            if (UseAndroidPerformanceMetrics)
            {
#if UNITY_ANDROID && !UNITY_EDITOR
                _activity = new AndroidJavaClass("com.unity3d.player.UnityPlayer").GetStatic<AndroidJavaObject>("currentActivity");
                _performanceMetrics = new AndroidJavaClass("com.qualcomm.snapdragon.spaces.serviceshelper.PerformanceMetrics");

                if (_performanceMetrics != null)
                {
                    _canUseAndroidPerformanceMetrics = true;
                    _isTemperatureSupported = _performanceMetrics.CallStatic<bool>("IsTemperatureSupported", new object[] { });
                    _isCpuUsageSupported = _performanceMetrics.CallStatic<bool>("IsCpuStatsSupported", new object[] { });
                }
                else
                {
                    _canUseAndroidPerformanceMetrics = false;
                }
#endif
            }

            _process = Process.GetCurrentProcess();
            _appPid = _process.Id;
            _fpsHistory = new List<float>();

#if !UNITY_EDITOR
                Debug.Log("[Metrics Provider] Performance Metrics available:\n" +
                $"- PID: {_appPid}\n" +
                $"- Hardware Temperature: {(_isTemperatureSupported ? "SUPPORTED" : "UNSUPPORTED")}\n" +
                $"- CPU Load: {(_isCpuUsageSupported ? "SUPPORTED" : "UNSUPPORTED")}\n");
#endif
        }

        private void Update()
        {
            _fpsHistory.Add(1f / Time.unscaledDeltaTime);

            _updateTimer -= Time.unscaledDeltaTime;
            if (_updateTimer < 0)
            {
                UpdateMetrics();
                _updateTimer = UpdateFrequencyInSeconds;
            }
        }

        public void SetPreferAdvancedMetrics(bool advancedMetrics)
        {
            _preferAdvancedMetrics = advancedMetrics;
            _advancedMetrics = _forceAdvancedMetrics || _preferAdvancedMetrics;
        }

        public void SetForceAdvancedMetrics(bool advancedMetrics)
        {
            _forceAdvancedMetrics = advancedMetrics;
            _advancedMetrics = _forceAdvancedMetrics || _preferAdvancedMetrics;
        }

        private void UpdateMetrics()
        {
            _process.Refresh();
            UpdateFps();
            UpdateSystemMemoryUsage();
            UpdateProcessMemoryUsage();
            UpdateCpuTemperature();
            UpdateCpuUsage();

            OnMetricsUpdatedEvent?.Invoke(this, new MetricsUpdatedEventArgs(
                _lastFps,
                _lastFpsAverage,
                _lastSystemMemory,
                _lastProcessMemory,
                _lastHardwareTemperature,
                _lastCpuUsage,
                DateTime.Now,
                _advancedMetrics && _canUseAndroidPerformanceMetrics,
                _isTemperatureSupported && _advancedMetrics,
                _isCpuUsageSupported && _advancedMetrics
            ));
        }

        private void UpdateFps()
        {
            _lastFps = _fpsHistory.Last();
            _lastFpsAverage = _fpsHistory.Average();
            _fpsHistory.Clear();
        }

        private void UpdateCpuUsage()
        {
            if (!_advancedMetrics || !_canUseAndroidPerformanceMetrics)
            {
                return;
            }

#if UNITY_ANDROID && !UNITY_EDITOR
            if (!_isCpuUsageSupported)
            {
                return;
            }
            var cpuTicks = _performanceMetrics.CallStatic<long>("GetSystemCpuTicksTotal", new object[] { _activity });
            var processTicks = _performanceMetrics.CallStatic<long>("GetProcessCpuTicksTotal", new object[] { _activity, _appPid, true });
            if (processTicks == 0)
                return;
            var cpuDelta = cpuTicks - _lastCpuLifetimeTicks;
            var processDelta = processTicks - _lastProcessLifetimeTicks;
            _lastCpuLifetimeTicks = cpuTicks;
            _lastProcessLifetimeTicks = processTicks;

            _lastCpuUsage = new CpuUsageInfo(
                _lastCpuLifetimeTicks,
                _lastProcessLifetimeTicks,
                _lastProcessLifetimeTicks / _lastCpuLifetimeTicks,
                cpuDelta,
                processDelta,
                processDelta / cpuDelta
            );
#endif
        }

        private void UpdateCpuTemperature()
        {
            if (!_advancedMetrics || !_canUseAndroidPerformanceMetrics)
            {
                return;
            }

#if UNITY_ANDROID && !UNITY_EDITOR
            if (!_isTemperatureSupported)
            {
                return;
            }
            // 'thermal_zone2' typically corresponds with CPU package hardwareTemperature
            var cpuTemperature = _performanceMetrics.CallStatic<float>("GetTemperatureFromZone", new object[] { 2 });
            _lastHardwareTemperature = new HardwareTemperatureInfo(cpuTemperature);
#endif
        }

        private void UpdateProcessMemoryUsage()
        {
            if (!_advancedMetrics || !_canUseAndroidPerformanceMetrics)
            {
                _lastProcessMemory = new ProcessMemoryInfo(Profiler.GetTotalReservedMemoryLong(), 0, 0, 0, 0);
                return;
            }

#if UNITY_ANDROID && !UNITY_EDITOR
            // GetProcessMemorySnapshot returns a snapshot of the process memory usage in the form of an array, in KB
            // out[0]: Pss      - Proportional set size (Private + Shared memory. Shared memory is scaled by process count)
            // out[1]: UssTotal - Unique set size (Private memory)
            // out[2]: UssDirty - Dirty private memory (Private memory not backed by disk, indicator of memory leaks)
            // out[3]: UssClean - Clean private memory (Private memory backed by disk, safe to evict)
            // out[4]: RssPeak  - Resident set size peak (Private + Shared memory. Shared memory can be overestimated, not scaled by process count)
            var processMemoryUsage = _performanceMetrics.CallStatic<int[]>("GetProcessMemorySnapshot", new object[] { _activity, _appPid });
            if (processMemoryUsage == null)
            {
                return;
            }
            _lastProcessMemory = new ProcessMemoryInfo(
                processMemoryUsage[0] * 1024,
                processMemoryUsage[1] * 1024,
                processMemoryUsage[2] * 1024,
                processMemoryUsage[3] * 1024,
                processMemoryUsage[4] * 1024
            );
#endif
        }

        private void UpdateSystemMemoryUsage()
        {
            if (!_advancedMetrics || !_canUseAndroidPerformanceMetrics)
            {
                _lastSystemMemory = new SystemMemoryInfo(0, 0, (long) SystemInfo.systemMemorySize * (1024 * 1024), 0);
                return;
            }

#if UNITY_ANDROID && !UNITY_EDITOR
            // GetSystemMemorySnapshot returns a snapshot of the system memory usage in the form of an array, in Bytes
            // out[0]: TotalMem - System's memory capacity, in Bytes
            // out[1]: AvailMem - System's available, in Bytes
            // out[2]: Threshold - System's memory threshold to consider low-memory, in Bytes
            var systemMemorySnapshot = _performanceMetrics.CallStatic<long[]>("GetSystemMemorySnapshot", new object[] { _activity });
            var totalMem = systemMemorySnapshot[0];
            var availMem = systemMemorySnapshot[1];
            var threshold = systemMemorySnapshot[2];
            var usedMem = totalMem - availMem;

            _lastSystemMemory = new SystemMemoryInfo(
                usedMem,
                availMem,
                totalMem,
                threshold
            );
#endif
        }
    }
}
