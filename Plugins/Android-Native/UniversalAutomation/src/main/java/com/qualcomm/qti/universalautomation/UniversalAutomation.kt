/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.universalautomation

/**
 * Core API for Universal Automation.
 * Provides JNI bindings to the AutomationCoreLibrary native library.
 */
object UniversalAutomation {

    init {
        System.loadLibrary("AutomationCoreLibrary")
        System.loadLibrary("UniversalAutomationWrapper")
    }

    // ========================================
    // PUBLIC API
    // ========================================

    /**
     * Returns whether the MANAGE_EXTERNAL_STORAGE permission is granted.
     * Always returns true on non-Android platforms or in the Unity Editor.
     */
    fun isManageExternalStoragePermissionGranted(): Boolean {
        return try {
            val coreAPIClass = Class.forName("com.qualcomm.qti.automation.CoreAPI")
            val method = coreAPIClass.getMethod("isManageExternalStoragePermissionGranted")
            method.invoke(null) as Boolean
        } catch (e: Exception) {
            android.util.Log.w("UniversalAutomation", "[UniversalAutomation::isManageExternalStoragePermissionGranted] Could not check permission: ${e.message}")
            true
        }
    }

    /**
     * Launches the system settings screen to let the user grant MANAGE_EXTERNAL_STORAGE.
     * Returns false if the permission is already granted or if the intent could not be launched.
     * @param context    Activity or Application context used to launch the intent.
     */
    fun launchIntentManageExternalStoragePermission(context: android.content.Context): Boolean {
        try {
            val coreAPIClass = Class.forName("com.qualcomm.qti.automation.CoreAPI")
            val method = coreAPIClass.getMethod("launchIntentManageExternalStoragePermission", Class.forName("android.content.Context"))
            return method.invoke(null, context) as Boolean
        } catch (e: Exception) {
            android.util.Log.w("UniversalAutomation", "[UniversalAutomation::launchIntentManageExternalStoragePermission] Could not launch intent: ${e.message}")
            return false
        }
    }

    /**
     * Initialize the automation system with configuration settings.
     * @param settings    Configuration settings for initialization.
     * @return True if initialization was successful, false otherwise.
     */
    fun initialize(settings: AutomationSettings): Boolean {
        if (!isManageExternalStoragePermissionGranted()) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::initialize] MANAGE_EXTERNAL_STORAGE permission is not granted. " +
                    "Automation cannot initialize. Call launchIntentManageExternalStoragePermission() " +
                    "to open the system settings screen, then retry.")
            return false
        }
        _pollTimelineStatus = settings.pollTimelineStatus
        _exitWhenFinished = settings.exitWhenFinished
        val result = initializeNative(
            settings.appId,
            settings.appVersion,
            settings.rootFolder,
            settings.dictionaryRepository,
            settings.timelineRepository,
            settings.outputFolder,
            settings.enableReporting,
            settings.reportFormatCulture,
            settings.useSemicolonSeparator,
            settings.minLogVerbosityLevel.value
        )
        if (result) {
            _isInitialized = true
            startPerformanceReport()
        }
        return result
    }

    /**
     * Sets whether the application should quit automatically when the timeline finishes.
     * Defaults to the value configured in [AutomationSettings.exitWhenFinished].
     */
    fun setExitWhenFinished(value: Boolean) {
        _exitWhenFinished = value
    }

    /**
     * Start a timeline with the given filename.
     * @param timelineFilename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
     * Use [getAvailableTimelines] to retrieve the list of valid filenames.
     * @return True if the timeline was started successfully, false otherwise.
     */
    fun startTimeline(timelineFilename: String): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::startTimeline] Not initialized. Call initialize() first."); return false }
        if (timelineFilename.isEmpty()) { return false }
        return startTimelineNative(timelineFilename)
    }

    /**
     * Update the automation system. Should be called every frame.
     * @param deltaTime    Time elapsed since the last update, in seconds.
     */
    fun update(deltaTime: Float) {
        if (!_isInitialized) { return }
        performanceMetricsTracker?.update()
        updateNative(deltaTime)
        if (_pollTimelineStatus) {
            _cachedTimelineStatus = getTimelineStatusNative()
        }
    }

    /**
     * Register a specific action handler for a controller and type.
     * @param controller   Controller name.
     * @param type         Action type.
     * @param handler      Lambda that handles the action, receiving a [HookData] with pre-parsed arguments.
     * @return True if registration was successful, false if already registered.
     */
    fun registerAction(
        controller: String,
        type: String,
        handler: (HookData) -> ActionResult
    ): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::registerAction] Not initialized. Call initialize() first."); return false }
        val callback = object {
            fun invoke(arguments: Map<String, String>, label: String): ActionResult {
                return handler(HookData(controller, type, arguments, label))
            }
        }
        return registerPlayActionDelegate(controller, type, callback)
    }

    /**
     * Register a specific assertion handler for a controller and type.
     * @param controller   Controller name.
     * @param type         Assertion type.
     * @param handler      Lambda that handles the assertion, receiving a [HookData] with pre-parsed arguments.
     * @return True if registration was successful, false if already registered.
     */
    fun registerAssertion(
        controller: String,
        type: String,
        handler: (HookData) -> AssertionResult
    ): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::registerAssertion] Not initialized. Call initialize() first."); return false }
        val callback = object {
            fun invoke(arguments: Map<String, String>, label: String): AssertionResult {
                return handler(HookData(controller, type, arguments, label))
            }
        }
        return registerCheckAssertionDelegate(controller, type, callback)
    }

    /**
     * Unregister a specific action handler.
     * @param controller    Controller name.
     * @param type          Action type.
     */
    fun unregisterAction(controller: String, type: String) {
        unregisterPlayActionDelegate(controller, type)
    }

    /**
     * Unregister a specific assertion handler.
     * @param controller    Controller name.
     * @param type          Assertion type.
     */
    fun unregisterAssertion(controller: String, type: String) {
        unregisterCheckAssertionDelegate(controller, type)
    }

    /**
     * Gets the current output information where reports are being saved.
     * This path can be used by integrating applications to save additional files
     * alongside the automation reports. Works for both timeline reports and command-line reports.
     * @return Output information containing active status and output path.
     */
    fun getCurrentOutputInfo(): OutputInfo {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::getCurrentOutputInfo] Not initialized. Call initialize() first."); return OutputInfo(false, "") }
        return getCurrentOutputInfoNative()
    }

    /**
     * Gets the list of available timelines from the configured timeline repository.
     * @return List of TimelineInfo entries for each valid timeline found.
     */
    fun getAvailableTimelines(): List<TimelineInfo> {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::getAvailableTimelines] Not initialized. Call initialize() first."); return emptyList() }
        return getAvailableTimelinesNative()
    }

    /**
     * Pauses the active timeline execution.
     * The current test step is preserved and will resume from its current state when resumed.
     * @return True if successfully paused, false if no timeline is running or already paused.
     */
    fun pauseTimeline(): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::pauseTimeline] Not initialized. Call initialize() first."); return false }
        return pauseTimelineNative()
    }

    /**
     * Resumes a previously paused timeline execution.
     * @return True if successfully resumed, false if no timeline is running or not paused.
     */
    fun resumeTimeline(): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::resumeTimeline] Not initialized. Call initialize() first."); return false }
        return resumeTimelineNative()
    }

    /**
     * Cancels the active timeline execution.
     * Stops the current step, clears all pending steps and sequences, and fires the finished callback.
     * @return True if a timeline was cancelled, false if no timeline was in progress.
     */
    fun cancelTimeline(): Boolean {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::cancelTimeline] Not initialized. Call initialize() first."); return false }
        return cancelTimelineNative()
    }

    /**
     * Gets the current timeline execution status.
     * When [AutomationSettings.pollTimelineStatus] is true, returns the value cached during
     * the last [update] call at no extra native-call cost.
     * When polling is disabled, calls the native API directly.
     * @return [TimelineStatus] snapshot of the current execution state.
     */
    fun getTimelineStatus(): TimelineStatus {
        if (!_isInitialized) { android.util.Log.w("UniversalAutomation", "[UniversalAutomation::getTimelineStatus] Not initialized. Call initialize() first."); return TimelineStatus() }
        return _cachedTimelineStatus ?: getTimelineStatusNative()
    }

    // ========================================
    // PUBLIC EVENT LISTENERS
    // ========================================

    /** Listener called when a timeline is started */
    var onStartedTimelineListener: ((String) -> Unit)? = null

    /** Listener called when a timeline is finished, with reason and comment */
    var onFinishedTimelineListener: ((String, ETimelineFinishedReason, String) -> Unit)? = null

    /** Listener called when a sequence is started */
    var onStartedSequenceListener: ((String) -> Unit)? = null

    /** Listener called when a sequence is finished */
    var onFinishedSequenceListener: ((String) -> Unit)? = null

    /** Listener called when a test step (action, assertion, or delay) has finished. */
    var onTestStepFinishedListener: ((TestStepFinishedData) -> Unit)? = null

    // ========================================
    // INTERNAL AND PRIVATE FUNCTIONS AND VARS
    // ========================================

    /**
     * Called from native when a timeline is started.
     */
    fun onStartedTimeline(timelineName: String) {
        try {
            onStartedTimelineListener?.invoke(timelineName)
        } catch (e: Exception) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::onStartedTimeline] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
        }
    }

    /**
     * Called from native when a timeline is finished.
     * @param timelineName     Name of the finished timeline.
     * @param finishedReason   ACL_ETimelineFinishedReason ordinal (0=Success, 1=Abort, 2=Cancel).
     * @param comment          Optional comment describing the finish cause.
     */
    fun onFinishedTimeline(timelineName: String, finishedReason: Int, comment: String) {
        val reason = ETimelineFinishedReason.fromInt(finishedReason)
        if (reason == ETimelineFinishedReason.SUCCESS) {
            android.util.Log.i("UniversalAutomation", "[UniversalAutomation::onFinishedTimeline] Timeline finished with Success")
        } else {
            android.util.Log.i("UniversalAutomation", "[UniversalAutomation::onFinishedTimeline] Timeline finished with Abort/Cancel - $comment")
        }
        try {
            onFinishedTimelineListener?.invoke(timelineName, reason, comment)
        } catch (e: Exception) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::onFinishedTimeline] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
        }
        if (_exitWhenFinished) {
            if (reason == ETimelineFinishedReason.SUCCESS) {
                android.os.Process.killProcess(android.os.Process.myPid())
            } else {
                android.os.Process.killProcess(android.os.Process.myPid())
            }
        }
    }

    /**
     * Called from native when a sequence is started.
     */
    fun onStartedSequence(sequenceName: String) {
        try {
            onStartedSequenceListener?.invoke(sequenceName)
        } catch (e: Exception) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::onStartedSequence] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
        }
    }

    /**
     * Called from native when a sequence is finished.
     */
    fun onFinishedSequence(sequenceName: String) {
        try {
            onFinishedSequenceListener?.invoke(sequenceName)
        } catch (e: Exception) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::onFinishedSequence] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
        }
    }

    /**
     * Called from native when a test step (action, assertion, or delay) has finished.
     * @param typeOrdinal   ACL_ETestStepType ordinal (0=Action, 1=Assertion, 2=Delay).
     * @param controller    Hook controller identifier.
     * @param type          Hook type identifier.
     * @param arguments     Pre-parsed hook arguments.
     * @param label         Optional user-defined label from the timeline JSON sequence item.
     * @param hasSuccess    Whether the test step finished successfully.
     * @param comment       Comment regarding the test step result.
     */
    fun onTestStepFinished(
        typeOrdinal: Int,
        controller: String,
        type: String,
        arguments: Map<String, String>,
        label: String,
        hasSuccess: Boolean,
        comment: String
    ) {
        val data = TestStepFinishedData(
            type = ETestStepType.fromInt(typeOrdinal),
            hookData = HookData(controller, type, arguments, label),
            hasSuccess = hasSuccess,
            comment = comment
        )
        try {
            onTestStepFinishedListener?.invoke(data)
        } catch (e: Exception) {
            android.util.Log.e("UniversalAutomation", "[UniversalAutomation::onTestStepFinished] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
        }
    }

    /** Whether the automation system has been successfully initialized via [initialize]. */
    private var _isInitialized: Boolean = false

    /** Whether to poll timeline status every [update] frame. Set from [AutomationSettings]. */
    private var _pollTimelineStatus: Boolean = true

    /**
     * Runtime override for [AutomationSettings.exitWhenFinished].
     * Initialized from settings on [initialize]; can be changed at any time via [setExitWhenFinished].
     */
    private var _exitWhenFinished: Boolean = true

    /** Cached timeline status, updated every frame when [_pollTimelineStatus] is true. */
    private var _cachedTimelineStatus: TimelineStatus? = null

    /** Timer object for performance metrics calls to submit in Universal Automation. */
    private var performanceMetricsTracker: PerformanceMetricsTracker? = null

    /**
     * Start performance metrics reporting (called automatically after initialization).
     */
    internal fun startPerformanceReport() {
        if (performanceMetricsTracker == null) {
            performanceMetricsTracker = PerformanceMetricsTracker()
            performanceMetricsTracker?.metricsSubmitter = { currentFps, averageFps ->
                submitPerformanceMetrics(currentFps, averageFps)
            }
        }
        performanceMetricsTracker?.start()
    }

    /**
     * Stop performance metrics reporting.
     */
    internal fun stopPerformanceReport() {
        performanceMetricsTracker?.stop()
        performanceMetricsTracker = null
    }

    private external fun startTimelineNative(timelineName: String): Boolean

    private external fun initializeNative(
        appId: String,
        appVersion: String,
        rootFolder: String,
        dictionaryRepository: String,
        timelineRepository: String,
        outputFolder: String,
        enableReporting: Boolean,
        reportFormatCulture: String,
        useSemicolonSeparator: Boolean,
        minLogVerbosityLevel: Int
    ): Boolean

    private external fun updateNative(deltaTime: Float)

    private external fun submitPerformanceMetrics(fps: Float, averageFps: Float)

    private external fun registerPlayActionDelegate(
        controller: String,
        type: String,
        callback: Any
    ): Boolean

    private external fun registerCheckAssertionDelegate(
        controller: String,
        type: String,
        callback: Any
    ): Boolean

    private external fun unregisterPlayActionDelegate(
        controller: String,
        type: String
    )

    private external fun unregisterCheckAssertionDelegate(
        controller: String,
        type: String
    )

    private external fun getCurrentOutputInfoNative(): OutputInfo

    private external fun getAvailableTimelinesNative(): List<TimelineInfo>

    private external fun pauseTimelineNative(): Boolean

    private external fun resumeTimelineNative(): Boolean

    private external fun cancelTimelineNative(): Boolean

    private external fun getTimelineStatusNative(): TimelineStatus
}
