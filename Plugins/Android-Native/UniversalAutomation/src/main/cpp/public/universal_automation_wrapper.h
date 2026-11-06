/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <jni.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * Initializes the system with the given test automation settings.
 * @param env                          JNI environment
 * @param obj                          Java object
 * @param app_id                       Application ID
 * @param app_version                  Application version
 * @param root_folder                  Root folder path for automation files
 * @param dictionary_repository        Path to dictionary repository folder
 * @param timeline_repository          Path to timeline repository folder
 * @param output_folder                Path to output folder for reports
 * @param enable_reporting             Enable/disable reporting
 * @param report_format_culture        Culture format for reports (e.g., "en-US")
 * @param use_semicolon_separator      Use semicolon as separator in reports
 * @param min_log_verbosity_level      Minimum log verbosity level (0=Verbose, 1=Debug, 2=Info, 3=Warning, 4=Error, 5=Fatal)
 * @return True if initialization was successful, false otherwise.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_initializeNative(
    JNIEnv* env,
    jobject obj,
    jstring app_id,
    jstring app_version,
    jstring root_folder,
    jstring dictionary_repository,
    jstring timeline_repository,
    jstring output_folder,
    jboolean enable_reporting,
    jstring report_format_culture,
    jboolean use_semicolon_separator,
    jint min_log_verbosity_level);

/**
 * Updates the system with the given delta time.
 * @param env           JNI environment
 * @param obj           Java object
 * @param delta_time    Time elapsed since the last update.
 */
JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_updateNative(
    JNIEnv* env,
    jobject obj,
    jfloat delta_time);

/**
 * Submits performance metrics to the automation system.
 * @param env            JNI environment
 * @param obj            Java object
 * @param fps            Current frames per second
 * @param average_fps    Average frames per second
 */
JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_submitPerformanceMetrics(
    JNIEnv* env,
    jobject obj,
    jfloat fps,
    jfloat average_fps);

/**
 * Starts a timeline with the given name.
 * @param env               JNI environment
 * @param obj               Java object
 * @param timeline_name     Name of the timeline to start.
 * @return True if the timeline was started successfully, false otherwise.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_startTimelineNative(
    JNIEnv* env,
    jobject obj,
    jstring timeline_name);

/**
 * Registers a play action delegate for a specific controller and type.
 * @param env           JNI environment
 * @param obj           Java object
 * @param controller    Controller name
 * @param type          Action type
 * @param callback      Callback object to invoke
 * @return True if registration was successful, false if already registered.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_registerPlayActionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type,
    jobject callback);

/**
 * Registers a check assertion delegate for a specific controller and type.
 * @param env           JNI environment
 * @param obj           Java object
 * @param controller    Controller name
 * @param type          Assertion type
 * @param callback      Callback object to invoke
 * @return True if registration was successful, false if already registered.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_registerCheckAssertionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type,
    jobject callback);

/**
 * Unregisters a play action delegate for a specific controller and type.
 * @param env           JNI environment
 * @param obj           Java object
 * @param controller    Controller name
 * @param type          Action type
 */
JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_unregisterPlayActionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type);

/**
 * Unregisters a check assertion delegate for a specific controller and type.
 * @param env           JNI environment
 * @param obj           Java object
 * @param controller    Controller name
 * @param type          Assertion type
 */
JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_unregisterCheckAssertionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type);

/**
 * Gets the current output information where reports are being saved.
 * @param env    JNI environment
 * @param obj    Java object
 * @return OutputInfo object containing valid output path flag and output path
 */
JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getCurrentOutputInfoNative(
    JNIEnv* env,
    jobject obj);

/**
 * Gets the list of available timelines from the configured timeline repository.
 * @param env    JNI environment
 * @param obj    Java object
 * @return ArrayList of TimelineInfo objects for each valid timeline found
 */
JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getAvailableTimelinesNative(
    JNIEnv* env,
    jobject obj);

/**
 * Pauses the active timeline execution.
 * @param env    JNI environment
 * @param obj    Java object
 * @return True if successfully paused, false if no timeline is running or already paused.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_pauseTimelineNative(
    JNIEnv* env,
    jobject obj);

/**
 * Resumes a previously paused timeline execution.
 * @param env    JNI environment
 * @param obj    Java object
 * @return True if successfully resumed, false if no timeline is running or not paused.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_resumeTimelineNative(
    JNIEnv* env,
    jobject obj);

/**
 * Cancels the active timeline execution.
 * @param env    JNI environment
 * @param obj    Java object
 * @return True if a timeline was cancelled, false if no timeline was in progress.
 */
JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_cancelTimelineNative(
    JNIEnv* env,
    jobject obj);

/**
 * Gets the current timeline execution status.
 * @param env    JNI environment
 * @param obj    Java object
 * @return TimelineStatus object containing state, step counts, timing, and current test step info.
 */
JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getTimelineStatusNative(
    JNIEnv* env,
    jobject obj);

#ifdef __cplusplus
}
#endif
