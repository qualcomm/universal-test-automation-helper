/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using Qualcomm.QTI.Automation.CoreLibrary;
using Qualcomm.QTI.PerformanceMetrics;
using UnityEngine;
using Application = UnityEngine.Application;

namespace Qualcomm.QTI.Automation
{
    /// <summary>
    /// Manager for the automation subsystem. Initializes the automation library and acts as the main entry-point for automation call-backs.
    /// </summary>
    public partial class AutomationManager : SingletonMonoBehaviour<AutomationManager>
    {
        /// <summary>
        /// Reference to MetricsProvider to submit performance data for reporting.
        /// </summary>
        [Tooltip("Reference to MetricsProvider to submit performance data for reporting.")]
        public MetricsProvider MetricsProvider;
        
        /// <summary>
        /// Get the automation settings.
        /// </summary>
        public AutomationSettings Settings => _settings;
        
        /// <summary>
        /// Gets the current output information where reports are being saved.
        /// This path can be used to save additional files alongside the automation reports.
        /// Works for both timeline reports and priority step reports.
        /// </summary>
        /// <returns>An <see cref="OutputInfo"/> structure containing the valid status and output path.</returns>
        public OutputInfo GetCurrentOutputInfo()
        {
            if (!EnsureInitialized())
            {
                return default;
            }
            return Core.GetCurrentOutputInfo();
        }

        /// <summary>
        /// Gets the list of available timelines from the configured timeline repository folder.
        /// Each entry contains the filename, display name, description and estimated time parsed from the timeline JSON metadata block.
        /// Pass <see cref="TimelineInfo.FileName"/> directly to <see cref="StartTimeline"/> to start a timeline.
        /// </summary>
        /// <returns>Array of <see cref="TimelineInfo"/> entries found in the timeline repository.</returns>
        public TimelineInfo[] GetAvailableTimelines()
        {
            if (!EnsureInitialized())
            {
                return System.Array.Empty<TimelineInfo>();
            }
            return Core.GetAvailableTimelines().GetTimelines();
        }

        /// <summary>
        /// Returns whether the MANAGE_EXTERNAL_STORAGE permission is granted.
        /// Always returns true on non-Android platforms or in the Unity Editor.
        /// </summary>
        public bool IsManageExternalStoragePermissionGranted()
        {
#if UNITY_ANDROID && !UNITY_EDITOR
            using var coreAPI = new UnityEngine.AndroidJavaClass("com.qualcomm.qti.automation.CoreAPI");
            return coreAPI.CallStatic<bool>("isManageExternalStoragePermissionGranted");
#else
            return true;
#endif
        }

        /// <summary>
        /// Launches the system settings screen to let the user grant MANAGE_EXTERNAL_STORAGE.
        /// Returns false if the permission is already granted or on non-Android platforms.
        /// </summary>
        public bool LaunchIntentManageExternalStoragePermission()
        {
#if UNITY_ANDROID && !UNITY_EDITOR
            using var coreAPI = new UnityEngine.AndroidJavaClass("com.qualcomm.qti.automation.CoreAPI");
            using var unityPlayer = new UnityEngine.AndroidJavaClass("com.unity3d.player.UnityPlayer");
            using var activity = unityPlayer.GetStatic<UnityEngine.AndroidJavaObject>("currentActivity");
            return coreAPI.CallStatic<bool>("launchIntentManageExternalStoragePermission", activity);
#else
            return false;
#endif
        }

        /// <summary>
        /// Starts a timeline with the given filename.
        /// Use <see cref="GetAvailableTimelines"/> to retrieve the list of available timelines,
        /// then pass <see cref="TimelineInfo.FileName"/> directly to this method.
        /// </summary>
        /// <param name="timelineFilename">Filename of the timeline to start, including extension, relative to the configured timeline repository folder.</param>
        /// <returns>True if the timeline was started successfully, false otherwise.</returns>
        public bool StartTimeline(string timelineFilename)
        {
            if (!EnsureInitialized())
            {
                return false;
            }
            return Core.StartTimeline(timelineFilename);
        }

        /// <summary>
        /// Pauses the active timeline execution.
        /// The current test step is preserved and will resume from its current state when resumed.
        /// Elapsed time and timeout counters are frozen while paused.
        /// </summary>
        /// <returns>True if the timeline was successfully paused, false if no timeline is running or it is already paused.</returns>
        public bool PauseTimeline()
        {
            if (!EnsureInitialized())
            {
                return false;
            }
            return Core.PauseTimeline();
        }

        /// <summary>
        /// Resumes a previously paused timeline execution.
        /// </summary>
        /// <returns>True if the timeline was successfully resumed, false if no timeline is running or it is not paused.</returns>
        public bool ResumeTimeline()
        {
            if (!EnsureInitialized())
            {
                return false;
            }
            return Core.ResumeTimeline();
        }

        /// <summary>
        /// Cancels the active timeline execution.
        /// Stops the current step, clears all pending steps and sequences, and fires the FinishedTimeline callback.
        /// </summary>
        /// <returns>True if a timeline was cancelled, false if no timeline was in progress.</returns>
        public bool CancelTimeline()
        {
            if (!EnsureInitialized())
            {
                return false;
            }
            return Core.CancelTimeline();
        }

        /// <summary>
        /// Gets the current timeline execution status.
        /// When <see cref="AutomationSettings.PollTimelineStatus"/> is true, returns the value
        /// cached during the last Update()
        /// </summary>
        /// <returns><see cref="TimelineStatus"/> snapshot of the current execution state.</returns>
        public TimelineStatus GetTimelineStatus()
        {
            if (!EnsureInitialized())
            {
                return default;
            }
            return _cachedTimelineStatus ?? Core.GetTimelineStatus();
        }
        
#if UNITY_EDITOR
        /// <summary>
        /// Timeline name to attempt to launch from the editor. Should be placed in the .../Timelines folder matching your Automation > General Settings.
        /// </summary>
        [Tooltip("Timeline name to attempt to launch from the editor. Should be placed in the .../Timelines folder matching your Automation > General Settings.")]
        public string DebugTimelineName = string.Empty;
#endif
        
        [Tooltip("Serialised AutomationSettings object, typically found in 'Assets/Settings/Automation'")]
        [SerializeField] private AutomationSettings _settings;

        private bool _isInitialized;

        /// <summary>
        /// Runtime override for <see cref="AutomationSettings.ExitWhenFinished"/>.
        /// Initialized from settings on first initialization; can be changed at any time
        /// </summary>
        public bool ExitWhenFinished = true;

        /// <summary>
        /// Cached timeline status, updated every frame when
        /// <see cref="AutomationSettings.PollTimelineStatus"/> is true.
        /// Null when polling is disabled.
        /// </summary>
        private TimelineStatus? _cachedTimelineStatus;

        public override void Awake()
        {
            base.Awake();
            DontDestroyOnLoad(gameObject);
        }

        private void Start()
        {
            EnsureInitialized();
        }

        /// <summary>
        /// Initializes the automation core if it has not been initialized yet.
        /// Called automatically from <see cref="Start"/>, but also invoked by any public API
        /// method so that callers whose own <c>Start</c> runs before this component's
        /// <c>Start</c> still get a fully initialized core.
        /// </summary>
        /// <returns>
        /// <c>true</c> if the core is initialized (or was already initialized); <c>false</c> if
        /// initialization could not proceed (missing settings or permission not yet granted).
        /// When <c>false</c> is returned due to a missing permission the component is <b>not</b>
        /// destroyed — callers can retry after the user grants the permission.
        /// </returns>
        private bool EnsureInitialized()
        {
            if (_isInitialized)
            {
                return true;
            }

            if (_settings == null)
            {
                Debug.LogWarning("[AutomationManager] No AutomationSettings asset assigned, automation is disabled.");
                Destroy(this);
                return false;
            }

#if UNITY_ANDROID && !UNITY_EDITOR
            if (!IsManageExternalStoragePermissionGranted())
            {
                Debug.LogError("[AutomationManager] MANAGE_EXTERNAL_STORAGE permission is not granted. " +
                               "Automation cannot initialize. Call LaunchIntentManageExternalStoragePermission() " +
                               "to open the system settings screen, then retry.");
                return false;
            }
#endif

            TestAutomationSettingsPaths settingsPaths = new TestAutomationSettingsPaths(
                _settings.RootRelativePath,
                _settings.DictionaryRepositoryRelativePath,
                _settings.TimelineRepositoryRelativePath,
                _settings.TestOutputRelativePath
                );

            TestAutomationSettings settings = new TestAutomationSettings(
                _settings.ApplicationId,
                Application.version,
                settingsPaths,
                _settings.UserDocumentDirAsRootForWindows,
                _settings.EnableReporting,
                _settings.ReportFormatCulture,
                _settings.UseSemicolonSeparator,
                _settings.MinLogVerbosityLevel
                );

            Debug.Log("[AutomationManager] Registering delegates...");
            Core.RegisterStartedTimelineDelegate(OnStartedTimeline);
            Core.RegisterFinishedTimelineDelegate(OnFinishedTimeline);
            Core.RegisterStartedSequenceDelegate(OnStartedSequence);
            Core.RegisterFinishedSequenceDelegate(OnFinishedSequence);
            Core.RegisterTestStepFinishedDelegate(OnTestStepFinished);

            // Register global action and assertion handler
            HookKey hookKey = HookKey.Null;
            Core.RegisterPlayActionDelegate(ref hookKey, HandlerManager.OnPlayAction);
            Core.RegisterCheckAssertionDelegate(ref hookKey, HandlerManager.OnCheckAssertion);

            // Initialize will start automatically timeline if app started with timeline parameter
            Debug.Log("[AutomationManager] Initializing automation core...");
            Core.Initialize(ref settings);

            MetricsProvider.OnMetricsUpdatedEvent += OnMetricsUpdated;

            ExitWhenFinished = _settings.ExitWhenFinished;
            _isInitialized = true;
            return true;
        }

        private void Update()
        {
            if (!_isInitialized)
            {
                return;
            }

            Core.Update(Time.deltaTime);

            // Poll timeline status every frame if enabled, so GetTimelineStatus() is zero-cost.
            if (_settings.PollTimelineStatus)
            {
                _cachedTimelineStatus = Core.GetTimelineStatus();
            }
        }

        private void OnDestroy()
        {
            if (!_isInitialized)
            {
                return;
            }
            
            Debug.Log("[AutomationManager] Unregistering delegates...");

            HookKey hookKey = HookKey.Null;
            Core.UnregisterPlayActionDelegate(ref hookKey);
            Core.UnregisterCheckAssertionDelegate(ref hookKey);

            MetricsProvider.OnMetricsUpdatedEvent -= OnMetricsUpdated;
        }

        private void OnMetricsUpdated(object sender, MetricsUpdatedEventArgs args)
        {
            if (!_isInitialized)
            {
                return;
            }
            
            MetricsData metricsData = new MetricsData
            {
                FramesPerSecond = args.Fps,
                FramesPerSecondAverage = args.FpsAverage
            };
            AdditionalMetricsData additionalMetricsData = new AdditionalMetricsData(
                new []
                {
                    "Memory (MB)"
                },
                new []
                {
                    (args.ProcessMemory.Pss / (1024*1024)).ToString()
                });
            
            Core.SubmitPerformanceMetrics(ref metricsData, additionalMetricsData);
        }
    }
}
