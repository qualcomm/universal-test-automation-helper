/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.universalautomation

/**
 * Kotlin wrapper types for AutomationCoreLibrary (ACL) native enums and data structures.
 * These types provide a type-safe Kotlin interface to the underlying C++ library.
 */

/**
 * Execution result enum matching ACL_EExecutionResult.
 * Indicates the result of executing an action or assertion.
 */
enum class EExecutionResult(val value: Int) {
    PENDING(0),
    EXECUTED(1),
    FAILURE_GENERIC(2),
    FAILURE_PARSE_ARGUMENTS(3),
    FAILURE_INVALID_ARGUMENTS(4),
    FAILURE_CONDITIONS_NOT_MET(5),
    ERROR(6)
}

/**
 * Assertion result enum matching ACL_EAssertionResult.
 * Indicates the result of checking an assertion.
 */
enum class EAssertionResult(val value: Int) {
    PASSED(0),
    FAILED(1),
    ERROR(2)
}

/**
 * Log verbosity enum matching ACL_ELogVerbosity.
 * Controls the minimum level of log messages to be recorded.
 */
enum class ELogVerbosity(val value: Int) {
    VERBOSE(0),
    DEBUG(1),
    INFO(2),
    WARNING(3),
    ERROR(4),
    FATAL(5)
}

/**
 * Timeline finished reason enum matching ACL_ETimelineFinishedReason.
 * Indicates why the timeline finished.
 */
enum class ETimelineFinishedReason(val value: Int) {
    SUCCESS(0),
    ABORT(1),
    CANCEL(2);

    companion object {
        fun fromInt(value: Int): ETimelineFinishedReason =
            entries.firstOrNull { it.value == value } ?: SUCCESS
    }
}

/**
 * Timeline execution state enum matching ACL_ETimelineState.
 * Indicates the current state of the active timeline.
 */
enum class TimelineState(val value: Int) {
    IDLE(0),
    RUNNING(1),
    PAUSED(2);

    companion object {
        /**
         * Converts a native integer value returned by [UniversalAutomation.getTimelineState]
         * to the corresponding [TimelineState]. Defaults to [IDLE] for unknown values.
         */
        fun fromInt(value: Int): TimelineState = when (value) {
            0 -> IDLE
            1 -> RUNNING
            2 -> PAUSED
            else -> IDLE
        }
    }
}

/**
 * Result data for action execution.
 * Returned by action handlers to indicate execution status.
 */
data class ActionResult(
    val executionResult: Int,
    val comment: String
) {
    constructor(executionResult: EExecutionResult, comment: String) : 
        this(executionResult.value, comment)
}

/**
 * Result data for assertion checking.
 * Returned by assertion handlers to indicate check status.
 */
data class AssertionResult(
    val executionResult: Int,
    val assertionResult: Int,
    val comment: String
) {
    constructor(
        executionResult: EExecutionResult, 
        assertionResult: EAssertionResult, 
        comment: String
    ) : this(executionResult.value, assertionResult.value, comment)
}

/**
 * Test step type enum matching ACL_ETestStepType.
 */
enum class ETestStepType(val value: Int) {
    /** Step is an action. */
    ACTION(0),
    /** Step is an assertion. */
    ASSERTION(1),
    /** Step is a delay. */
    DELAY(2);

    companion object {
        fun fromInt(value: Int): ETestStepType = entries.firstOrNull { it.value == value } ?: ACTION
    }
}

/**
 * Data for a test step (action, assertion, or delay) that has finished execution.
 */
data class TestStepFinishedData(
    /** Type of the test step that finished (Action, Assertion, or Delay). */
    val type: ETestStepType,
    /** Hook data for this step, containing the hook key (controller/type), pre-parsed arguments, and the optional user-defined label. */
    val hookData: HookData,
    /** Flag indicating whether the test step finished successfully. */
    val hasSuccess: Boolean,
    /** Comment regarding the test step result. */
    val comment: String
)

/**
 * Test step execution status enum matching ACL_ETestStepStatus.
 */
enum class ETestStepStatus(val value: Int) {
    /** Step is waiting to be executed (delegate not yet called). */
    WAITING(0),
    /** Step is actively executing (assertion is being checked over time). */
    EXECUTING(1),
    /** Step has finished executing and is in its post-execution delay. */
    DELAYING(2),
    /** Step has fully completed. */
    COMPLETED(3),
    /** Step timed out before completing. */
    TIMEOUT(4);

    companion object {
        fun fromInt(value: Int): ETestStepStatus = entries.firstOrNull { it.value == value } ?: WAITING
    }
}

/**
 * Data for the currently active test step.
 */
data class CurrentTestStepData(
    /** Step alias — the action or assertion name as defined in the dictionary. */
    val name: String = "",
    /** Human-readable description of the step from the dictionary. Empty for delay steps. */
    val description: String = "",
    /**
     * Hook data for this step, containing the hook key (controller/type), pre-parsed arguments,
     * and the optional user-defined label.
     */
    val hookData: HookData = HookData("", "", emptyMap()),
    /** Current execution status of the step. */
    val status: ETestStepStatus = ETestStepStatus.WAITING
)

/**
 * Complete snapshot of the active timeline execution status.
 */
data class TimelineStatus(
    /** Current execution state of the timeline. */
    val state: TimelineState = TimelineState.IDLE,
    /** Metadata for the currently active timeline (filename, name, description, estimated time). */
    val timelineInfo: TimelineInfo = TimelineInfo("", "", "", ""),
    /** Total number of test steps in the timeline (actions + assertions + delays). */
    val totalSteps: Int = 0,
    /** Number of timeline steps completed. Capped at totalSteps. Priority-queue steps excluded. */
    val completedSteps: Int = 0,
    /** Elapsed execution time in seconds since the timeline started. Frozen while paused. */
    val runningTime: Float = 0f,
    /** Worst-case estimated total execution time in seconds, computed at parse time. */
    val estimatedTimeWorstCaseSeconds: Float = 0f,
    /** Best-case estimated total execution time in seconds, computed at parse time. */
    val estimatedTimeBestCaseSeconds: Float = 0f,
    /** Data for the currently executing test step. */
    val currentTestStep: CurrentTestStepData = CurrentTestStepData()
)

/**
 * Configuration settings for Universal Automation initialization.
 */
data class AutomationSettings(
    val appId: String,
    val appVersion: String,
    val rootFolder: String,
    val dictionaryRepository: String,
    val timelineRepository: String,
    val outputFolder: String,
    val enableReporting: Boolean = true,
    val reportFormatCulture: String = "en-US",
    val useSemicolonSeparator: Boolean = false,
    val exitWhenFinished: Boolean = true,
    val minLogVerbosityLevel: ELogVerbosity = ELogVerbosity.INFO,
    val pollTimelineStatus: Boolean = true
)

/**
 * Output information containing the path where automation reports are being saved.
 * This path can be used by integrating applications to save additional files
 * alongside the automation reports.
 */
data class OutputInfo(
    val validOutputPath: Boolean,
    val outputPath: String
)

/**
 * Metadata for a single timeline entry per value from ACL_TimelineInfo.
 */
data class TimelineInfo(
    val fileName: String,
    val name: String,
    val description: String,
    val estimatedTime: String
)

/**
 * Hook data passed to action and assertion handlers.
 * Contains the controller name, type, the arguments as a key-value map,
 * and the optional user-defined label from the timeline JSON sequence item.
 */
data class HookData(
    val controller: String,
    val type: String,
    val arguments: Map<String, String>,
    val label: String = ""
)
