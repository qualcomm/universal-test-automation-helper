/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <godot_cpp/variant/utility_functions.hpp>
#include <universal_automation_performance_manager.h>

using namespace godot;

void UniversalAutomationPerformanceData::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("get_fps"), &UniversalAutomationPerformanceData::GetFps);
    ClassDB::bind_method(D_METHOD("set_fps", "value"), &UniversalAutomationPerformanceData::SetFps);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "fps"), "set_fps", "get_fps");

    ClassDB::bind_method(D_METHOD("get_average_fps"), &UniversalAutomationPerformanceData::GetAverageFps);
    ClassDB::bind_method(D_METHOD("set_average_fps", "value"), &UniversalAutomationPerformanceData::SetAverageFps);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "average_fps"), "set_average_fps", "get_average_fps");

    ClassDB::bind_method(D_METHOD("get_time_process"), &UniversalAutomationPerformanceData::GetTimeProcess);
    ClassDB::bind_method(D_METHOD("set_time_process", "value"), &UniversalAutomationPerformanceData::SetTimeProcess);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "time_process"), "set_time_process", "get_time_process");

    ClassDB::bind_method(D_METHOD("get_memory_static"), &UniversalAutomationPerformanceData::GetMemoryStatic);
    ClassDB::bind_method(D_METHOD("set_memory_static", "value"), &UniversalAutomationPerformanceData::SetMemoryStatic);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "memory_static"), "set_memory_static", "get_memory_static");

    ClassDB::bind_method(D_METHOD("get_memory_static_max"), &UniversalAutomationPerformanceData::GetMemoryStaticMax);
    ClassDB::bind_method(D_METHOD("set_memory_static_max", "value"), &UniversalAutomationPerformanceData::SetMemoryStaticMax);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "memory_static_max"), "set_memory_static_max", "get_memory_static_max");

    ClassDB::bind_method(D_METHOD("get_render_total_objects_in_frame"), &UniversalAutomationPerformanceData::GetRenderTotalObjectsInFrame);
    ClassDB::bind_method(D_METHOD("set_render_total_objects_in_frame", "value"), &UniversalAutomationPerformanceData::SetRenderTotalObjectsInFrame);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "render_total_objects_in_frame"), "set_render_total_objects_in_frame", "get_render_total_objects_in_frame");

    ClassDB::bind_method(D_METHOD("get_render_total_primitives_in_frame"), &UniversalAutomationPerformanceData::GetRenderTotalPrimitivesInFrame);
    ClassDB::bind_method(D_METHOD("set_render_total_primitives_in_frame", "value"), &UniversalAutomationPerformanceData::SetRenderTotalPrimitivesInFrame);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "render_total_primitives_in_frame"), "set_render_total_primitives_in_frame", "get_render_total_primitives_in_frame");

    ClassDB::bind_method(D_METHOD("get_render_total_draw_calls_in_frame"), &UniversalAutomationPerformanceData::GetRenderTotalDrawCallsInFrame);
    ClassDB::bind_method(D_METHOD("set_render_total_draw_calls_in_frame", "value"), &UniversalAutomationPerformanceData::SetRenderTotalDrawCallsInFrame);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "render_total_draw_calls_in_frame"), "set_render_total_draw_calls_in_frame", "get_render_total_draw_calls_in_frame");

    ClassDB::bind_method(D_METHOD("get_render_video_memory_used"), &UniversalAutomationPerformanceData::GetRenderVideoMemoryUsed);
    ClassDB::bind_method(D_METHOD("set_render_video_memory_used", "value"), &UniversalAutomationPerformanceData::SetRenderVideoMemoryUsed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "render_video_memory_used"), "set_render_video_memory_used", "get_render_video_memory_used");

    ClassDB::bind_method(D_METHOD("get_render_texture_memory_used"), &UniversalAutomationPerformanceData::GetRenderTextureMemoryUsed);
    ClassDB::bind_method(D_METHOD("set_render_texture_memory_used", "value"), &UniversalAutomationPerformanceData::SetRenderTextureMemoryUsed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "render_texture_memory_used"), "set_render_texture_memory_used", "get_render_texture_memory_used");

    ClassDB::bind_method(D_METHOD("get_render_buffer_memory_used"), &UniversalAutomationPerformanceData::GetRenderBufferMemoryUsed);
    ClassDB::bind_method(D_METHOD("set_render_buffer_memory_used", "value"), &UniversalAutomationPerformanceData::SetRenderBufferMemoryUsed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "render_buffer_memory_used"), "set_render_buffer_memory_used", "get_render_buffer_memory_used");
}

float UniversalAutomationPerformanceData::GetFps() const
{
    return fps_;
}

void UniversalAutomationPerformanceData::SetFps(float value)
{
    fps_ = value;
}

float UniversalAutomationPerformanceData::GetAverageFps() const
{
    return average_fps_;
}

void UniversalAutomationPerformanceData::SetAverageFps(float value)
{
    average_fps_ = value;
}

float UniversalAutomationPerformanceData::GetTimeProcess() const
{
    return time_process_;
}

void UniversalAutomationPerformanceData::SetTimeProcess(float value)
{
    time_process_ = value;
}

float UniversalAutomationPerformanceData::GetMemoryStatic() const
{
    return memory_static_;
}

void UniversalAutomationPerformanceData::SetMemoryStatic(float value)
{
    memory_static_ = value;
}

float UniversalAutomationPerformanceData::GetMemoryStaticMax() const
{
    return memory_static_max_;
}

void UniversalAutomationPerformanceData::SetMemoryStaticMax(float value)
{
    memory_static_max_ = value;
}

int UniversalAutomationPerformanceData::GetRenderTotalObjectsInFrame() const
{
    return render_total_objects_in_frame_;
}

void UniversalAutomationPerformanceData::SetRenderTotalObjectsInFrame(int value)
{
    render_total_objects_in_frame_ = value;
}

int UniversalAutomationPerformanceData::GetRenderTotalPrimitivesInFrame() const
{
    return render_total_primitives_in_frame_;
}

void UniversalAutomationPerformanceData::SetRenderTotalPrimitivesInFrame(int value)
{
    render_total_primitives_in_frame_ = value;
}

int UniversalAutomationPerformanceData::GetRenderTotalDrawCallsInFrame() const
{
    return render_total_draw_calls_in_frame_;
}

void UniversalAutomationPerformanceData::SetRenderTotalDrawCallsInFrame(int value)
{
    render_total_draw_calls_in_frame_ = value;
}

float UniversalAutomationPerformanceData::GetRenderVideoMemoryUsed() const
{
    return render_video_memory_used_;
}

void UniversalAutomationPerformanceData::SetRenderVideoMemoryUsed(float value)
{
    render_video_memory_used_ = value;
}

float UniversalAutomationPerformanceData::GetRenderTextureMemoryUsed() const
{
    return render_texture_memory_used_;
}

void UniversalAutomationPerformanceData::SetRenderTextureMemoryUsed(float value)
{
    render_texture_memory_used_ = value;
}

float UniversalAutomationPerformanceData::GetRenderBufferMemoryUsed() const
{
    return render_buffer_memory_used_;
}

void UniversalAutomationPerformanceData::SetRenderBufferMemoryUsed(float value)
{
    render_buffer_memory_used_ = value;
}

UniversalAutomationPerformanceManager::UniversalAutomationPerformanceManager()
    : performance_manager_(Performance::get_singleton())
    , update_timer_(0.f)
    , fps_history_({})
    , last_fps_average_(0.f)
{
}

UniversalAutomationPerformanceManager::~UniversalAutomationPerformanceManager()
{
    /* Intentionally Left Blank -> no manual cleanup needed; Godot manages node lifetime. */
}

void UniversalAutomationPerformanceManager::_bind_methods()
{
    /* Intentionally Left Blank -> no GDScript-callable methods to expose for this internal manager. */
}

void UniversalAutomationPerformanceManager::_process(double delta)
{
    /* Calculates instantaneous FPS from frame delta time. */
    float fps = 1.0f / static_cast<float>(delta);
    fps_history_.append(fps);

    update_timer_ -= static_cast<float>(delta);

    /* Updates average FPS periodically based on configured frequency. */
    if (update_timer_ <= 0.0f)
    {
        last_fps_average_ = CalculateAverage(fps_history_);
        fps_history_.clear();
        update_timer_ = update_frequency_in_seconds_;
    }
}

void UniversalAutomationPerformanceManager::_ready()
{
    /* Intentionally Left Blank -> initialization is handled in the constructor and by the parent node. */
}

Ref<UniversalAutomationPerformanceData> UniversalAutomationPerformanceManager::GetPerformanceData()
{
    Ref<UniversalAutomationPerformanceData> data;
    data.instantiate();

    /* Populates performance data object with current metrics from the engine. */
    data->SetFps(performance_manager_->get_monitor(Performance::Monitor::TIME_FPS));
    data->SetAverageFps(last_fps_average_);
    data->SetTimeProcess(performance_manager_->get_monitor(Performance::Monitor::TIME_PROCESS));
    data->SetMemoryStatic(performance_manager_->get_monitor(Performance::Monitor::MEMORY_STATIC) * 0.000001);
    data->SetMemoryStaticMax(performance_manager_->get_monitor(Performance::Monitor::MEMORY_STATIC_MAX) * 0.000001);
    data->SetRenderTotalObjectsInFrame(performance_manager_->get_monitor(Performance::Monitor::RENDER_TOTAL_OBJECTS_IN_FRAME));
    data->SetRenderTotalPrimitivesInFrame(performance_manager_->get_monitor(Performance::Monitor::RENDER_TOTAL_PRIMITIVES_IN_FRAME));
    data->SetRenderTotalDrawCallsInFrame(performance_manager_->get_monitor(Performance::Monitor::RENDER_TOTAL_DRAW_CALLS_IN_FRAME));
    data->SetRenderVideoMemoryUsed(performance_manager_->get_monitor(Performance::Monitor::RENDER_VIDEO_MEM_USED) * 0.000001);
    data->SetRenderTextureMemoryUsed(performance_manager_->get_monitor(Performance::Monitor::RENDER_TEXTURE_MEM_USED) * 0.000001);
    data->SetRenderBufferMemoryUsed(performance_manager_->get_monitor(Performance::Monitor::RENDER_BUFFER_MEM_USED) * 0.000001);

    return data;
}

float UniversalAutomationPerformanceManager::CalculateAverage(const Vector<float>& float_array) const
{
    if (float_array.is_empty())
    {
        return 0.0f;
    }

    /* The average is calculated over the accumulated frame samples. */
    float sum = 0.0f;
    for (const float& value : float_array)
    {
        sum += value;
    }

    return sum / float_array.size();
}
