/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.godot

import org.godotengine.godot.Godot
import org.godotengine.godot.plugin.GodotPlugin

class UniversalAutomationGodotPlugin(godot: Godot?) : GodotPlugin(godot) {


    override fun getPluginName() = "UniversalAutomationPlugin"

    override fun getPluginGDExtensionLibrariesPaths() = setOf("addons/universal-automation/plugin.gdextension")

    companion object {
        init {
            System.loadLibrary("UniversalAutomationPlugin")
        }

        private const val TAG = "UniversalAutomationPlugin"
    }
}
