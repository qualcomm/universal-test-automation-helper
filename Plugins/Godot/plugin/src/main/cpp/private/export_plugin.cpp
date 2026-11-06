/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "export_plugin.h"
#include <godot_cpp/classes/editor_export_platform_android.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

PackedStringArray UniversalAutomationEditorExportPlugin::_get_android_libraries(const Ref<EditorExportPlatform>& platform, bool debug) const
{
    if (!_supports_platform(platform))
    {
        return PackedStringArray();
    }
    PackedStringArray dependencies;
    String version = debug ? "debug" : "release";
    dependencies.append("res://addons/universal-automation/.bin/android/UniversalAutomationPlugin-" + version + ".aar");
    dependencies.append("res://addons/universal-automation/.bin/android/AutomationCoreLibrary-" + version + ".aar");
    return dependencies;
}

PackedStringArray UniversalAutomationEditorExportPlugin::_get_android_dependencies(const Ref<EditorExportPlatform>& platform, bool debug) const
{
    return PackedStringArray({ "androidx.startup:startup-runtime:1.1.1" });
}

bool UniversalAutomationEditorExportPlugin::_supports_platform(const Ref<EditorExportPlatform>& platform) const
{
    return platform->is_class(EditorExportPlatformAndroid::get_class_static());
}

String UniversalAutomationEditorExportPlugin::_get_name() const
{
    return "UniversalAutomationPlugin";
}

void UniversalAutomationEditorExportPlugin::_bind_methods()
{
    /* Intentionally Left Blank -> no GDScript-callable methods to expose for this export plugin. */
}
