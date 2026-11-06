## Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
## SPDX-License-Identifier: BSD-3-Clause-Clear

class_name SpinningCubeAutomationManager
extends Node

@export_group("Editor")
@export var start_timeline_on_ready: bool = true

@export_group("Spinning Cube")
@export var spinning_cube_ref: SpinningCube

@export_group("Touch Controls")
## Duration in seconds a touch must be held to trigger a cancel instead of pause/resume.
@export var long_press_duration: float = 1.5

@onready var universal_automation_manager: UA_Manager = get_node("/root/UA_Manager")

@onready var string_utils: UA_StringUtils = get_node("/root/UA_StringUtils")

var _touch_start_time: float = 0.0
var _is_touching: bool = false


## Disconnects the timeline_started signal when this node is removed from the scene.
func _exit_tree() -> void:
    if universal_automation_manager && universal_automation_manager.timeline_started.is_connected(_on_timeline_started):
        universal_automation_manager.timeline_started.disconnect(_on_timeline_started)


## Registers automation hooks and starts the timeline when the node enters the scene.
## Defers the actual initialization to ensure native plugins (JNI) are fully loaded.
func _ready() -> void:
    if !universal_automation_manager:
        push_warning("[SpinningCubeAutomationManager::_ready] UniversalAutomationManager is not available.")
        return

    if !string_utils:
        push_warning("[SpinningCubeAutomationManager::_ready] StringUtils is not available.")
        return

    print("[SpinningCubeAutomationManager::_ready] Deferred check permissions and initialize")
    call_deferred("_check_permissions_and_initialize")


## Checks storage permission (Android) and initializes automation hooks.
## Called deferred from _ready to ensure native plugins are fully loaded.
func _check_permissions_and_initialize() -> void:
    if OS.get_name() == "Android":
        if !universal_automation_manager.is_manage_external_storage_permission_granted():
            universal_automation_manager.launch_intent_manage_external_storage_permission()
            return
    _initialize_app()


## Called when the application regains focus (e.g. returning from system settings).
## Re-checks the permission and initializes if it has been granted.
func _notification(what: int) -> void:
    if what == NOTIFICATION_APPLICATION_FOCUS_IN:
        if !_app_initialized:
            print("[SpinningCubeAutomationManager::_notification] Check permissions and initialize")
            _check_permissions_and_initialize()


var _app_initialized: bool = false


## Registers hooks, connects signals, and logs available timelines.
func _initialize_app() -> void:
    if _app_initialized:
        return
    _app_initialized = true

    var key_enable_rotation: UniversalAutomationHookKey = UniversalAutomationHookKey.new()
    key_enable_rotation.set_controller("spinning cube")
    key_enable_rotation.set_type("setRotationEnabled")
    universal_automation_manager.register_play_action_callable(key_enable_rotation, Callable(self, "_on_play_action_set_rotation_enabled"))

    var key_velocity: UniversalAutomationHookKey = UniversalAutomationHookKey.new()
    key_velocity.set_controller("spinning cube")
    key_velocity.set_type("setRotationSpeed")
    universal_automation_manager.register_play_action_callable(key_velocity, Callable(self, "_on_play_action_set_speed"))

    var key_is_rotating: UniversalAutomationHookKey = UniversalAutomationHookKey.new()
    key_is_rotating.set_controller("spinning cube")
    key_is_rotating.set_type("isRotating")
    universal_automation_manager.register_check_assertion_callable(key_is_rotating, Callable(self, "_on_check_assertion_is_rotating"))

    universal_automation_manager.timeline_started.connect(_on_timeline_started)

    log_available_timelines()

    # Force launch start timeline for none android devices. For android use timeline parameter
    if OS.get_name() != "Android" && start_timeline_on_ready:
        universal_automation_manager.start_timeline("TestTimeline_AutomationSample.json")


## Handles touch and screen input to pause, resume, or cancel the active timeline.
func _input(event: InputEvent) -> void:
    if not universal_automation_manager:
        return
    if event is InputEventScreenTouch:
        if event.pressed:
            _touch_start_time = Time.get_ticks_msec() / 1000.0
            _is_touching = true
        else:
            if not _is_touching:
                return
            _is_touching = false
            var elapsed: float = (Time.get_ticks_msec() / 1000.0) - _touch_start_time
            if elapsed >= long_press_duration:
                print("[SpinningCubeAutomationManager::_input] Long press detected — cancelling timeline")
                universal_automation_manager.cancel_timeline()
            else:
                var state: int = universal_automation_manager.get_timeline_status().get_state()
                if state == UniversalAutomationManager.GD_TIMELINE_RUNNING:
                    print("[SpinningCubeAutomationManager::_input] Tap detected — pausing timeline")
                    universal_automation_manager.pause_timeline()
                elif state == UniversalAutomationManager.GD_TIMELINE_PAUSED:
                    print("[SpinningCubeAutomationManager::_input] Tap detected — resuming timeline")
                    universal_automation_manager.resume_timeline()
                elif state == UniversalAutomationManager.GD_TIMELINE_IDLE:
                    print("[SpinningCubeAutomationManager::_input] Tap detected — no active timeline")


## Logs all available timelines found in the configured timeline repository.
func log_available_timelines() -> void:
    var timelines: Array[UniversalAutomationTimelineInfo] = universal_automation_manager.get_available_timelines()
    if timelines.is_empty():
        push_warning("[SpinningCubeAutomationManager::log_available_timelines] No timelines found in the timeline repository.")
        return
    print("[SpinningCubeAutomationManager::log_available_timelines] Available timelines (", timelines.size(), "):")
    for timeline: UniversalAutomationTimelineInfo in timelines:
        print("[SpinningCubeAutomationManager::log_available_timelines] FileName: ", timeline.get_file_name(), " | Name: ", timeline.get_name(), " | Description: ", timeline.get_description(), " | EstimatedTime: ", timeline.get_estimated_time())


## Called when a timeline starts; logs the current output info path.
func _on_timeline_started(timeline_name: String) -> void:
    var output_info: UniversalAutomationOutputInfo = universal_automation_manager.get_current_output_info()
    print("[UniversalAutomationManager] Output info - ValidOutputPath: ", output_info.get_valid_output_path(), " | OutputPath: ", output_info.get_output_path())


## Play action handler for the setRotationEnabled hook.
func _on_play_action_set_rotation_enabled(data: UniversalAutomationHookData) -> UniversalAutomationActionResultData:
    var result: UniversalAutomationActionResultData = UniversalAutomationActionResultData.new()

    var label: String = data.get_label()
    if not label.is_empty():
        print("[SpinningCubeAutomationManager::_on_play_action_set_rotation_enabled] Label: ", label)

    if !spinning_cube_ref:
        result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_FAILURE_GENERIC)
        result.set_comments("Not found any Spinning Cube reference")
        return result

    var args: Dictionary = data.get_arguments()
    if not args.has("rotationEnabled"):
        result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_FAILURE_PARSE_ARGUMENTS)
        result.set_comments("Missing '--rotationEnabled' argument")
        return result

    spinning_cube_ref.enable_rotation = string_utils.to_bool(args["rotationEnabled"])
    result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_EXECUTED)
    result.set_comments("")
    return result


## Play action handler for the setRotationSpeed hook.
func _on_play_action_set_speed(data: UniversalAutomationHookData) -> UniversalAutomationActionResultData:
    var result: UniversalAutomationActionResultData = UniversalAutomationActionResultData.new()

    var label: String = data.get_label()
    if not label.is_empty():
        print("[SpinningCubeAutomationManager::_on_play_action_set_speed] Label: ", label)

    if !spinning_cube_ref:
        result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_FAILURE_CONDITIONS_NOT_MET)
        result.set_comments("Not found any Spinning Cube reference")
        return result

    var args: Dictionary = data.get_arguments()
    if not args.has("speed"):
        result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_FAILURE_PARSE_ARGUMENTS)
        result.set_comments("Missing '--speed' argument")
        return result

    spinning_cube_ref.rotation_speed = string_utils.to_float(args["speed"])
    if args.has("comment"):
        print("[SpinningCubeAutomationManager::_on_play_action_set_speed] setRotationSpeed comment: ", args["comment"])
    result.set_execution_result_category(UniversalAutomationActionResultData.GD_EXEC_EXECUTED)
    result.set_comments("")
    return result


## Assertion handler for the isRotating hook.
func _on_check_assertion_is_rotating(data: UniversalAutomationHookData) -> UniversalAutomationAssertionResultData:
    var result: UniversalAutomationAssertionResultData = UniversalAutomationAssertionResultData.new()

    var label: String = data.get_label()
    if not label.is_empty():
        print("[SpinningCubeAutomationManager::_on_check_assertion_is_rotating] Label: ", label)

    if !spinning_cube_ref:
        result.set_execution_result_category(UniversalAutomationAssertionResultData.GD_EXEC_FAILURE_CONDITIONS_NOT_MET)
        result.set_assertion_result_category(UniversalAutomationAssertionResultData.GD_ASSERT_FAILED)
        result.set_comments("Not found any Spinning Cube reference")
        return result

    var args: Dictionary = data.get_arguments()
    if not args.has("rotationEnabled"):
        result.set_execution_result_category(UniversalAutomationAssertionResultData.GD_EXEC_FAILURE_PARSE_ARGUMENTS)
        result.set_assertion_result_category(UniversalAutomationAssertionResultData.GD_ASSERT_ERROR)
        result.set_comments("Missing '--rotationEnabled' argument")
        return result

    if spinning_cube_ref.enable_rotation == string_utils.to_bool(args["rotationEnabled"]):
        result.set_execution_result_category(UniversalAutomationAssertionResultData.GD_EXEC_EXECUTED)
        result.set_assertion_result_category(UniversalAutomationAssertionResultData.GD_ASSERT_PASSED)
        result.set_comments("")
        return result

    result.set_execution_result_category(UniversalAutomationAssertionResultData.GD_EXEC_EXECUTED)
    result.set_assertion_result_category(UniversalAutomationAssertionResultData.GD_ASSERT_FAILED)
    result.set_comments("")
    return result
