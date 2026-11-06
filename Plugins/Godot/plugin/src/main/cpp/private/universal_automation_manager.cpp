/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <universal_automation_manager.h>
#include <universal_automation_performance_manager.h>
#include <universal_automation_resources.h>
#include <universal_automation_string_conversion.h>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/main_loop.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/classes/performance.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/scene_tree_timer.hpp>
#include <godot_cpp/classes/script.hpp>
#include <godot_cpp/classes/timer.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

bool UniversalAutomationManager::exit_when_finished_ = true;

#if defined(__ANDROID__)
#include <jni.h>

static JavaVM *jvm = NULL;

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
   JNIEnv *env;
   if (vm->GetEnv((void **)&env, JNI_VERSION_1_6) != JNI_OK)
   	return JNI_ERR;
   jvm = vm;
   return JNI_VERSION_1_6;
}

static JNIEnv* GetJNIEnv()
{
    if (!jvm) { return nullptr; }
    JNIEnv* env = nullptr;
    jint status = jvm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
    if (status == JNI_EDETACHED)
    {
        jvm->AttachCurrentThread(&env, nullptr);
    }
    return env;
}

/* Returns the current Android application context via ActivityThread.
 * Godot 4 GDExtension does not expose the activity directly, so JNI is required. */
static jobject GetActivity(JNIEnv* env)
{
    if (!env) { return nullptr; }
    jclass cls = env->FindClass("android/app/ActivityThread");
    if (!cls) { return nullptr; }
    jobject thread = env->CallStaticObjectMethod(cls, env->GetStaticMethodID(cls, "currentActivityThread", "()Landroid/app/ActivityThread;"));
    jobject app = env->CallObjectMethod(thread, env->GetMethodID(cls, "getApplication", "()Landroid/app/Application;"));
    env->DeleteLocalRef(cls);
    env->DeleteLocalRef(thread);
    return app;
}
#endif

bool UniversalAutomationManager::IsManageExternalStoragePermissionGranted() const
{
#if defined(__ANDROID__)
    JNIEnv* env = GetJNIEnv();
    if (!env) { return true; }
    jclass core_api_class = env->FindClass("com/qualcomm/qti/automation/CoreAPI");
    jmethodID method_id = env->GetStaticMethodID(core_api_class, "isManageExternalStoragePermissionGranted", "()Z");
    jboolean result = env->CallStaticBooleanMethod(core_api_class, method_id);
    env->DeleteLocalRef(core_api_class);
    return static_cast<bool>(result);
#else
    return true;
#endif
}

bool UniversalAutomationManager::LaunchIntentManageExternalStoragePermission()
{
#if defined(__ANDROID__)
    JNIEnv* env = GetJNIEnv();
    if (!env) { return false; }
    jobject activity = GetActivity(env);
    jclass core_api_class = env->FindClass("com/qualcomm/qti/automation/CoreAPI");
    jmethodID method_id = env->GetStaticMethodID(core_api_class, "launchIntentManageExternalStoragePermission", "(Landroid/content/Context;)Z");
    jboolean result = env->CallStaticBooleanMethod(core_api_class, method_id, activity);
    env->DeleteLocalRef(activity);
    env->DeleteLocalRef(core_api_class);
    return static_cast<bool>(result);
#else
    return false;
#endif
}

void UniversalAutomationManager::StartTimeline(const String& timeline_filename)
{
    if (!InitializeAutomationCore())
    {
        return;
    }

    ACL_StartTimeline(UA_GD_STRING_TO_CHAR_POINTER(timeline_filename));
}

bool UniversalAutomationManager::RegisterPlayActionCallable(Ref<UniversalAutomationHookKey> key, Callable play_action_callable)
{
    /* Ensures the callable has the required one-argument signature. */
    int argument_count = play_action_callable.get_argument_count();
    if (argument_count != 1)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::RegisterPlayActionCallable] Invalid number of arguments of callable (1 argument expected)");
        return false;
    }

    /* Rejects invalid or duplicate keys to maintain integrity of the callable map. */
    if (!key.is_valid())
    {
        return false;
    }
    String dictionary_key = key->GetDictionaryKey();
    if (play_action_callable_map_.has(dictionary_key))
    {
        return false;
    }

    /* Stores the callable for later execution during automation playback. */
    play_action_callable_map_[dictionary_key] = play_action_callable;

    UtilityFunctions::print("[UniversalAutomationManager::RegisterPlayActionCallable] Added key: ", key->GetController(), " ", key->GetType());
    return true;
}

bool UniversalAutomationManager::RegisterCheckAssertionCallable(Ref<UniversalAutomationHookKey> key, Callable check_assertion_callable)
{
    /* Ensures the callable has the required one-argument signature. */
    int argument_count = check_assertion_callable.get_argument_count();
    if (argument_count != 1)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::RegisterPlayActionCallable] Invalid number of arguments of callable (1 argument expected)");
        return false;
    }

    /* Rejects invalid or duplicate keys to avoid overwriting existing callables. */
    if (!key.is_valid())
    {
        return false;
    }
    String dictionary_key = key->GetDictionaryKey();
    if (check_assertion_callable_map_.has(dictionary_key))
    {
        return false;
    }

    /* Stores the callable for later execution during automation playback. */
    check_assertion_callable_map_[dictionary_key] = check_assertion_callable;

    UtilityFunctions::print("[UniversalAutomationManager::RegisterCheckAssertionCallable] Added key: ", key->GetController(), " ", key->GetType());
    return true;
}

void UniversalAutomationManager::OnStartedTimeline(const char* timeline_name)
{
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnStartedTimeline] Not found any UniversalAutomationManager");
        return;
    }

    try
    {
        automation_manager->emit_signal("timeline_started", timeline_name);
    }
    catch (...)
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::OnStartedTimeline] Unhandled exception in user code.");
    }
}

void UniversalAutomationManager::OnFinishedTimeline(const char* timeline_name, ACL_TimelineFinishedData data)
{
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnFinishedTimeline] Not found any UniversalAutomationManager");
        return;
    }

    TimelineFinishedReasonCategory reason = static_cast<TimelineFinishedReasonCategory>(data.finished_reason);
    try
    {
        automation_manager->emit_signal("timeline_finished", timeline_name, reason, String(data.comment));
    }
    catch (...)
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::OnFinishedTimeline] Unhandled exception in user code.");
    }

    /* Only quit automatically when exit_when_finished is enabled. */
    if (!exit_when_finished_) { return; }

    /* Attempts to gracefully terminate the application via the main scene tree. */
    SceneTree* tree = Object::cast_to<SceneTree>(Engine::get_singleton()->get_main_loop());
    if (tree == nullptr)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnFinishedTimeline]: Could not exit, invalid main scene tree");
        return;
    }
    tree->quit(data.finished_reason == ACL_TIMELINE_FINISHED_SUCCESS ? 0 : -1);
}

void UniversalAutomationManager::OnStartedSequence(const char* sequence_name)
{
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnStartedSequence] Not found any UniversalAutomationManager");
        return;
    }
    try
    {
        automation_manager->emit_signal("sequence_started", sequence_name);
    }
    catch (...)
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::OnStartedSequence] Unhandled exception in user code.");
    }
}

void UniversalAutomationManager::OnFinishedSequence(const char* sequence_name)
{
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnFinishedSequence] Not found any UniversalAutomationManager");
        return;
    }
    try
    {
        automation_manager->emit_signal("sequence_finished", sequence_name);
    }
    catch (...)
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::OnFinishedSequence] Unhandled exception in user code.");
    }
}

void UniversalAutomationManager::OnTestStepFinished(ACL_TestStepFinishedData test_step_finished_data)
{
    /* Emits a signal to notify listeners that a test step has finished. */
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::OnTestStepFinished] Not found any UniversalAutomationManager");
        return;
    }

    Ref<UniversalAutomationTestStepFinishedData> data;
    data.instantiate();
    data->Init(test_step_finished_data);

    try
    {
        automation_manager->emit_signal("test_step_finished", data);
    }
    catch (...)
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::OnTestStepFinished] Unhandled exception in user code.");
    }
}

ACL_ActionResult UniversalAutomationManager::OnPlayAction_Generic(ACL_HookData hook_data)
{
    /* Retrieves the singleton instance to ensure automation context is available. */
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        return { ACL_EXEC_FAILURE_GENERIC, "Not found any UniversalAutomationManager" };
    }

    /* Wraps native hook data into a Godot-compatible resource for script execution. */
    Ref<UniversalAutomationHookData> data;
    data.instantiate();
    data->Init(hook_data);

    /* Executes the registered play action and retrieves the result. */
    Variant result_variant = automation_manager->CallPlayAction(data);

    /* Ensures the result is a valid object before converting to native format. */
    if (result_variant.get_type() != Variant::OBJECT)
    {
        return { ACL_EXEC_FAILURE_GENERIC, "Return from Callable is not Object type" };
    }
    Ref<UniversalAutomationActionResultData> result = result_variant;
    if (!result.is_valid())
    {
        return { ACL_EXEC_FAILURE_GENERIC, "Return from Callable is not UniversalAutomationActionResultData" };
    }

    return result->ToNativeActionResultData();
}

ACL_AssertionResult UniversalAutomationManager::OnCheckAssert_Generic(ACL_HookData hook_data)
{
    /* Retrieves the singleton instance to ensure automation context is available. */
    UniversalAutomationManager* automation_manager = GetAutoloadSingleton();
    if (!automation_manager)
    {
        return { ACL_EXEC_FAILURE_GENERIC, ACL_ASSERTION_ERROR, "Not found any UniversalAutomationManager" };
    }

    /* Wraps native hook data into a Godot-compatible resource for script execution. */
    Ref<UniversalAutomationHookData> data;
    data.instantiate();
    data->Init(hook_data);

    /* Executes the registered assertion check and retrieves the result. */
    Variant result_variant = automation_manager->CallCheckAssertion(data);

    /* Ensures the result is a valid object before converting to native format. */
    if (result_variant.get_type() != Variant::OBJECT)
    {
        return { ACL_EXEC_FAILURE_GENERIC, ACL_ASSERTION_ERROR, "Return from Callable is not Object type" };
    }
    Ref<UniversalAutomationAssertionResultData> result = result_variant;
    if (!result.is_valid())
    {
        return { ACL_EXEC_FAILURE_GENERIC, ACL_ASSERTION_ERROR, "Return from Callable is not UniversalAutomationAssertionResultData" };
    }

    return result->ToNativeAssertionResultData();
}

void UniversalAutomationManager::StartPerformanceReport()
{
    /* Lazily creates and configures a timer to periodically collect performance metrics. */
    if (performance_metrics_timer_ == nullptr)
    {
        performance_metrics_timer_ = memnew(Timer);
        performance_metrics_timer_->set_autostart(false);
        performance_metrics_timer_->set_wait_time(1.0);
        performance_metrics_timer_->set_one_shot(false);
        performance_metrics_timer_->connect("timeout", Callable(this, "_update_performance_report"));
        add_child(performance_metrics_timer_);
    }

    /* Prevents restarting the timer if it's already running. */
    if (!performance_metrics_timer_->is_stopped()) { return; }

    performance_metrics_timer_->start();
}

void UniversalAutomationManager::FinishPerformanceReport()
{
    /* Stops the performance timer if it exists, ending the reporting cycle. */
    if (performance_metrics_timer_ == nullptr) { return; }
    performance_metrics_timer_->stop();
}

void UniversalAutomationManager::UpdatePerformanceReport()
{
    if (!performance_manager_)
    {
        return;
    }

    /* Retrieves the latest performance metrics from the manager. */
    Ref<UniversalAutomationPerformanceData> performance_data = performance_manager_->GetPerformanceData();
    if (!performance_data.is_valid())
    {
        return;
    }

    /* Prepares core metrics for submission to the automation system. */
    ACL_MetricsData metrics_data = {0};
    metrics_data.frames_per_second = performance_data->GetFps();
    metrics_data.frames_per_second_average = performance_data->GetAverageFps();

    /* Collects additional metrics for detailed reporting. */
    struct MetricPair
    {
        String key;
        String value;
    };
    Vector<MetricPair> additional_metrics = {
        { "MemoryStatic", String::num(performance_data->GetMemoryStatic(), 2) },
        { "MemoryStaticMax", String::num(performance_data->GetMemoryStaticMax(), 2) },
        { "RenderTotalObjectsInFrame", String::num(performance_data->GetRenderTotalObjectsInFrame()) },
        { "RenderTotalPrimitivesInFrame", String::num(performance_data->GetRenderTotalPrimitivesInFrame()) },
        { "RenderTotalDrawCallsInFrame", String::num(performance_data->GetRenderTotalDrawCallsInFrame()) },
        { "RenderVideoMemoryUsed", String::num(performance_data->GetRenderVideoMemoryUsed(), 2) },
        { "RenderTextureMemoryUsed", String::num(performance_data->GetRenderTextureMemoryUsed(), 2) },
        { "RenderBufferMemoryUsed", String::num(performance_data->GetRenderBufferMemoryUsed(), 2) }
    };

    /* Converts additional metrics into native format for submission. */
    ACL_AdditionalMetricsData native_additional_metrics = {};
    for (int index = 0; index < additional_metrics.size(); ++index)
    {
        UA_GD_STRING_TO_CHAR_ARRAY(native_additional_metrics.headers[index], additional_metrics[index].key);
        UA_GD_STRING_TO_CHAR_ARRAY(native_additional_metrics.values[index], additional_metrics[index].value);
    }

    /* Submits the complete performance report to the automation system. */
    ACL_SubmitPerformanceMetrics(&metrics_data, &native_additional_metrics);
}

Ref<UniversalAutomationActionResultData> UniversalAutomationManager::CallPlayAction(const Ref<UniversalAutomationHookData>& data)
{
    if (!data.is_valid())
    {
        return Ref<UniversalAutomationActionResultData>();
    }

    UtilityFunctions::print("[UniversalAutomationManager::CallPlayAction] Calling with key: ", data->GetHookKey()->GetController(), " ", data->GetHookKey()->GetType());

    String dictionary_key = data->GetHookKey()->GetDictionaryKey();
    Callable callable = play_action_callable_map_[dictionary_key];

    /* Executes the registered play action and returns the result. */
    Variant result_variant = callable.call(data);
    if (result_variant.get_type() != Variant::OBJECT)
    {
        return Ref<UniversalAutomationActionResultData>();
    }

    Ref<UniversalAutomationActionResultData> result = result_variant;
    if (!result.is_valid())
    {
        return Ref<UniversalAutomationActionResultData>();
    }

    return result;
}

Ref<UniversalAutomationAssertionResultData> UniversalAutomationManager::CallCheckAssertion(const Ref<UniversalAutomationHookData>& data)
{
    if (!data.is_valid())
    {
        return Ref<UniversalAutomationAssertionResultData>();
    }

    UtilityFunctions::print("[UniversalAutomationManager::CallCheckAssertion] Calling with key: ", data->GetHookKey()->GetController(), " ", data->GetHookKey()->GetType());

    String dictionary_key = data->GetHookKey()->GetDictionaryKey();
    Callable callable = check_assertion_callable_map_[dictionary_key];

    /* Executes the registered assertion check and returns the result. */
    Variant result_variant = callable.call(data);
    if (result_variant.get_type() != Variant::OBJECT)
    {
        return Ref<UniversalAutomationAssertionResultData>();
    }

    Ref<UniversalAutomationAssertionResultData> result = result_variant;
    if (!result.is_valid())
    {
        return Ref<UniversalAutomationAssertionResultData>();
    }

    return result;
}

bool UniversalAutomationManager::InitializeAutomationCore()
{
    static bool is_initialized = false;
    if (is_initialized)
    {
        return true;
    }

#if defined(__ANDROID__)
    if (!IsManageExternalStoragePermissionGranted())
    {
        UtilityFunctions::push_error("[UniversalAutomationManager::InitializeAutomationCore] "
                                     "MANAGE_EXTERNAL_STORAGE permission is not granted. "
                                     "Automation cannot initialize. Call "
                                     "launch_intent_manage_external_storage_permission() "
                                     "to open the system settings screen, then retry.");
        return false;
    }
#endif

    is_initialized = true;

    /* Registers native delegates to handle automation lifecycle events. */
    ACL_RegisterStartedTimelineDelegate(&UniversalAutomationManager::OnStartedTimeline);
    ACL_RegisterFinishedTimelineDelegate(&UniversalAutomationManager::OnFinishedTimeline);
    ACL_RegisterStartedSequenceDelegate(&UniversalAutomationManager::OnStartedSequence);
    ACL_RegisterFinishedSequenceDelegate(&UniversalAutomationManager::OnFinishedSequence);
    ACL_RegisterTestStepFinishedDelegate(&UniversalAutomationManager::OnTestStepFinished);
    ACL_RegisterPlayActionDelegate({ "", "" }, &UniversalAutomationManager::OnPlayAction_Generic);
    ACL_RegisterCheckAssertionDelegate({ "", "" }, &UniversalAutomationManager::OnCheckAssert_Generic);

    /* Loads automation settings from project configuration. */
    ACL_TestAutomationSettings settings = {0};
    ProjectSettings* ps = ProjectSettings::get_singleton();

    UA_GD_STRING_TO_CHAR_ARRAY(settings.app_id, String(ps->get_setting("addons/universal-automation/application_identifier")));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.app_version, String(ps->get_setting("application/config/version")));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.settings_paths.root_folder, String(ps->get_setting("addons/universal-automation/root_folder")));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.settings_paths.dictionary_repository, String(ps->get_setting("addons/universal-automation/dictionary_repository")));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.settings_paths.timeline_repository, String(ps->get_setting("addons/universal-automation/timeline_repository")));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.settings_paths.output_folder, String(ps->get_setting("addons/universal-automation/output_folder")));
    settings.use_user_document_dir_as_root_for_windows = bool(ps->get_setting("addons/universal-automation/use_user_document_directory_as_root_for_windows"));
    settings.enable_reporting = bool(ps->get_setting("addons/universal-automation/enable_reporting"));
    UA_GD_STRING_TO_CHAR_ARRAY(settings.report_format_culture, String(ps->get_setting("addons/universal-automation/report_format_culture")));
    settings.use_semicolon_separator = bool(ps->get_setting("addons/universal-automation/use_semicolon_separator"));
    settings.min_log_verbosity_level = static_cast<ACL_LogVerbosity>(int(ps->get_setting("addons/universal-automation/verbosity_level")));
    poll_timeline_status_ = bool(ps->get_setting("addons/universal-automation/poll_timeline_status", true));
    exit_when_finished_ = bool(ps->get_setting("addons/universal-automation/exit_when_finished", true));

    /* Initializes the automation system with loaded settings. */
    ACL_Initialize(&settings);

    /* Starts periodic performance reporting. */
    StartPerformanceReport();
    return true;
}

UniversalAutomationManager* UniversalAutomationManager::GetAutoloadSingleton()
{
    static UniversalAutomationManager* automation_manager = nullptr;
    if (automation_manager)
    {
        return automation_manager;
    }

    /* Retrieves the root scene tree to locate the autoloaded manager node. */
    SceneTree* tree = Object::cast_to<SceneTree>(Engine::get_singleton()->get_main_loop());
    if (!tree)
    {
        UtilityFunctions::push_warning("[UniversalAutomationManager::GetAutoloadSingleton] SceneTree not available.");
        return nullptr;
    }

    /* Caches the reference to avoid repeated lookups. */
    automation_manager = Object::cast_to<UniversalAutomationManager>(tree->get_root()->get_node_or_null("UA_Manager"));
    return automation_manager;
}

void UniversalAutomationManager::_bind_methods()
{
    /* Exposes internal performance reporting methods to the Godot timer system. */
    ClassDB::bind_method(D_METHOD("_start_performance_report"), &UniversalAutomationManager::StartPerformanceReport);
    ClassDB::bind_method(D_METHOD("_finish_performance_report"), &UniversalAutomationManager::FinishPerformanceReport);
    ClassDB::bind_method(D_METHOD("_update_performance_report"), &UniversalAutomationManager::UpdatePerformanceReport);

    /* Binds automation control methods for use in GDScript. */
    ClassDB::bind_method(D_METHOD("is_manage_external_storage_permission_granted"), &UniversalAutomationManager::IsManageExternalStoragePermissionGranted);
    ClassDB::bind_method(D_METHOD("launch_intent_manage_external_storage_permission"), &UniversalAutomationManager::LaunchIntentManageExternalStoragePermission);
    ClassDB::bind_method(D_METHOD("start_timeline", "timeline_filename"), &UniversalAutomationManager::StartTimeline);
    ClassDB::bind_method(D_METHOD("register_play_action_callable", "action_key", "callable"), &UniversalAutomationManager::RegisterPlayActionCallable);
    ClassDB::bind_method(D_METHOD("register_check_assertion_callable", "assertion_key", "callable"), &UniversalAutomationManager::RegisterCheckAssertionCallable);
    ClassDB::bind_method(D_METHOD("get_current_output_info"), &UniversalAutomationManager::GetCurrentOutputInfo);
    ClassDB::bind_method(D_METHOD("get_available_timelines"), &UniversalAutomationManager::GetAvailableTimelines);
    ClassDB::bind_method(D_METHOD("pause_timeline"), &UniversalAutomationManager::PauseTimeline);
    ClassDB::bind_method(D_METHOD("resume_timeline"), &UniversalAutomationManager::ResumeTimeline);
    ClassDB::bind_method(D_METHOD("cancel_timeline"), &UniversalAutomationManager::CancelTimeline);
    ClassDB::bind_method(D_METHOD("get_timeline_status"), &UniversalAutomationManager::GetTimelineStatus);
    ClassDB::bind_method(D_METHOD("set_exit_when_finished", "value"), &UniversalAutomationManager::SetExitWhenFinished);

    /* Exposes TimelineStateCategory enum constants to GDScript. */
    BIND_ENUM_CONSTANT(GD_TIMELINE_IDLE);
    BIND_ENUM_CONSTANT(GD_TIMELINE_RUNNING);
    BIND_ENUM_CONSTANT(GD_TIMELINE_PAUSED);

    /* Exposes TestStepStatusCategory enum constants to GDScript. */
    BIND_ENUM_CONSTANT(GD_STEP_WAITING);
    BIND_ENUM_CONSTANT(GD_STEP_EXECUTING);
    BIND_ENUM_CONSTANT(GD_STEP_DELAYING);
    BIND_ENUM_CONSTANT(GD_STEP_COMPLETED);
    BIND_ENUM_CONSTANT(GD_STEP_TIMEOUT);

    /* Exposes TimelineFinishedReasonCategory enum constants to GDScript. */
    BIND_ENUM_CONSTANT(GD_TIMELINE_FINISHED_SUCCESS);
    BIND_ENUM_CONSTANT(GD_TIMELINE_FINISHED_ABORT);
    BIND_ENUM_CONSTANT(GD_TIMELINE_FINISHED_CANCEL);

    /* Exposes TestStepTypeCategory enum constants to GDScript. */
    BIND_ENUM_CONSTANT(GD_STEP_TYPE_ACTION);
    BIND_ENUM_CONSTANT(GD_STEP_TYPE_ASSERTION);
    BIND_ENUM_CONSTANT(GD_STEP_TYPE_DELAY);

    /* Declares signals to notify external systems of timeline and sequence events. */
    ADD_SIGNAL(MethodInfo("sequence_started", PropertyInfo(Variant::STRING, "sequence_name")));
    ADD_SIGNAL(MethodInfo("sequence_finished", PropertyInfo(Variant::STRING, "sequence_name")));
    ADD_SIGNAL(MethodInfo("timeline_started", PropertyInfo(Variant::STRING, "timeline_name")));
    ADD_SIGNAL(MethodInfo("timeline_finished", PropertyInfo(Variant::STRING, "timeline_name"), PropertyInfo(Variant::INT, "finished_reason", PROPERTY_HINT_ENUM, "Success,Abort,Cancel"), PropertyInfo(Variant::STRING, "comment")));
    ADD_SIGNAL(MethodInfo("test_step_finished", PropertyInfo(Variant::OBJECT, "test_step_finished_data", PROPERTY_HINT_RESOURCE_TYPE, "UniversalAutomationTestStepFinishedData")));
}

UniversalAutomationManager::UniversalAutomationManager()
    : performance_metrics_timer_(nullptr)
{
}

UniversalAutomationManager::~UniversalAutomationManager()
{
    FinishPerformanceReport();
}

void UniversalAutomationManager::_process(double delta)
{
    /* Updates the native automation system with the current frame delta. */
    ACL_Update(delta);

    /* Poll timeline status every frame if enabled, so get_timeline_status() is zero-cost. */
    if (poll_timeline_status_)
    {
        Ref<UniversalAutomationTimelineStatus> status;
        status.instantiate();
        status->Init(ACL_GetTimelineStatus());
        cached_timeline_status_ = status;
    }
}

void UniversalAutomationManager::_ready()
{
    /* Initializes automation core and attaches performance manager to the scene. */
    if (!InitializeAutomationCore()) { return; }
    performance_manager_ = memnew(UniversalAutomationPerformanceManager);
    add_child(performance_manager_);
}

Ref<UniversalAutomationOutputInfo> UniversalAutomationManager::GetCurrentOutputInfo()
{
    /* Ensures automation core is initialized before querying output info. */
    if (!InitializeAutomationCore()) { return Ref<UniversalAutomationOutputInfo>(); }
    ACL_OutputInfo native_output_info = ACL_GetCurrentOutputInfo();
    Ref<UniversalAutomationOutputInfo> output_info;
    output_info.instantiate();
    output_info->Init(native_output_info);

    return output_info;
}

TypedArray<UniversalAutomationTimelineInfo> UniversalAutomationManager::GetAvailableTimelines()
{
    /* Ensures automation core is initialized before querying available timelines. */
    if (!InitializeAutomationCore()) { return TypedArray<UniversalAutomationTimelineInfo>(); }
    ACL_AvailableTimelines native_timelines = ACL_GetAvailableTimelines();
    TypedArray<UniversalAutomationTimelineInfo> timelines;
    for (int index = 0; index < native_timelines.timelines_count; ++index)
    {
        Ref<UniversalAutomationTimelineInfo> timeline_info;
        timeline_info.instantiate();
        timeline_info->Init(native_timelines.timelines[index]);
        timelines.push_back(timeline_info);
    }
    return timelines;
}

bool UniversalAutomationManager::PauseTimeline()
{
    /* Ensures automation core is initialized before pausing. */
    if (!InitializeAutomationCore()) { return false; }
    return ACL_PauseTimeline();
}

bool UniversalAutomationManager::ResumeTimeline()
{
    /* Ensures automation core is initialized before resuming. */
    if (!InitializeAutomationCore()) { return false; }
    return ACL_ResumeTimeline();
}

bool UniversalAutomationManager::CancelTimeline()
{
    /* Ensures automation core is initialized before cancelling. */
    if (!InitializeAutomationCore())
    {
        return false;
    }
    bool result = ACL_CancelTimeline();
    UtilityFunctions::print("[UniversalAutomationManager::CancelTimeline] Result: ", result);
    return result;
}

Ref<UniversalAutomationTimelineStatus> UniversalAutomationManager::GetTimelineStatus()
{
    /* Ensures automation core is initialized before querying timeline status. */
    if (!InitializeAutomationCore()) { return Ref<UniversalAutomationTimelineStatus>(); }
    /* Return cached value if available (populated every frame when polling is enabled). */
    if (!cached_timeline_status_.is_null())
    {
        return cached_timeline_status_;
    }
    /* Polling disabled: call the native API directly. */
    Ref<UniversalAutomationTimelineStatus> status;
    status.instantiate();
    status->Init(ACL_GetTimelineStatus());
    return status;
}

void UniversalAutomationManager::SetExitWhenFinished(bool value)
{
    exit_when_finished_ = value;
}
