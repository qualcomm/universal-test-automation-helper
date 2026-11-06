/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#if defined(__ANDROID__)

#include <jni.h>

#ifdef __cplusplus
extern "C"
{
#endif
    /**
     * Manually enqueue a new high priority action.
     * This queue will run immediately after the current step ends.
     * @param name           Action to play.
     * @param args           Action arguments.
     * @param timeout        Action timeout.
     * @param abort_on_fail    Indicates if the action should abort on failure.
     */
    JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_EnqueuePriorityAction(JNIEnv*, jobject, jstring jname, jstring jargs, jint jtimeout, jboolean jabort_on_fail);

    /**
     * Manually enqueue a new high priority assert.
     * This queue will run immediately after the current step ends.
     * @param name           Assert to check.
     * @param args           Assert arguments.
     * @param duration       Assert duration.
     * @param timeout        Assert timeout.
     * @param abort_on_fail    Indicates if the assert should abort on failure.
     */
    JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_EnqueuePriorityAssertion(JNIEnv*, jobject, jstring jname, jstring jargs, jint jduration, jint jtimeout, jboolean jabort_on_fail);

    /**
     * Start timeline from commandline arg "timeline".
     * @param name    timeline filename.
     */
    JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_AutoStartTimeline(JNIEnv*, jobject, jstring jname);
#ifdef __cplusplus
}
#endif

#endif
