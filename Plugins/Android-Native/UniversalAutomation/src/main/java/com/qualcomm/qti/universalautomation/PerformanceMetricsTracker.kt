/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.universalautomation

import java.util.Timer
import java.util.TimerTask
import java.util.concurrent.atomic.AtomicInteger

/**
 * Tracks and reports performance metrics for Universal Automation.
 * Calculates FPS and submits metrics periodically.
 */
internal class PerformanceMetricsTracker {
    /**
     * Listener for metrics submission. Set this to receive calculated metrics.
     */
    var metricsSubmitter: ((currentFps: Float, averageFps: Float) -> Unit)? = null

    private val frames = AtomicInteger(0)
    private var fpsSum = 0f
    private var fpsCount = 0
    private var lastFrameTime = System.nanoTime()
    private var performanceTimer: Timer? = null

    /**
     * Update frame count. Should be called every frame.
     */
    fun update() {
        frames.incrementAndGet()
    }

    /**
     * Start periodic performance metrics reporting.
     * Metrics are calculated and submitted every second.
     */
    fun start() {
        if (performanceTimer != null) {
            return
        }
        performanceTimer = Timer("PerformanceMetrics", true).apply {
            scheduleAtFixedRate(object : TimerTask() {
                override fun run() {
                    calculateAndSubmitMetrics()
                }
            }, 1000, 1000)
        }
    }

    /**
     * Stop performance metrics reporting.
     */
    fun stop() {
        performanceTimer?.cancel()
        performanceTimer = null
    }

    /**
     * Calculate current and average FPS, then submit to automation system.
     */
    private fun calculateAndSubmitMetrics() {
        val currentTime = System.nanoTime()
        val elapsedSeconds = (currentTime - lastFrameTime) / 1_000_000_000f

        if (elapsedSeconds > 0) {
            val currentFPS = frames.get() / elapsedSeconds
            fpsSum += currentFPS
            fpsCount++
            val averageFPS = fpsSum / fpsCount

            metricsSubmitter?.invoke(currentFPS, averageFPS)

            frames.set(0)
            lastFrameTime = currentTime
        }
    }

    /**
     * Reset all metrics tracking data.
     */
    fun reset() {
        frames.set(0)
        fpsSum = 0f
        fpsCount = 0
        lastFrameTime = System.nanoTime()
    }
}
