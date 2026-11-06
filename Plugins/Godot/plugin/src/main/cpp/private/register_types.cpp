/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "register_types.h"

#include "export_plugin.h"
#include "universal_automation_manager.h"
#include "universal_automation_performance_manager.h"
#include "universal_automation_resources.h"

#include <gdextension_interface.h>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_universal_automation_module(ModuleInitializationLevel level)
{
    godot::UtilityFunctions::print("[initialize_example_module]");
    switch (level)
    {
        case MODULE_INITIALIZATION_LEVEL_SCENE:
        {
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationManager);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationActionResultData);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationAssertionResultData);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationHookKey);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationHookData);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationOutputInfo);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationTimelineInfo);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationCurrentTestStepData);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationTestStepFinishedData);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationTimelineStatus);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationPerformanceManager);
            GDREGISTER_RUNTIME_CLASS(UniversalAutomationPerformanceData);
            break;
        }
        case MODULE_INITIALIZATION_LEVEL_EDITOR:
        {
            GDREGISTER_CLASS(UniversalAutomationEditorExportPlugin);
            break;
        }
        default:
            return;
    }
}

void uninitialize_universal_automation_module(ModuleInitializationLevel level)
{
    switch (level)
    {
        case MODULE_INITIALIZATION_LEVEL_SCENE:
        {
            /* Intentionally Left Blank -> no per-class teardown needed; Godot handles class unregistration. */
            break;
        }
        case MODULE_INITIALIZATION_LEVEL_EDITOR:
        {
            /* Intentionally Left Blank -> no per-class teardown needed; Godot handles class unregistration. */
            break;
        }
        default:
            return;
    }
}

extern "C"
{
    GDExtensionBool GDE_EXPORT universal_automation_library_init(GDExtensionInterfaceGetProcAddress get_proc_address, const GDExtensionClassLibraryPtr library, GDExtensionInitialization* initialization)
    {
        godot::GDExtensionBinding::InitObject init_obj(get_proc_address, library, initialization);

        init_obj.register_initializer(initialize_universal_automation_module);
        init_obj.register_terminator(uninitialize_universal_automation_module);
        /* MODULE_INITIALIZATION_LEVEL_EDITOR is required so the export plugin (editor-only) gets registered. */
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_EDITOR);

        return init_obj.init();
    }
} // extern "C"
