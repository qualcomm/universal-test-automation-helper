/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#if defined(__ANDROID__)

#include "jni/priority_queue.h"
#include "manager.h"

using namespace qualcomm::automation_core_library;

JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_EnqueuePriorityAction(JNIEnv* jenv, jobject, jstring jname, jstring jargs, jint jtimeout, jboolean jabort_on_fail)
{
    const char* name = jenv->GetStringUTFChars(jname, nullptr);
    const char* args = jenv->GetStringUTFChars(jargs, nullptr);
    const int timeout = jtimeout;
    bool abort_on_fail = jabort_on_fail == JNI_TRUE;
    Manager::GetInstance().EnqueuePriorityAction(name, args, timeout, abort_on_fail);
    jenv->ReleaseStringUTFChars(jname, name);
    jenv->ReleaseStringUTFChars(jargs, args);
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_EnqueuePriorityAssertion(JNIEnv* jenv, jobject, jstring jname, jstring jargs, jint jduration, jint jtimeout, jboolean jabort_on_fail)
{
    const char* name = jenv->GetStringUTFChars(jname, nullptr);
    const char* args = jenv->GetStringUTFChars(jargs, nullptr);
    const int duration = jduration;
    const int timeout = jtimeout;
    bool abort_on_fail = jabort_on_fail == JNI_TRUE;
    Manager::GetInstance().EnqueuePriorityAssert(name, args, duration, timeout, abort_on_fail);
    jenv->ReleaseStringUTFChars(jname, name);
    jenv->ReleaseStringUTFChars(jargs, args);
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_automation_CoreAPI_AutoStartTimeline(JNIEnv* jenv, jobject, jstring jname)
{
    const char* name = jenv->GetStringUTFChars(jname, nullptr);
    Manager::GetInstance().SaveAutoStartTimeline(name);
    jenv->ReleaseStringUTFChars(jname, name);
}

#endif
