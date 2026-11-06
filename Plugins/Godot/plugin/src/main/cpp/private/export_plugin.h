/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <godot_cpp/classes/editor_export_platform.hpp>
#include <godot_cpp/classes/editor_export_plugin.hpp>
#include <godot_cpp/classes/ref.hpp>

using namespace godot;

/**
 * Base class for the editor export plugin responsible for integrating
 * the Universal Automation libraries into Godot Android exports.
 *
 * This plugin ensures that the necessary Android Archive (AAR) files for the
 * Universal Automation plugin and its broadcast receiver are included in the
 * final Android export.
 */
class UniversalAutomationEditorExportPlugin : public EditorExportPlugin
{
    GDCLASS(UniversalAutomationEditorExportPlugin, EditorExportPlugin)

public:
    /**
     * Retrieves the list of Android libraries to be included in the export.
     * @param p_platform    The export platform being targeted.
     * @param p_debug       A boolean indicating whether a debug or release build is requested.
     * @return A PackedStringArray containing paths to the Android library (AAR) files.
     */
    virtual PackedStringArray _get_android_libraries(const Ref<EditorExportPlatform>& p_platform, bool p_debug) const override;

    virtual PackedStringArray _get_android_dependencies(const Ref<EditorExportPlatform>& p_platform, bool p_debug) const override;

    /**
     * Checks if the plugin supports the given export platform.
     * @param p_platform    The export platform to check against.
     * @return True if the platform is Android, false otherwise.
     */
    virtual bool _supports_platform(const Ref<EditorExportPlatform>& p_platform) const override;

    /**
     * Returns the name of the export plugin.
     * @return A String representing the plugin's name, "UniversalAutomationPlugin".
     */
    virtual String _get_name() const override;

protected:
    static void _bind_methods();
};
