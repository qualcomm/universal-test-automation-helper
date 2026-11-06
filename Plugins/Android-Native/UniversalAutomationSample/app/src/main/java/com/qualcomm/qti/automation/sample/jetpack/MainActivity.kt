/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.sample.jetpack

import android.os.Bundle
import android.view.MotionEvent
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableFloatStateOf
import androidx.compose.runtime.mutableLongStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import io.github.sceneview.Scene
import io.github.sceneview.math.Position
import io.github.sceneview.math.Rotation
import io.github.sceneview.node.ModelNode
import io.github.sceneview.rememberEngine
import io.github.sceneview.rememberModelLoader
import io.github.sceneview.rememberNode
import com.qualcomm.qti.automation.sample.jetpack.ui.theme.UniversalAutomationSampleTheme
import io.github.sceneview.math.Scale
import io.github.sceneview.rememberNodes
import com.qualcomm.qti.universalautomation.UniversalAutomation
import com.qualcomm.qti.universalautomation.AutomationSettings
import com.qualcomm.qti.universalautomation.ActionResult
import com.qualcomm.qti.universalautomation.AssertionResult
import com.qualcomm.qti.universalautomation.EExecutionResult
import com.qualcomm.qti.universalautomation.EAssertionResult
import com.qualcomm.qti.universalautomation.ELogVerbosity
import com.qualcomm.qti.universalautomation.TimelineState
import com.qualcomm.qti.automation.sample.jetpack.BuildConfig
import android.util.Log
import com.qualcomm.qti.universalautomation.TimelineInfo

class MainActivity : ComponentActivity() {
    
    companion object {
        private const val TAG = "Demo_App_Jetpack"
    }
    
    private var enabledRotation = true
    private var rotationSpeed = 90f
    private var appInitialized = false
    private var automationInitialized = false

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        if (!UniversalAutomation.isManageExternalStoragePermissionGranted()) {
            UniversalAutomation.launchIntentManageExternalStoragePermission(this)
        }
    }

    override fun onResume() {
        super.onResume()
        tryInitialize()
    }

    /**
     * Checks the MANAGE_EXTERNAL_STORAGE permission and, if granted, initializes
     * Universal Automation first, then the app UI. If not granted, launches the
     * system settings screen to request it.
     */
    private fun tryInitialize() {
        if (automationInitialized && appInitialized) return
        if (UniversalAutomation.isManageExternalStoragePermissionGranted()) {
            if (!automationInitialized) { initializeAutomation() }
            if (!appInitialized) { initializeApp() }
        } else {
            UniversalAutomation.launchIntentManageExternalStoragePermission(this)
        }
    }

    private fun initializeApp() {
        if (appInitialized) return
        appInitialized = true
        setContent {
            UniversalAutomationSampleTheme {
                Box(modifier = Modifier.fillMaxSize()) {
                    SimpleCubeViewer()
                }
            }
        }
    }
    
    private fun initializeAutomation() {
        Log.i(TAG, "Initializing Universal Automation...")

        val initialized = UniversalAutomation.initialize(
            AutomationSettings(
                appId = BuildConfig.APPLICATION_ID,
                appVersion = BuildConfig.VERSION_NAME,
                rootFolder = "Automation/AutomationSample",
                dictionaryRepository = "Repositories/Dictionaries",
                timelineRepository = "Repositories/Timelines",
                outputFolder = "Output/Jetpack",
                enableReporting = true,
                reportFormatCulture = "en-US",
                useSemicolonSeparator = false,
                exitWhenFinished = true,
                minLogVerbosityLevel = ELogVerbosity.INFO
            )
        )

        if (!initialized) {
            Log.e(TAG, "Universal Automation initialization failed.")
            return
        }

        automationInitialized = true

        UniversalAutomation.onStartedTimelineListener = { timelineName ->
            Log.i(TAG, "Timeline started: $timelineName")
            val outputInfo = UniversalAutomation.getCurrentOutputInfo()
            Log.i(TAG, "Output info - ValidOutputPath: ${outputInfo.validOutputPath} | OutputPath: ${outputInfo.outputPath}")
        }
        
        UniversalAutomation.onFinishedTimelineListener = { timelineName, reason, comment ->
            Log.i(TAG, "Timeline finished: $timelineName | Reason: $reason | Comment: $comment")
        }
        
        UniversalAutomation.onStartedSequenceListener = { sequenceName ->
            Log.i(TAG, "Sequence started: $sequenceName")
        }
        
        UniversalAutomation.onFinishedSequenceListener = { sequenceName ->
            Log.i(TAG, "Sequence finished: $sequenceName")
        }
        
        // Register specific spinning cube action and assertion hooks
        UniversalAutomation.registerAction("spinning cube", "setRotationEnabled") { hookData ->
            if (hookData.label.isNotEmpty()) Log.i(TAG, "[setRotationEnabled] Label: ${hookData.label}")
            val valueStr = hookData.arguments["rotationEnabled"]
            if (valueStr == null) {
                Log.e(TAG, "Missing '--rotationEnabled' argument for setRotationEnabled")
                ActionResult(EExecutionResult.FAILURE_PARSE_ARGUMENTS, "Missing '--rotationEnabled' argument")
            } else {
                val newEnabledRotation = valueStr.toBoolean()
                enabledRotation = newEnabledRotation
                Log.i(TAG, "Rotation enabled changed to: $newEnabledRotation")
                ActionResult(EExecutionResult.EXECUTED, "")
            }
        }
        
        UniversalAutomation.registerAction("spinning cube", "setRotationSpeed") { hookData ->
            if (hookData.label.isNotEmpty()) Log.i(TAG, "[setRotationSpeed] Label: ${hookData.label}")
            val valueStr = hookData.arguments["speed"]
            if (valueStr == null) {
                Log.e(TAG, "Missing '--speed' argument for setRotationSpeed")
                ActionResult(EExecutionResult.FAILURE_PARSE_ARGUMENTS, "Missing '--speed' argument")
            } else {
                try {
                    val newRotationSpeed = valueStr.toFloat()
                    rotationSpeed = newRotationSpeed
                    val comment = hookData.arguments["comment"]
                    if (comment != null) {
                        Log.i(TAG, "setRotationSpeed comment: $comment")
                    }
                    Log.i(TAG, "Rotation speed changed to: $newRotationSpeed")
                    ActionResult(EExecutionResult.EXECUTED, "")
                } catch (e: NumberFormatException) {
                    Log.e(TAG, "Invalid rotation speed value: $valueStr", e)
                    ActionResult(EExecutionResult.FAILURE_PARSE_ARGUMENTS, "Invalid rotation speed value: $valueStr")
                }
            }
        }
        
        UniversalAutomation.registerAssertion("spinning cube", "isRotating") { hookData ->
            if (hookData.label.isNotEmpty()) Log.i(TAG, "[isRotating] Label: ${hookData.label}")
            val valueStr = hookData.arguments["rotationEnabled"]
            if (valueStr == null) {
                Log.e(TAG, "Missing '--rotationEnabled' argument for isRotating")
                AssertionResult(EExecutionResult.FAILURE_PARSE_ARGUMENTS, EAssertionResult.ERROR, "Missing '--rotationEnabled' argument")
            } else {
                val expectedRotating = valueStr.toBoolean()
                val result = if (expectedRotating == enabledRotation) EAssertionResult.PASSED else EAssertionResult.FAILED
                AssertionResult(EExecutionResult.EXECUTED, result, "")
            }
        }
        
        Log.i(TAG, "Universal Automation initialized successfully")
        logAvailableTimelines()
    }

    private fun logAvailableTimelines() {
        val timelines: List<TimelineInfo> = UniversalAutomation.getAvailableTimelines()
        if (timelines.isEmpty()) {
            Log.w(TAG, "No timelines found in the timeline repository.")
            return
        }
        Log.i(TAG, "Available timelines (${timelines.size}):")
        for (timeline in timelines) {
            Log.i(TAG, " FileName: ${timeline.fileName} | Name: ${timeline.name} | Description: ${timeline.description} | EstimatedTime: ${timeline.estimatedTime}")
        }
    }
    
    @Composable
    private fun SimpleCubeViewer(modifier: Modifier = Modifier) {
        val engine = rememberEngine()
        val modelLoader = rememberModelLoader(engine)
        var rotationY by remember { mutableFloatStateOf(0f) }
        var lastFrameTime by remember { mutableLongStateOf(0L) }

        // Touch controls: single tap = pause/resume, long press = cancel
        val longPressDurationMs = 1500L
        var touchDownTime by remember { mutableLongStateOf(0L) }

        val modelNode = rememberNode {
            ModelNode(
                modelInstance = modelLoader.createModelInstance(
                    assetFileLocation = "models/QCOMM_Box.glb"
                ),
                scaleToUnits = 1.0f
            ).apply {
                position = Position(0f, 0f, -15f)
                rotation = Rotation(45f, 0f, 0f)
                scale = Scale(3f,3f,3f)
            }
        }

        Scene(
            engine = engine,
            modelLoader = modelLoader,
            onTouchEvent = { motionEvent, _ ->
                when (motionEvent.action) {
                    MotionEvent.ACTION_DOWN -> {
                        touchDownTime = System.currentTimeMillis()
                    }
                    MotionEvent.ACTION_UP -> {
                        val elapsed = System.currentTimeMillis() - touchDownTime
                        if (elapsed >= longPressDurationMs) {
                            Log.i(TAG, "Long press detected — cancelling timeline")
                            UniversalAutomation.cancelTimeline()
                        } else {
                            when (UniversalAutomation.getTimelineStatus().state) {
                                TimelineState.RUNNING -> {
                                    Log.i(TAG, "Tap detected — pausing timeline")
                                    UniversalAutomation.pauseTimeline()
                                }
                                TimelineState.PAUSED -> {
                                    Log.i(TAG, "Tap detected — resuming timeline")
                                    UniversalAutomation.resumeTimeline()
                                }
                                TimelineState.IDLE -> {
                                    Log.d(TAG, "Tap detected — no active timeline")
                                }
                            }
                        }
                    }
                }
                true
            },
            childNodes = rememberNodes {
                add(
                    modelNode
                )
            },
            onFrame = { frameTimeNanos ->
                // Calculate delta time
                val deltaTime = if (lastFrameTime == 0L) {
                    0f
                } else {
                    (frameTimeNanos - lastFrameTime) / 1_000_000_000f
                }
                lastFrameTime = frameTimeNanos

                // Update Universal Automation
                UniversalAutomation.update(deltaTime)

                // Rotate around Y-axis (Vector Up)
                if(enabledRotation)
                {
                    rotationY = (rotationY + deltaTime * rotationSpeed) % 360f
                }

                // Update model rotation
                modelNode.rotation = Rotation(45f, rotationY, 0f)
            },
        )
    }
}
