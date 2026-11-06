/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#ifndef ACL_AUTOMATION_CORE_LIBRARY_H
#define ACL_AUTOMATION_CORE_LIBRARY_H

#ifdef _WIN32
#ifdef ACL_COMPILING_DLL
#define ACL_DLLEXPORT __declspec(dllexport)
#else
#define ACL_DLLEXPORT __declspec(dllimport)
#endif
#endif
#ifndef ACL_DLLEXPORT
#define ACL_DLLEXPORT
#endif

#ifndef __cplusplus
#include <stdbool.h>
#endif

#ifdef __cplusplus
extern "C"
{
#endif

#define ACL_LONG_STRING_SIZE 512
#define ACL_SHORT_STRING_SIZE 128
#define ACL_MAX_ADDITIONAL_PERF_METRICS_SIZE 16
#define ACL_MAX_ARGUMENTS_SIZE 16
#define ACL_MAX_TIMELINES_SIZE 128

    /**
     * Device-relative paths used to locate dictionaries, timelines, and write reports.
     */
    typedef struct ACL_TestAutomationSettingsPaths
    {
        /**
         * Base folder all other paths in this struct are resolved relative to, not to each other.
         */
        char root_folder[ACL_SHORT_STRING_SIZE];

        /**
         * Folder, relative to root_folder, scanned for dictionary JSON files defining available actions/assertions.
         */
        char dictionary_repository[ACL_SHORT_STRING_SIZE];

        /**
         * Folder, relative to root_folder, scanned for timeline JSON files that ACL_StartTimeline and
         * ACL_GetAvailableTimelines resolve against.
         */
        char timeline_repository[ACL_SHORT_STRING_SIZE];

        /**
         * Folder, relative to root_folder, where automation/test/performance reports are written.
         */
        char output_folder[ACL_SHORT_STRING_SIZE];
    } ACL_TestAutomationSettingsPaths;

    /**
     * Verbosity levels for logging, from most to least detailed.
     */
    typedef enum ACL_LogVerbosity
    {
        ACL_LOG_VERBOSE = 0, /**< Most detailed logging level, useful for deep debugging. */
        ACL_LOG_DEBUG = 1,   /**< Debug-level messages for development diagnostics. */
        ACL_LOG_INFO = 2,    /**< Informational messages about normal application operation. */
        ACL_LOG_WARNING = 3, /**< Warnings about potential issues that do not interrupt execution. */
        ACL_LOG_ERROR = 4,   /**< Errors that occurred but allow the application to continue. */
        ACL_LOG_FATAL = 5    /**< Critical errors that cause immediate termination. */
    } ACL_LogVerbosity;

    /**
     * Configuration for automated test execution, reporting, and environment setup.
     */
    typedef struct ACL_TestAutomationSettings
    {
        /**
         * Application identifier written into report file names and headers.
         */
        char app_id[ACL_SHORT_STRING_SIZE];

        /**
         * Application version string written into report headers.
         */
        char app_version[ACL_SHORT_STRING_SIZE];

        /**
         * Paths used to locate dictionaries, timelines, and write reports.
         */
        ACL_TestAutomationSettingsPaths settings_paths;

        /**
         * Whether to root all relative paths at the user documents folder on Windows instead of the
         * application's own working directory. Ignored on non-Windows platforms.
         */
        bool use_user_document_dir_as_root_for_windows;

        /**
         * Whether automation/test/performance CSV reports are written to disk.
         */
        bool enable_reporting;

        /**
         * Locale/culture name (e.g. "en-US") used to format numeric and date values in reports.
         */
        char report_format_culture[ACL_SHORT_STRING_SIZE];

        /**
         * Whether CSV report rows use ";" as the field separator instead of ",".
         */
        bool use_semicolon_separator;

        /**
         * Lowest severity level of log messages that will be recorded.
         */
        ACL_LogVerbosity min_log_verbosity_level;
    } ACL_TestAutomationSettings;

    /**
     * A single key-value argument pair parsed from a timeline definition.
     */
    typedef struct ACL_Argument
    {
        /**
         * Argument name as defined in the dictionary.
         */
        char key[ACL_SHORT_STRING_SIZE];

        /**
         * Argument value as provided in the timeline JSON, before any type conversion.
         */
        char value[ACL_SHORT_STRING_SIZE];
    } ACL_Argument;

    /**
     * A fixed-capacity collection of key-value argument pairs pre-parsed from a timeline definition
     * before being passed to hook delegates.
     */
    typedef struct ACL_Arguments
    {
        /**
         * Backing storage for up to ACL_MAX_ARGUMENTS_SIZE argument pairs; only the first
         * number_of_arguments entries are valid.
         */
        ACL_Argument arguments[ACL_MAX_ARGUMENTS_SIZE];

        /**
         * Number of valid arguments stored in arguments. Ranges from 0 to ACL_MAX_ARGUMENTS_SIZE.
         */
        int number_of_arguments;
    } ACL_Arguments;

    /**
     * Unique identifier for an automation hook, combining a controller and a type name.
     */
    typedef struct ACL_HookKey
    {
        /**
         * Controller identifier grouping related actions/assertions (e.g. a subsystem name).
         */
        char controller[ACL_SHORT_STRING_SIZE];

        /**
         * Type identifier naming the specific action or assertion within the controller.
         */
        char type[ACL_SHORT_STRING_SIZE];
    } ACL_HookKey;

    /**
     * Data passed to a hook delegate when an action is played or an assertion is checked.
     */
    typedef struct ACL_HookData
    {
        /**
         * Controller/type identifying which hook is being invoked.
         */
        ACL_HookKey hook_key;

        /**
         * Arguments for the hook, pre-parsed into key-value pairs.
         */
        ACL_Arguments hook_arguments;

        /**
         * Optional user-defined label set on this specific sequence item in the timeline JSON.
         * Empty if no label was set.
         */
        char label[ACL_SHORT_STRING_SIZE];
    } ACL_HookData;

    /**
     * Outcome of a hook delegate call, indicating whether the call itself completed correctly
     * regardless of whether the underlying test criteria were satisfied.
     */
    typedef enum ACL_ExecutionResult
    {
        ACL_EXEC_PENDING = 0,                    /**< Execution has not started yet. */
        ACL_EXEC_EXECUTED = 1,                   /**< The delegate executed to completion. */
        ACL_EXEC_FAILURE_GENERIC = 2,            /**< The delegate failed for an unspecified reason. */
        ACL_EXEC_FAILURE_PARSE_ARGUMENTS = 3,    /**< One or more arguments could not be parsed into the expected type. */
        ACL_EXEC_FAILURE_INVALID_ARGUMENTS = 4,  /**< One or more arguments were parsed but did not satisfy validation rules. */
        ACL_EXEC_FAILURE_CONDITIONS_NOT_MET = 5, /**< The application state did not allow the step to run (e.g. required screen not active). */
        ACL_EXEC_ERROR = 6                       /**< An unhandled exception occurred while invoking the delegate. */
    } ACL_ExecutionResult;

    /**
     * Outcome of an assertion's test criteria evaluation. Only meaningful when the corresponding
     * ACL_ExecutionResult is ACL_EXEC_EXECUTED.
     * @note Named ACL_AssertionCheckResult to avoid a naming conflict with the ACL_AssertionResult
     * struct that carries the full delegate return value.
     */
    typedef enum ACL_AssertionCheckResult
    {
        ACL_ASSERTION_PASSED = 0, /**< The application state matched the expected test criteria. */
        ACL_ASSERTION_FAILED = 1, /**< The application state did not match the expected test criteria. */
        ACL_ASSERTION_ERROR = 2   /**< The test criteria could not be evaluated. */
    } ACL_AssertionCheckResult;

    /**
     * Reason a timeline stopped executing.
     */
    typedef enum ACL_TimelineFinishedReason
    {
        ACL_TIMELINE_FINISHED_SUCCESS = 0, /**< Every step completed and no abort was requested. */
        ACL_TIMELINE_FINISHED_ABORT = 1,   /**< A step with abort_on_fail set failed, forcing early termination. */
        ACL_TIMELINE_FINISHED_CANCEL = 2   /**< ACL_CancelTimeline was called before the timeline naturally finished. */
    } ACL_TimelineFinishedReason;

    /**
     * Current execution state of the active timeline.
     */
    typedef enum ACL_TimelineState
    {
        ACL_TIMELINE_IDLE = 0,    /**< No timeline is currently loaded or running. */
        ACL_TIMELINE_RUNNING = 1, /**< A timeline is actively executing. */
        ACL_TIMELINE_PAUSED = 2   /**< A timeline is loaded but execution is paused. */
    } ACL_TimelineState;

    /**
     * Result of invoking a play-action hook delegate.
     */
    typedef struct ACL_ActionResult
    {
        /**
         * Whether the delegate call itself completed correctly.
         */
        ACL_ExecutionResult execution_result;

        /**
         * Free-text explanation written into the automation report row for this action.
         */
        char comment[ACL_LONG_STRING_SIZE];
    } ACL_ActionResult;

    /**
     * Result of invoking a check-assertion hook delegate.
     */
    typedef struct ACL_AssertionResult
    {
        /**
         * Whether the delegate call itself completed correctly.
         */
        ACL_ExecutionResult execution_result;

        /**
         * Whether the application state matched the expected test criteria. Only meaningful when
         * execution_result is ACL_EXEC_EXECUTED.
         */
        ACL_AssertionCheckResult assertion_check_result;

        /**
         * Free-text explanation written into the automation/test report row for this assertion.
         */
        char comment[ACL_LONG_STRING_SIZE];
    } ACL_AssertionResult;

    /**
     * Data broadcast to ACL_FinishedTimelineDelegate when a timeline stops executing.
     */
    typedef struct ACL_TimelineFinishedData
    {
        /**
         * Why the timeline stopped executing.
         */
        ACL_TimelineFinishedReason finished_reason;

        /**
         * Free-text explanation of the finish cause, populated for ABORT and empty for SUCCESS/CANCEL.
         */
        char comment[ACL_SHORT_STRING_SIZE];
    } ACL_TimelineFinishedData;

    /**
     * Core frame-rate metrics submitted via ACL_SubmitPerformanceMetrics.
     */
    typedef struct ACL_MetricsData
    {
        /**
         * Instantaneous frames-per-second reading for the current frame. Must be >= 0.
         */
        float frames_per_second;

        /**
         * Frames-per-second averaged over the caller's own sampling window. Must be >= 0.
         */
        float frames_per_second_average;
    } ACL_MetricsData;

    /**
     * Engine-specific performance metrics submitted alongside ACL_MetricsData, since the set of
     * available metrics differs per integrating engine.
     */
    typedef struct ACL_AdditionalMetricsData
    {
        /**
         * Column header names for additional metrics; index i corresponds to values[i]. Only the
         * first N entries populated by the caller are used, up to ACL_MAX_ADDITIONAL_PERF_METRICS_SIZE.
         */
        char headers[ACL_MAX_ADDITIONAL_PERF_METRICS_SIZE][ACL_SHORT_STRING_SIZE];

        /**
         * Column values for additional metrics.
         */
        char values[ACL_MAX_ADDITIONAL_PERF_METRICS_SIZE][ACL_SHORT_STRING_SIZE];
    } ACL_AdditionalMetricsData;

    /**
     * Location of the currently active report output, whether for a timeline run or command-line
     * priority steps.
     */
    typedef struct ACL_OutputInfo
    {
        /**
         * Whether output_path was successfully resolved. When false, output_path is undefined.
         */
        bool valid_output_path;

        /**
         * Absolute filesystem path where reports are being written.
         */
        char output_path[ACL_LONG_STRING_SIZE];
    } ACL_OutputInfo;

    /**
     * Metadata parsed from a single timeline JSON file's metadata block.
     */
    typedef struct ACL_TimelineInfo
    {
        /**
         * Filename including extension. Pass this value directly to ACL_StartTimeline.
         */
        char file_name[ACL_SHORT_STRING_SIZE];

        /**
         * Human-readable name from the timeline JSON metadata.name field. Empty if the field is absent.
         */
        char name[ACL_SHORT_STRING_SIZE];

        /**
         * Description from the timeline JSON metadata.description field. Empty if the field is absent.
         */
        char description[ACL_SHORT_STRING_SIZE];

        /**
         * Estimated duration from the timeline JSON metadata.estimatedTime field. Empty if the field
         * is absent.
         */
        char estimated_time[ACL_SHORT_STRING_SIZE];
    } ACL_TimelineInfo;

    /**
     * Fixed-capacity list of timelines discovered in the configured timeline repository folder.
     */
    typedef struct ACL_AvailableTimelines
    {
        /**
         * Number of valid entries populated in timelines. Capped at ACL_MAX_TIMELINES_SIZE even if
         * more timeline files exist on disk.
         */
        int timelines_count;

        /**
         * Backing storage for up to ACL_MAX_TIMELINES_SIZE timeline metadata entries.
         */
        ACL_TimelineInfo timelines[ACL_MAX_TIMELINES_SIZE];
    } ACL_AvailableTimelines;

    /**
     * Execution status of the currently active test step.
     */
    typedef enum ACL_TestStepStatus
    {
        ACL_STEP_STATUS_WAITING = 0,   /**< Step is waiting to be executed (delegate not yet called). */
        ACL_STEP_STATUS_EXECUTING = 1, /**< Step is actively executing (assertion is being checked over time). */
        ACL_STEP_STATUS_DELAYING = 2,  /**< Step has finished executing and is in its post-execution delay. */
        ACL_STEP_STATUS_COMPLETED = 3, /**< Step has fully completed. */
        ACL_STEP_STATUS_TIMEOUT = 4    /**< Step timed out before completing. */
    } ACL_TestStepStatus;

    /**
     * Kind of a test step within a timeline sequence.
     */
    typedef enum ACL_TestStepType
    {
        ACL_STEP_TYPE_ACTION = 0,    /**< Step is an action. */
        ACL_STEP_TYPE_ASSERTION = 1, /**< Step is an assertion. */
        ACL_STEP_TYPE_DELAY = 2      /**< Step is a delay. */
    } ACL_TestStepType;

    /**
     * Snapshot of the test step currently being executed within the active timeline.
     */
    typedef struct ACL_CurrentTestStepData
    {
        /**
         * Step alias, the action or assertion name as defined in the dictionary.
         */
        char name[ACL_SHORT_STRING_SIZE];

        /**
         * Human-readable description of the step from the dictionary. Empty for delay steps.
         */
        char description[ACL_SHORT_STRING_SIZE];

        /**
         * Hook key, pre-parsed arguments, and optional user-defined label for this step.
         */
        ACL_HookData hook_data;

        /**
         * Current execution status of the step.
         */
        ACL_TestStepStatus status;
    } ACL_CurrentTestStepData;

    /**
     * Data broadcast to ACL_TestStepFinishedDelegate once a test step completes execution.
     */
    typedef struct ACL_TestStepFinishedData
    {
        /**
         * Kind of test step that finished.
         */
        ACL_TestStepType type;

        /**
         * Hook key, pre-parsed arguments, and optional user-defined label for this step.
         */
        ACL_HookData hook;

        /**
         * Whether the test step finished successfully.
         */
        bool has_success;

        /**
         * Free-text explanation of the step's outcome, mirroring the report comment field.
         */
        char comment[ACL_LONG_STRING_SIZE];
    } ACL_TestStepFinishedData;

    /**
     * Complete snapshot of the active timeline's execution progress.
     */
    typedef struct ACL_TimelineStatus
    {
        /**
         * Current execution state of the timeline.
         */
        ACL_TimelineState state;

        /**
         * Metadata for the currently active timeline. Default-initialized when state == ACL_TIMELINE_IDLE.
         */
        ACL_TimelineInfo timeline_info;

        /**
         * Total number of test steps in the timeline (actions + assertions + delays). Zero when
         * state == ACL_TIMELINE_IDLE.
         */
        int total_steps;

        /**
         * Number of timeline test steps completed so far. Capped at total_steps; steps enqueued via the
         * command-line priority queue are not counted.
         */
        int completed_steps;

        /**
         * Elapsed execution time in seconds since the timeline started. Frozen while paused.
         */
        float running_time;

        /**
         * Worst-case estimated total execution time in seconds, computed at parse time as the sum,
         * per step, of (timeout + duration + delay) / 1000 plus a 1/60 s frame-overhead allowance.
         */
        float estimated_time_worst_case_seconds;

        /**
         * Best-case estimated total execution time in seconds, computed at parse time as the sum,
         * per step, of ((force_timeout ? timeout : 0) + duration + delay) / 1000 plus a 1/60 s
         * frame-overhead allowance.
         */
        float estimated_time_best_case_seconds;

        /**
         * Snapshot of the step currently being executed. Default-initialized when state == ACL_TIMELINE_IDLE.
         */
        ACL_CurrentTestStepData current_test_step;
    } ACL_TimelineStatus;

    /**
     * Initializes the automation core with the given settings. Must be called before any other API
     * in this header, aside from delegate registration.
     * @param test_automation_settings    Paths, reporting, and logging configuration to apply.
     * @return True if initialization succeeded, false if settings validation failed.
     */
    ACL_DLLEXPORT bool ACL_Initialize(const ACL_TestAutomationSettings* test_automation_settings);

    /**
     * Advances all active timers, delays, and running test steps by the given amount of time.
     * @param delta_time    Time elapsed since the last call, in seconds. Must be >= 0; a value of 0 is a no-op.
     */
    ACL_DLLEXPORT void ACL_Update(float delta_time);

    /**
     * Submits one frame's performance metrics to be written to the performance report.
     * @param data               Core frame-rate metrics for the current sampling interval.
     * @param additional_data    Engine-specific metrics to append as extra report columns.
     */
    ACL_DLLEXPORT void ACL_SubmitPerformanceMetrics(const ACL_MetricsData* data, const ACL_AdditionalMetricsData* additional_data);

    /**
     * Starts a timeline with the given filename, replacing any timeline currently running.
     * @param timeline_filename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
     * @return True if the timeline file was found and parsing succeeded, false otherwise.
     */
    ACL_DLLEXPORT bool ACL_StartTimeline(const char* timeline_filename);

    /**
     * Pauses the active timeline execution.
     * @note The current test step is preserved and resumes from its current state when resumed.
     * Elapsed time and timeout counters are frozen while paused.
     * @return True if the timeline was successfully paused, false if no timeline is running or it is
     * already paused.
     */
    ACL_DLLEXPORT bool ACL_PauseTimeline(void);

    /**
     * Resumes a previously paused timeline execution.
     * @return True if the timeline was successfully resumed, false if no timeline is running or it is
     * not paused.
     */
    ACL_DLLEXPORT bool ACL_ResumeTimeline(void);

    /**
     * Cancels the active timeline execution.
     * @note Stops the current step, clears all pending steps and sequences, and fires
     * ACL_FinishedTimelineDelegate with ACL_TIMELINE_FINISHED_CANCEL.
     * @return True if a timeline was cancelled, false if no timeline was in progress.
     */
    ACL_DLLEXPORT bool ACL_CancelTimeline(void);

    /**
     * Gets the current execution state of the active timeline.
     * @return ACL_TIMELINE_IDLE if no timeline is loaded, ACL_TIMELINE_RUNNING if actively
     * executing, or ACL_TIMELINE_PAUSED if paused.
     */
    ACL_DLLEXPORT ACL_TimelineState ACL_GetTimelineState(void);

    /**
     * Gets a complete snapshot of the current timeline execution status.
     * @note When state == ACL_TIMELINE_IDLE, all numeric fields are zero and string fields are empty.
     * @return Snapshot of the current execution state.
     */
    ACL_DLLEXPORT ACL_TimelineStatus ACL_GetTimelineStatus(void);

    /**
     * Gets the current output information where reports are being saved.
     * @note This path can be used by integrating applications to save additional files alongside the
     * automation reports. Works for both timeline reports and command-line reports.
     * @return Active status and output path for the current report session.
     */
    ACL_DLLEXPORT ACL_OutputInfo ACL_GetCurrentOutputInfo(void);

    /**
     * Gets the list of available timelines from the configured timeline repository folder.
     * @note Scans the timeline repository directory for JSON timeline files. Results are capped at
     * ACL_MAX_TIMELINES_SIZE entries even if more files exist on disk.
     * @return Metadata for each valid timeline found, up to ACL_MAX_TIMELINES_SIZE entries.
     */
    ACL_DLLEXPORT ACL_AvailableTimelines ACL_GetAvailableTimelines(void);

    /**
     * Signature for the delegate invoked when a timeline starts.
     * @param timeline_name    Name of the started timeline.
     */
    typedef void (*ACL_StartedTimelineDelegate)(const char*);
    ACL_DLLEXPORT void ACL_RegisterStartedTimelineDelegate(ACL_StartedTimelineDelegate delegate);

    /**
     * Signature for the delegate invoked when a timeline finishes.
     * @param timeline_name    Name of the finished timeline.
     * @param data             Reason and comment describing why the timeline finished.
     */
    typedef void (*ACL_FinishedTimelineDelegate)(const char*, ACL_TimelineFinishedData);
    ACL_DLLEXPORT void ACL_RegisterFinishedTimelineDelegate(ACL_FinishedTimelineDelegate delegate);

    /**
     * Signature for the delegate invoked when a sequence starts.
     * @param sequence_name    Name of the started sequence.
     */
    typedef void (*ACL_StartedSequenceDelegate)(const char*);
    ACL_DLLEXPORT void ACL_RegisterStartedSequenceDelegate(ACL_StartedSequenceDelegate delegate);

    /**
     * Signature for the delegate invoked when a sequence finishes.
     * @param sequence_name    Name of the finished sequence.
     */
    typedef void (*ACL_FinishedSequenceDelegate)(const char*);
    ACL_DLLEXPORT void ACL_RegisterFinishedSequenceDelegate(ACL_FinishedSequenceDelegate delegate);

    /**
     * Signature for the delegate invoked when a test step finishes.
     * @param test_step_finished_data    Data describing the finished test step.
     */
    typedef void (*ACL_TestStepFinishedDelegate)(ACL_TestStepFinishedData);
    ACL_DLLEXPORT void ACL_RegisterTestStepFinishedDelegate(ACL_TestStepFinishedDelegate delegate);

    /**
     * Signature for a delegate that plays an action for a specific hook key.
     * @param hook_data    Hook key, pre-parsed arguments, and optional label for the action being played.
     * @return Execution outcome and comment for the action.
     */
    typedef ACL_ActionResult (*ACL_PlayActionDelegate)(ACL_HookData);

    /**
     * Registers a delegate to be invoked whenever a timeline action matches the given hook key.
     * @param key         Controller/type pair the delegate will be invoked for. Pass an empty ("", "") key to
     * register a catch-all delegate invoked for any action without a more specific match.
     * @param delegate    Function pointer to invoke when the hook key matches.
     */
    ACL_DLLEXPORT void ACL_RegisterPlayActionDelegate(ACL_HookKey key, ACL_PlayActionDelegate delegate);

    /**
     * Signature for a delegate that checks an assertion for a specific hook key.
     * @param hook_data    Hook key, pre-parsed arguments, and optional label for the assertion being checked.
     * @return Execution outcome, assertion outcome, and comment for the assertion.
     */
    typedef ACL_AssertionResult (*ACL_CheckAssertionDelegate)(ACL_HookData);

    /**
     * Registers a delegate to be invoked whenever a timeline assertion matches the given hook key.
     * @param key         Controller/type pair the delegate will be invoked for. Pass an empty ("", "") key to
     * register a catch-all delegate invoked for any assertion without a more specific match.
     * @param delegate    Function pointer to invoke when the hook key matches.
     */
    ACL_DLLEXPORT void ACL_RegisterCheckAssertionDelegate(ACL_HookKey key, ACL_CheckAssertionDelegate delegate);

    /**
     * Unregisters a previously registered play-action delegate.
     * @param key    Controller/type pair the delegate was registered for.
     */
    ACL_DLLEXPORT void ACL_UnregisterPlayActionDelegate(ACL_HookKey key);

    /**
     * Unregisters a previously registered check-assertion delegate.
     * @param key    Controller/type pair the delegate was registered for.
     */
    ACL_DLLEXPORT void ACL_UnregisterCheckAssertionDelegate(ACL_HookKey key);

#ifdef __cplusplus
}
#endif

#endif /* ACL_AUTOMATION_CORE_LIBRARY_H */
