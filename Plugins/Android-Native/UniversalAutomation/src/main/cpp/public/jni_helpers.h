/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <jni.h>
#include <cstring>
#include <string>
#include "automation_core_library.h"

/**
 * Macro to convert jstring to char array with safe bounds checking.
 * @param dest_char_array    Destination char array
 * @param src_jstring        Source jstring
 * @param env                JNI environment pointer
 */
#define UA_JSTRING_TO_CHAR_ARRAY(dest_char_array, src_jstring, env)          \
    if (const char* temp_str = (env)->GetStringUTFChars((src_jstring), nullptr)) \
    {                                                                        \
        strncpy((dest_char_array), temp_str, sizeof(dest_char_array) - 1);   \
        (dest_char_array)[sizeof(dest_char_array) - 1] = '\0';               \
        (env)->ReleaseStringUTFChars((src_jstring), temp_str);               \
    }                                                                        \
    else                                                                     \
    {                                                                        \
        (dest_char_array)[0] = '\0';                                         \
    }

/**
 * Macro to convert jstring to std::string.
 * @param dest_std_string    Destination std::string variable
 * @param src_jstring        Source jstring
 * @param env                JNI environment pointer
 */
#define UA_JSTRING_TO_STD_STRING(dest_std_string, src_jstring, env)          \
    if (const char* temp_str = (env)->GetStringUTFChars((src_jstring), nullptr)) \
    {                                                                        \
        (dest_std_string) = std::string(temp_str);                           \
        (env)->ReleaseStringUTFChars((src_jstring), temp_str);               \
    }                                                                        \
    else                                                                     \
    {                                                                        \
        (dest_std_string) = std::string();                                   \
    }

/**
 * Key type used to identify a registered hook by controller and type name.
 * Used as the key in the play-action and check-assertion callback maps.
 */
struct HookKey
{
    std::string controller;
    std::string type;

    /**
     * Less-than comparison operator required for use as a std::map key.
     * @param other    The other HookKey to compare against.
     * @return True if this key is ordered before other.
     */
    bool operator<(const HookKey& other) const
    {
        if (controller != other.controller)
        {
            return controller < other.controller;
        }
        return type < other.type;
    }
};

/**
 * Get JNI environment for the current thread.
 * Attaches the thread if necessary.
 * @param jvm    The JavaVM pointer.
 * @return JNIEnv pointer for the current thread, or nullptr if failed.
 */
inline JNIEnv* GetJNIEnv(JavaVM* jvm)
{
    if (!jvm)
    {
        return nullptr;
    }

    JNIEnv* env = nullptr;
    jint result = jvm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
    if (result == JNI_EDETACHED)
    {
        jvm->AttachCurrentThread(&env, nullptr);
    }
    return env;
}

/**
 * Convert Java execution result integer to native ACL enum.
 * @param result    Enum value of Execution Result in jni int wrapper.
 * @return The native ACL_ExecutionResult enum value.
 */
inline ACL_ExecutionResult ConvertToNativeExecutionResult(jint result)
{
    switch (result)
    {
        case 0:
            return ACL_EXEC_PENDING;
        case 1:
            return ACL_EXEC_EXECUTED;
        case 2:
            return ACL_EXEC_FAILURE_GENERIC;
        case 3:
            return ACL_EXEC_FAILURE_PARSE_ARGUMENTS;
        case 4:
            return ACL_EXEC_FAILURE_INVALID_ARGUMENTS;
        case 5:
            return ACL_EXEC_FAILURE_CONDITIONS_NOT_MET;
        case 6:
            return ACL_EXEC_ERROR;
        default:
            return ACL_EXEC_ERROR;
    }
}

/**
 * Convert Java assertion result integer to native ACL enum.
 * @param result    Enum value of Assertion Result in jni int wrapper.
 * @return The native ACL_AssertionCheckResult enum value.
 */
inline ACL_AssertionCheckResult ConvertToNativeAssertionCheckResult(jint result)
{
    switch (result)
    {
        case 0:
            return ACL_ASSERTION_PASSED;
        case 1:
            return ACL_ASSERTION_FAILED;
        case 2:
            return ACL_ASSERTION_ERROR;
        default:
            return ACL_ASSERTION_ERROR;
    }
}

/**
 * Convert Java log verbosity integer to native ACL enum.
 * @param verbosity    Enum value of verbosity in jni int wrapper.
 * @return The native ACL_LogVerbosity enum value.
 */
inline ACL_LogVerbosity ConvertToNativeLogVerbosity(jint verbosity)
{
    switch (verbosity)
    {
        case 0:
            return ACL_LOG_VERBOSE;
        case 1:
            return ACL_LOG_DEBUG;
        case 2:
            return ACL_LOG_INFO;
        case 3:
            return ACL_LOG_WARNING;
        case 4:
            return ACL_LOG_ERROR;
        case 5:
            return ACL_LOG_FATAL;
        default:
            return ACL_LOG_INFO;
    }
}

/**
 * Convert Java ActionResult object to native ACL_ActionResult.
 * @param env           JNI environment pointer.
 * @param result_obj    Action result object in jni object wrapper.
 * @return The native ACL_ActionResult structure.
 */
inline ACL_ActionResult ConvertToNativeActionResult(JNIEnv* env, jobject result_obj)
{
    ACL_ActionResult result = {ACL_EXEC_EXECUTED, ""};

    if (!result_obj)
    {
        return result;
    }

    jclass result_class = env->GetObjectClass(result_obj);
    jfieldID execution_result_field = env->GetFieldID(result_class, "executionResult", "I");
    jfieldID comment_field = env->GetFieldID(result_class, "comment", "Ljava/lang/String;");

    if (execution_result_field && comment_field)
    {
        jint exec_result = env->GetIntField(result_obj, execution_result_field);
        result.execution_result = ConvertToNativeExecutionResult(exec_result);

        jstring j_comment = static_cast<jstring>(env->GetObjectField(result_obj, comment_field));
        if (j_comment)
        {
            UA_JSTRING_TO_CHAR_ARRAY(result.comment, j_comment, env);
            env->DeleteLocalRef(j_comment);
        }
    }

    env->DeleteLocalRef(result_class);
    return result;
}

/**
 * Convert Java AssertionResult object to native ACL_AssertionResult.
 * @param env           JNI environment pointer.
 * @param result_obj    Assertion result object in jni object wrapper.
 * @return The native ACL_AssertionResult structure.
 */
inline ACL_AssertionResult ConvertToNativeAssertionResult(JNIEnv* env, jobject result_obj)
{
    ACL_AssertionResult result = {ACL_EXEC_EXECUTED, ACL_ASSERTION_PASSED, ""};

    if (!result_obj)
    {
        return result;
    }

    jclass result_class = env->GetObjectClass(result_obj);
    jfieldID execution_result_field = env->GetFieldID(result_class, "executionResult", "I");
    jfieldID assertion_result_field = env->GetFieldID(result_class, "assertionResult", "I");
    jfieldID comment_field = env->GetFieldID(result_class, "comment", "Ljava/lang/String;");

    if (execution_result_field && assertion_result_field && comment_field)
    {
        jint exec_result = env->GetIntField(result_obj, execution_result_field);
        jint assert_result = env->GetIntField(result_obj, assertion_result_field);
        result.execution_result = ConvertToNativeExecutionResult(exec_result);
        result.assertion_check_result = ConvertToNativeAssertionCheckResult(assert_result);

        jstring j_comment = static_cast<jstring>(env->GetObjectField(result_obj, comment_field));
        if (j_comment)
        {
            UA_JSTRING_TO_CHAR_ARRAY(result.comment, j_comment, env);
            env->DeleteLocalRef(j_comment);
        }
    }

    env->DeleteLocalRef(result_class);
    return result;
}
