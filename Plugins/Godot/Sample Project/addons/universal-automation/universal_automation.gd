## Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
## SPDX-License-Identifier: BSD-3-Clause-Clear

@tool
extends EditorPlugin

const SETTINGS := {
    "addons/universal-automation/application_identifier": {
        "type": TYPE_STRING,
        "default_value": "com.example.app",
    },
    "addons/universal-automation/root_folder": {
        "type": TYPE_STRING,
        "default_value": "Automation",
    },
    "addons/universal-automation/dictionary_repository": {
        "type": TYPE_STRING,
        "default_value": "Repositories/Dictionaries",
    },
    "addons/universal-automation/timeline_repository": {
        "type": TYPE_STRING,
        "default_value": "Repositories/Timelines",
    },
    "addons/universal-automation/output_folder": {
        "type": TYPE_STRING,
        "default_value": "Output/Godot",
    },
    "addons/universal-automation/use_user_document_directory_as_root_for_windows": {
        "type": TYPE_BOOL,
        "default_value": true,
    },
    "addons/universal-automation/enable_reporting": {
        "type": TYPE_BOOL,
        "default_value": true,
    },
    "addons/universal-automation/report_format_culture": {
        "type": TYPE_STRING,
        "default_value": "en-US",
    },
    "addons/universal-automation/use_semicolon_separator": {
        "type": TYPE_BOOL,
        "default_value": false,
    },
    "addons/universal-automation/exit_when_finished": {
        "type": TYPE_BOOL,
        "default_value": false,
    },
    "addons/universal-automation/verbosity_level": {
        "type": TYPE_INT,
        "default_value": 2,
        "hint": PROPERTY_HINT_ENUM,
        "hint_string": "Verbose,Debug,Info,Warning,Error,Fatal",
    }
}

var export_plugin: UniversalAutomationEditorExportPlugin


## Registers the export plugin, initializes project settings, and adds autoload singletons.
func _enter_tree() -> void:
    export_plugin = UniversalAutomationEditorExportPlugin.new()
    add_export_plugin(export_plugin)
    for key: String in SETTINGS.keys():
        var s: Dictionary = SETTINGS[key]
        if not ProjectSettings.has_setting(key):
            ProjectSettings.set_setting(key, s.default_value)

            # Godot bug (https://github.com/godotengine/godot/issues/56598)
            # Can not set initial value because it will not save in project.godot if
            # "default = current setting value" and can not be retrieved in runtime

            #ProjectSettings.set_initial_value(key, s.default_value)
            ProjectSettings.add_property_info({
                "name": key,
                "type": s.type,
                "hint": s.get("hint", PROPERTY_HINT_NONE),
                "hint_string": s.get("hint_string", ""),
                "usage": s.get("usage", PROPERTY_USAGE_STORAGE | PROPERTY_USAGE_EDITOR),
            })
        ProjectSettings.save()

    add_autoload_singleton("UA_Manager", "res://addons/universal-automation/core/wrapper/universal_automation_manager.gd")
    add_autoload_singleton("UA_StringUtils", "res://addons/universal-automation/core/utils/string_utils.gd")


## Removes the export plugin, clears project settings, and removes autoload singletons.
func _exit_tree() -> void:
    if export_plugin:
        remove_export_plugin(export_plugin)

    for key: String in SETTINGS.keys():
        if ProjectSettings.has_setting(key):
            ProjectSettings.clear(key)
    remove_autoload_singleton("UA_Manager")
    remove_autoload_singleton("UA_StringUtils")
