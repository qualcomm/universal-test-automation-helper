/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "universal_automation_wrapper.h"
#include "jni_helpers.h"
#include "automation_core_library.h"
#include <map>
#include <android/log.h>

#define UA_LOG_TAG "UniversalAutomation"
#define UA_LOGI(...) __android_log_print(ANDROID_LOG_INFO, UA_LOG_TAG, __VA_ARGS__)

/* ======================================== */
/* STATIC VARIABLES (Global State) and JNI LIFECYCLE */
/* ======================================== */

/* Global JavaVM pointer for callback access from native threads */
static JavaVM* jvm = nullptr;

/* Global reference to UniversalAutomation object for callbacks */
static jobject callbacks = nullptr;

/* Map of registered play action callbacks by controller/type */
static std::map<HookKey, jobject> play_action_callbacks;

/* Map of registered check assertion callbacks by controller/type */
static std::map<HookKey, jobject> check_assertion_callbacks;

/*
 * JNI_OnLoad is called when the native library is loaded.
 * Saves the JavaVM pointer for multithread responses.
 */
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved)
{
    jvm = vm;
    return JNI_VERSION_1_6;
}

/*
 * JNI_OnUnload is called when the native library is unloaded.
 * Cleans up all global references to prevent memory leaks.
 */
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM* vm, void* reserved)
{
    JNIEnv* env = GetJNIEnv(vm);
    if (!env)
    {
        return;
    }

    /* Clean up global callback reference */
    if (callbacks)
    {
        env->DeleteGlobalRef(callbacks);
        callbacks = nullptr;
    }

    /* Clean up all play action callback references */
    for (auto& pair : play_action_callbacks)
    {
        env->DeleteGlobalRef(pair.second);
    }
    play_action_callbacks.clear();

    /* Clean up all check assertion callback references */
    for (auto& pair : check_assertion_callbacks)
    {
        env->DeleteGlobalRef(pair.second);
    }
    check_assertion_callbacks.clear();

    jvm = nullptr;
}

/* ======================================== */
/* AUTOMATION CORE LIBRARY BRIDGE CALLBACKS */
/* ======================================== */


static void OnStartedTimelineBridge(const char* timeline_name)
{
    if (!callbacks)
    {
        return;
    }

    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return;
    }

    jclass callback_class = env->GetObjectClass(callbacks);
    jmethodID method_id = env->GetMethodID(callback_class, "onStartedTimeline", "(Ljava/lang/String;)V");
    if (method_id)
    {
        jstring j_timeline_name = env->NewStringUTF(timeline_name);
        env->CallVoidMethod(callbacks, method_id, j_timeline_name);
        env->DeleteLocalRef(j_timeline_name);
    }
    env->DeleteLocalRef(callback_class);
}

static void OnFinishedTimelineBridge(const char* timeline_name, ACL_TimelineFinishedData data)
{
    if (!callbacks)
    {
        return;
    }

    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return;
    }

    jclass callback_class = env->GetObjectClass(callbacks);
    jmethodID method_id = env->GetMethodID(callback_class, "onFinishedTimeline", "(Ljava/lang/String;ILjava/lang/String;)V");
    if (method_id)
    {
        jstring j_timeline_name = env->NewStringUTF(timeline_name);
        jstring j_comment = env->NewStringUTF(data.comment);
        env->CallVoidMethod(callbacks, method_id, j_timeline_name, static_cast<jint>(data.finished_reason), j_comment);
        env->DeleteLocalRef(j_timeline_name);
        env->DeleteLocalRef(j_comment);
    }
    env->DeleteLocalRef(callback_class);
}

static void OnStartedSequenceBridge(const char* sequence_name)
{
    if (!callbacks)
    {
        return;
    }

    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return;
    }

    jclass callback_class = env->GetObjectClass(callbacks);
    jmethodID method_id = env->GetMethodID(callback_class, "onStartedSequence", "(Ljava/lang/String;)V");
    if (method_id)
    {
        jstring j_sequence_name = env->NewStringUTF(sequence_name);
        env->CallVoidMethod(callbacks, method_id, j_sequence_name);
        env->DeleteLocalRef(j_sequence_name);
    }
    env->DeleteLocalRef(callback_class);
}

static void OnFinishedSequenceBridge(const char* sequence_name)
{
    if (!callbacks)
    {
        return;
    }

    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return;
    }

    jclass callback_class = env->GetObjectClass(callbacks);
    jmethodID method_id = env->GetMethodID(callback_class, "onFinishedSequence", "(Ljava/lang/String;)V");
    if (method_id)
    {
        jstring j_sequence_name = env->NewStringUTF(sequence_name);
        env->CallVoidMethod(callbacks, method_id, j_sequence_name);
        env->DeleteLocalRef(j_sequence_name);
    }
    env->DeleteLocalRef(callback_class);
}

static jobject BuildArgumentsMap(JNIEnv* env, const ACL_Arguments& args)
{
    jclass hash_map_class = env->FindClass("java/util/HashMap");
    jmethodID hash_map_init = env->GetMethodID(hash_map_class, "<init>", "(I)V");
    jmethodID hash_map_put = env->GetMethodID(hash_map_class, "put", "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");

    jobject map = env->NewObject(hash_map_class, hash_map_init, args.number_of_arguments);
    for (int i = 0; i < args.number_of_arguments; i++)
    {
        jstring key = env->NewStringUTF(args.arguments[i].key);
        jstring value = env->NewStringUTF(args.arguments[i].value);
        jobject prev = env->CallObjectMethod(map, hash_map_put, key, value);
        env->DeleteLocalRef(key);
        env->DeleteLocalRef(value);
        if (prev)
        {
            env->DeleteLocalRef(prev);
        }
    }
    env->DeleteLocalRef(hash_map_class);
    return map;
}

static void OnTestStepFinishedBridge(ACL_TestStepFinishedData test_step_finished_data)
{
    if (!callbacks)
    {
        return;
    }

    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return;
    }

    jclass callback_class = env->GetObjectClass(callbacks);
    jmethodID method_id = env->GetMethodID(callback_class, "onTestStepFinished",
                                           "(ILjava/lang/String;Ljava/lang/String;Ljava/util/Map;Ljava/lang/String;ZLjava/lang/String;)V");
    if (method_id)
    {
        jstring j_controller = env->NewStringUTF(test_step_finished_data.hook.hook_key.controller);
        jstring j_type = env->NewStringUTF(test_step_finished_data.hook.hook_key.type);
        jobject j_arguments = BuildArgumentsMap(env, test_step_finished_data.hook.hook_arguments);
        jstring j_label = env->NewStringUTF(test_step_finished_data.hook.label);
        jstring j_comment = env->NewStringUTF(test_step_finished_data.comment);
        env->CallVoidMethod(callbacks, method_id,
                            static_cast<jint>(test_step_finished_data.type),
                            j_controller,
                            j_type,
                            j_arguments,
                            j_label,
                            static_cast<jboolean>(test_step_finished_data.has_success ? JNI_TRUE : JNI_FALSE),
                            j_comment);
        env->DeleteLocalRef(j_controller);
        env->DeleteLocalRef(j_type);
        env->DeleteLocalRef(j_arguments);
        env->DeleteLocalRef(j_label);
        env->DeleteLocalRef(j_comment);
    }
    env->DeleteLocalRef(callback_class);
}

static ACL_ActionResult OnPlayActionGeneric(ACL_HookData hook_data)
{
    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return {ACL_EXEC_ERROR, "Failed to get JNI environment"};
    }

    HookKey key = {hook_data.hook_key.controller, hook_data.hook_key.type};
    auto it = play_action_callbacks.find(key);

    if (it == play_action_callbacks.end())
    {
        return {ACL_EXEC_ERROR, "Not found any play action delegate"};
    }

    jobject callback_obj = it->second;
    jclass callback_class = env->GetObjectClass(callback_obj);
    jmethodID method_id = env->GetMethodID(callback_class, "invoke", "(Ljava/util/Map;Ljava/lang/String;)Lcom/qualcomm/qti/universalautomation/ActionResult;");

    if (!method_id)
    {
        env->DeleteLocalRef(callback_class);
        return {ACL_EXEC_ERROR, "Failed to find callback method"};
    }

    jobject j_arguments = BuildArgumentsMap(env, hook_data.hook_arguments);
    jstring j_label = env->NewStringUTF(hook_data.label);
    jobject result_obj = env->CallObjectMethod(callback_obj, method_id, j_arguments, j_label);
    env->DeleteLocalRef(j_arguments);
    env->DeleteLocalRef(j_label);
    env->DeleteLocalRef(callback_class);

    if (!result_obj)
    {
        return {ACL_EXEC_ERROR, "Callback returned null result"};
    }

    ACL_ActionResult result = ConvertToNativeActionResult(env, result_obj);
    env->DeleteLocalRef(result_obj);
    return result;
}

static ACL_AssertionResult OnCheckAssertGeneric(ACL_HookData hook_data)
{
    JNIEnv* env = GetJNIEnv(jvm);
    if (!env)
    {
        return {ACL_EXEC_ERROR, ACL_ASSERTION_ERROR, "Failed to get JNI environment"};
    }

    HookKey key = {hook_data.hook_key.controller, hook_data.hook_key.type};
    auto it = check_assertion_callbacks.find(key);
    if (it == check_assertion_callbacks.end())
    {
        return {ACL_EXEC_ERROR, ACL_ASSERTION_ERROR, "Not found any check assertion delegate"};
    }

    jobject callback_obj = it->second;
    jclass callback_class = env->GetObjectClass(callback_obj);
    jmethodID method_id = env->GetMethodID(callback_class, "invoke", "(Ljava/util/Map;Ljava/lang/String;)Lcom/qualcomm/qti/universalautomation/AssertionResult;");
    if (!method_id)
    {
        env->DeleteLocalRef(callback_class);
        return {ACL_EXEC_ERROR, ACL_ASSERTION_ERROR, "Failed to find callback method"};
    }

    jobject j_arguments = BuildArgumentsMap(env, hook_data.hook_arguments);
    jstring j_label = env->NewStringUTF(hook_data.label);
    jobject result_obj = env->CallObjectMethod(callback_obj, method_id, j_arguments, j_label);
    env->DeleteLocalRef(j_arguments);
    env->DeleteLocalRef(j_label);
    env->DeleteLocalRef(callback_class);

    if (!result_obj)
    {
        return {ACL_EXEC_ERROR, ACL_ASSERTION_ERROR, "Callback returned null result"};
    }

    ACL_AssertionResult result = ConvertToNativeAssertionResult(env, result_obj);
    env->DeleteLocalRef(result_obj);
    return result;
}

static void RegisterAutomationCoreDelegates(JNIEnv* env, jobject obj)
{
    if (callbacks)
    {
        env->DeleteGlobalRef(callbacks);
    }
    callbacks = env->NewGlobalRef(obj);

    ACL_RegisterStartedTimelineDelegate(&OnStartedTimelineBridge);
    ACL_RegisterFinishedTimelineDelegate(&OnFinishedTimelineBridge);
    ACL_RegisterStartedSequenceDelegate(&OnStartedSequenceBridge);
    ACL_RegisterFinishedSequenceDelegate(&OnFinishedSequenceBridge);
    ACL_RegisterTestStepFinishedDelegate(&OnTestStepFinishedBridge);

    ACL_HookKey empty_key = {"", ""};
    ACL_RegisterPlayActionDelegate(empty_key, &OnPlayActionGeneric);
    ACL_RegisterCheckAssertionDelegate(empty_key, &OnCheckAssertGeneric);
}

/* ======================================== */
/* JNI EXPORTED FUNCTIONS */
/* ======================================== */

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
    jint min_log_verbosity_level)
{
    static bool is_initialized = false;
    if (is_initialized)
    {
        return JNI_FALSE;
    }

    RegisterAutomationCoreDelegates(env, obj);

    ACL_TestAutomationSettings settings = {0};

    UA_JSTRING_TO_CHAR_ARRAY(settings.app_id, app_id, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.app_version, app_version, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.settings_paths.root_folder, root_folder, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.settings_paths.dictionary_repository, dictionary_repository, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.settings_paths.timeline_repository, timeline_repository, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.settings_paths.output_folder, output_folder, env);
    UA_JSTRING_TO_CHAR_ARRAY(settings.report_format_culture, report_format_culture, env);

    settings.use_user_document_dir_as_root_for_windows = false;
    settings.enable_reporting = (enable_reporting == JNI_TRUE);
    settings.use_semicolon_separator = (use_semicolon_separator == JNI_TRUE);
    settings.min_log_verbosity_level = ConvertToNativeLogVerbosity(min_log_verbosity_level);

    is_initialized = true;

    return ACL_Initialize(&settings) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_updateNative(
    JNIEnv* env,
    jobject obj,
    jfloat delta_time)
{
    ACL_Update(delta_time);
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_submitPerformanceMetrics(
    JNIEnv* env,
    jobject obj,
    jfloat fps,
    jfloat average_fps)
{
    ACL_MetricsData metrics_data = {};
    metrics_data.frames_per_second = fps;
    metrics_data.frames_per_second_average = average_fps;

    ACL_AdditionalMetricsData additional_data = {};
    ACL_SubmitPerformanceMetrics(&metrics_data, &additional_data);
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_startTimelineNative(
    JNIEnv* env,
    jobject obj,
    jstring timeline_name)
{
    const char* raw_timeline_name = env->GetStringUTFChars(timeline_name, nullptr);
    bool result = ACL_StartTimeline(raw_timeline_name);
    env->ReleaseStringUTFChars(timeline_name, raw_timeline_name);
    return result ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_registerPlayActionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type,
    jobject callback)
{
    const char* controller_str = env->GetStringUTFChars(controller, nullptr);
    const char* type_str = env->GetStringUTFChars(type, nullptr);

    HookKey key = {controller_str, type_str};

    auto it = play_action_callbacks.find(key);
    if (it != play_action_callbacks.end())
    {
        env->ReleaseStringUTFChars(controller, controller_str);
        env->ReleaseStringUTFChars(type, type_str);
        return JNI_FALSE;
    }

    play_action_callbacks[key] = env->NewGlobalRef(callback);
    env->ReleaseStringUTFChars(controller, controller_str);
    env->ReleaseStringUTFChars(type, type_str);
    return JNI_TRUE;
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_registerCheckAssertionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type,
    jobject callback)
{
    const char* controller_str = env->GetStringUTFChars(controller, nullptr);
    const char* type_str = env->GetStringUTFChars(type, nullptr);

    HookKey key = {controller_str, type_str};

    auto it = check_assertion_callbacks.find(key);
    if (it != check_assertion_callbacks.end())
    {
        env->ReleaseStringUTFChars(controller, controller_str);
        env->ReleaseStringUTFChars(type, type_str);
        return JNI_FALSE;
    }

    check_assertion_callbacks[key] = env->NewGlobalRef(callback);
    env->ReleaseStringUTFChars(controller, controller_str);
    env->ReleaseStringUTFChars(type, type_str);
    return JNI_TRUE;
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_unregisterPlayActionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type)
{
    std::string controller_str, type_str;
    UA_JSTRING_TO_STD_STRING(controller_str, controller, env);
    UA_JSTRING_TO_STD_STRING(type_str, type, env);

    HookKey key = {controller_str, type_str};

    auto it = play_action_callbacks.find(key);
    if (it != play_action_callbacks.end())
    {
        env->DeleteGlobalRef(it->second);
        play_action_callbacks.erase(it);
    }

    ACL_HookKey acl_key = {};
    UA_JSTRING_TO_CHAR_ARRAY(acl_key.controller, controller, env);
    UA_JSTRING_TO_CHAR_ARRAY(acl_key.type, type, env);
    ACL_UnregisterPlayActionDelegate(acl_key);
}

JNIEXPORT void JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_unregisterCheckAssertionDelegate(
    JNIEnv* env,
    jobject obj,
    jstring controller,
    jstring type)
{
    std::string controller_str, type_str;
    UA_JSTRING_TO_STD_STRING(controller_str, controller, env);
    UA_JSTRING_TO_STD_STRING(type_str, type, env);

    HookKey key = {controller_str, type_str};

    auto it = check_assertion_callbacks.find(key);
    if (it != check_assertion_callbacks.end())
    {
        env->DeleteGlobalRef(it->second);
        check_assertion_callbacks.erase(it);
    }

    ACL_HookKey acl_key = {};
    UA_JSTRING_TO_CHAR_ARRAY(acl_key.controller, controller, env);
    UA_JSTRING_TO_CHAR_ARRAY(acl_key.type, type, env);
    ACL_UnregisterCheckAssertionDelegate(acl_key);
}

JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getAvailableTimelinesNative(
    JNIEnv* env,
    jobject obj)
{
    /* Resolve TimelineInfo class and constructor first to fail fast before allocating any objects */
    jclass timeline_info_class = env->FindClass("com/qualcomm/qti/universalautomation/TimelineInfo");
    if (!timeline_info_class)
    {
        return nullptr;
    }
    jmethodID timeline_info_constructor = env->GetMethodID(timeline_info_class, "<init>", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
    if (!timeline_info_constructor)
    {
        return nullptr;
    }

    /* Create the result ArrayList and populate it with TimelineInfo entries */
    jclass array_list_class = env->FindClass("java/util/ArrayList");
    jmethodID array_list_constructor = env->GetMethodID(array_list_class, "<init>", "()V");
    jmethodID array_list_add = env->GetMethodID(array_list_class, "add", "(Ljava/lang/Object;)Z");
    jobject result_list = env->NewObject(array_list_class, array_list_constructor);

    ACL_AvailableTimelines native_timelines = ACL_GetAvailableTimelines();
    for (int i = 0; i < native_timelines.timelines_count; i++)
    {
        const ACL_TimelineInfo& entry = native_timelines.timelines[i];

        jstring j_file_name = env->NewStringUTF(entry.file_name);
        jstring j_name = env->NewStringUTF(entry.name);
        jstring j_description = env->NewStringUTF(entry.description);
        jstring j_estimated_time = env->NewStringUTF(entry.estimated_time);

        jobject timeline_info_obj = env->NewObject(timeline_info_class, timeline_info_constructor,
                                                 j_file_name, j_name, j_description, j_estimated_time);

        env->CallBooleanMethod(result_list, array_list_add, timeline_info_obj);

        env->DeleteLocalRef(j_file_name);
        env->DeleteLocalRef(j_name);
        env->DeleteLocalRef(j_description);
        env->DeleteLocalRef(j_estimated_time);
        env->DeleteLocalRef(timeline_info_obj);
    }

    env->DeleteLocalRef(array_list_class);
    env->DeleteLocalRef(timeline_info_class);

    return result_list;
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_pauseTimelineNative(
    JNIEnv* env,
    jobject obj)
{
    return ACL_PauseTimeline() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_resumeTimelineNative(
    JNIEnv* env,
    jobject obj)
{
    return ACL_ResumeTimeline() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_cancelTimelineNative(
    JNIEnv* env,
    jobject obj)
{
    return ACL_CancelTimeline() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getTimelineStatusNative(
    JNIEnv* env,
    jobject obj)
{
    ACL_TimelineStatus native_status = ACL_GetTimelineStatus();

    /* Build ETestStepStatus enum value from ordinal. */
    jclass test_step_status_class = env->FindClass("com/qualcomm/qti/universalautomation/ETestStepStatus");
    if (!test_step_status_class)
    {
        return nullptr;
    }
    jmethodID test_step_status_values = env->GetStaticMethodID(test_step_status_class, "values",
                                                             "()[Lcom/qualcomm/qti/universalautomation/ETestStepStatus;");
    jobjectArray test_step_status_array = static_cast<jobjectArray>(env->CallStaticObjectMethod(test_step_status_class, test_step_status_values));
    jint step_status_ordinal = static_cast<jint>(native_status.current_test_step.status);
    if (step_status_ordinal < 0 || step_status_ordinal >= env->GetArrayLength(test_step_status_array))
    {
        step_status_ordinal = 0;
    }
    jobject step_status_value = env->GetObjectArrayElement(test_step_status_array, step_status_ordinal);
    env->DeleteLocalRef(test_step_status_array);
    env->DeleteLocalRef(test_step_status_class);

    /* Build HookData for the current test step. */
    jclass hook_data_class = env->FindClass("com/qualcomm/qti/universalautomation/HookData");
    if (!hook_data_class)
    {
        env->DeleteLocalRef(step_status_value);
        return nullptr;
    }
    jmethodID hook_data_ctor = env->GetMethodID(hook_data_class, "<init>",
                                              "(Ljava/lang/String;Ljava/lang/String;Ljava/util/Map;Ljava/lang/String;)V");
    if (!hook_data_ctor)
    {
        env->DeleteLocalRef(hook_data_class);
        env->DeleteLocalRef(step_status_value);
        return nullptr;
    }

    const ACL_HookData& step_hook_data = native_status.current_test_step.hook_data;
    jstring j_hook_controller = env->NewStringUTF(step_hook_data.hook_key.controller);
    jstring j_hook_type = env->NewStringUTF(step_hook_data.hook_key.type);
    jobject j_hook_arguments = BuildArgumentsMap(env, step_hook_data.hook_arguments);
    jstring j_hook_label = env->NewStringUTF(step_hook_data.label);
    jobject hook_data_obj = env->NewObject(hook_data_class, hook_data_ctor,
                                          j_hook_controller, j_hook_type, j_hook_arguments, j_hook_label);
    env->DeleteLocalRef(j_hook_controller);
    env->DeleteLocalRef(j_hook_type);
    env->DeleteLocalRef(j_hook_arguments);
    env->DeleteLocalRef(j_hook_label);
    env->DeleteLocalRef(hook_data_class);

    /* Build CurrentTestStepData. */
    jclass step_data_class = env->FindClass("com/qualcomm/qti/universalautomation/CurrentTestStepData");
    if (!step_data_class)
    {
        env->DeleteLocalRef(hook_data_obj);
        env->DeleteLocalRef(step_status_value);
        return nullptr;
    }
    jmethodID step_data_ctor = env->GetMethodID(step_data_class, "<init>",
                                              "(Ljava/lang/String;Ljava/lang/String;Lcom/qualcomm/qti/universalautomation/HookData;Lcom/qualcomm/qti/universalautomation/ETestStepStatus;)V");
    if (!step_data_ctor)
    {
        env->DeleteLocalRef(step_data_class);
        env->DeleteLocalRef(hook_data_obj);
        env->DeleteLocalRef(step_status_value);
        return nullptr;
    }

    jstring j_step_name = env->NewStringUTF(native_status.current_test_step.name);
    jstring j_step_description = env->NewStringUTF(native_status.current_test_step.description);
    jobject step_data_obj = env->NewObject(step_data_class, step_data_ctor,
                                          j_step_name, j_step_description, hook_data_obj, step_status_value);
    env->DeleteLocalRef(j_step_name);
    env->DeleteLocalRef(j_step_description);
    env->DeleteLocalRef(hook_data_obj);
    env->DeleteLocalRef(step_status_value);
    env->DeleteLocalRef(step_data_class);

    /* Build TimelineState enum value from ordinal. */
    jclass timeline_state_class = env->FindClass("com/qualcomm/qti/universalautomation/TimelineState");
    if (!timeline_state_class)
    {
        env->DeleteLocalRef(step_data_obj);
        return nullptr;
    }
    jmethodID timeline_state_values = env->GetStaticMethodID(timeline_state_class, "values",
                                                           "()[Lcom/qualcomm/qti/universalautomation/TimelineState;");
    jobjectArray timeline_state_array = static_cast<jobjectArray>(env->CallStaticObjectMethod(timeline_state_class, timeline_state_values));
    jint state_ordinal = static_cast<jint>(native_status.state);
    if (state_ordinal < 0 || state_ordinal >= env->GetArrayLength(timeline_state_array))
    {
        state_ordinal = 0;
    }
    jobject state_value = env->GetObjectArrayElement(timeline_state_array, state_ordinal);
    env->DeleteLocalRef(timeline_state_array);
    env->DeleteLocalRef(timeline_state_class);

    /* Build TimelineInfo for the currently active timeline. */
    jclass timeline_info_class = env->FindClass("com/qualcomm/qti/universalautomation/TimelineInfo");
    if (!timeline_info_class)
    {
        env->DeleteLocalRef(step_data_obj);
        env->DeleteLocalRef(state_value);
        return nullptr;
    }
    jmethodID timeline_info_ctor = env->GetMethodID(timeline_info_class, "<init>",
                                                   "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
    if (!timeline_info_ctor)
    {
        env->DeleteLocalRef(timeline_info_class);
        env->DeleteLocalRef(step_data_obj);
        env->DeleteLocalRef(state_value);
        return nullptr;
    }

    const ACL_TimelineInfo& native_timeline_info = native_status.timeline_info;
    jstring j_timeline_file_name = env->NewStringUTF(native_timeline_info.file_name);
    jstring j_timeline_name = env->NewStringUTF(native_timeline_info.name);
    jstring j_timeline_description = env->NewStringUTF(native_timeline_info.description);
    jstring j_timeline_estimated_time = env->NewStringUTF(native_timeline_info.estimated_time);
    jobject timeline_info_obj = env->NewObject(timeline_info_class, timeline_info_ctor,
                                             j_timeline_file_name, j_timeline_name, j_timeline_description, j_timeline_estimated_time);
    env->DeleteLocalRef(j_timeline_file_name);
    env->DeleteLocalRef(j_timeline_name);
    env->DeleteLocalRef(j_timeline_description);
    env->DeleteLocalRef(j_timeline_estimated_time);
    env->DeleteLocalRef(timeline_info_class);

    /* Build TimelineStatus. */
    jclass timeline_status_class = env->FindClass("com/qualcomm/qti/universalautomation/TimelineStatus");
    if (!timeline_status_class)
    {
        env->DeleteLocalRef(step_data_obj);
        env->DeleteLocalRef(state_value);
        env->DeleteLocalRef(timeline_info_obj);
        return nullptr;
    }
    jmethodID timeline_status_ctor = env->GetMethodID(timeline_status_class, "<init>",
                                                     "(Lcom/qualcomm/qti/universalautomation/TimelineState;Lcom/qualcomm/qti/universalautomation/TimelineInfo;IIFFFLcom/qualcomm/qti/universalautomation/CurrentTestStepData;)V");
    if (!timeline_status_ctor)
    {
        env->DeleteLocalRef(step_data_obj);
        env->DeleteLocalRef(state_value);
        env->DeleteLocalRef(timeline_info_obj);
        env->DeleteLocalRef(timeline_status_class);
        return nullptr;
    }

    jobject timeline_status_obj = env->NewObject(timeline_status_class, timeline_status_ctor,
                                               state_value,
                                               timeline_info_obj,
                                               static_cast<jint>(native_status.total_steps),
                                               static_cast<jint>(native_status.completed_steps),
                                               static_cast<jfloat>(native_status.running_time),
                                               static_cast<jfloat>(native_status.estimated_time_worst_case_seconds),
                                               static_cast<jfloat>(native_status.estimated_time_best_case_seconds),
                                               step_data_obj);

    env->DeleteLocalRef(step_data_obj);
    env->DeleteLocalRef(state_value);
    env->DeleteLocalRef(timeline_info_obj);
    env->DeleteLocalRef(timeline_status_class);

    return timeline_status_obj;
}

JNIEXPORT jobject JNICALL Java_com_qualcomm_qti_universalautomation_UniversalAutomation_getCurrentOutputInfoNative(
    JNIEnv* env,
    jobject obj)
{
    ACL_OutputInfo native_output_info = ACL_GetCurrentOutputInfo();

    jclass output_info_class = env->FindClass("com/qualcomm/qti/universalautomation/OutputInfo");
    if (!output_info_class)
    {
        return nullptr;
    }

    jmethodID constructor = env->GetMethodID(output_info_class, "<init>", "(ZLjava/lang/String;)V");
    if (!constructor)
    {
        env->DeleteLocalRef(output_info_class);
        return nullptr;
    }

    jstring output_path = env->NewStringUTF(native_output_info.output_path);
    jobject output_info_obj = env->NewObject(output_info_class, constructor,
                                           native_output_info.valid_output_path ? JNI_TRUE : JNI_FALSE,
                                           output_path);

    env->DeleteLocalRef(output_path);
    env->DeleteLocalRef(output_info_class);

    return output_info_obj;
}
