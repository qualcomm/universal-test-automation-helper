/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/performance.hpp>
#include <godot_cpp/classes/resource.hpp>

namespace godot
{
    /**
     * Resource class that stores performance metrics collected from the engine.
     * It includes frame rate, memory usage, and rendering statistics.
     */
    class UniversalAutomationPerformanceData : public Resource
    {
        GDCLASS(UniversalAutomationPerformanceData, Resource);

    private:
        float fps_ = 0.f;

        float average_fps_ = 0.f;

        /**
         * Time spent in processing logic per frame, in milliseconds.
         */
        float time_process_ = 0.f;

        /**
         * Current static memory usage, in megabytes.
         */
        float memory_static_ = 0.f;

        /**
         * Maximum static memory usage recorded, in megabytes.
         */
        float memory_static_max_ = 0.f;

        int render_total_objects_in_frame_ = 0;

        int render_total_primitives_in_frame_ = 0;

        int render_total_draw_calls_in_frame_ = 0;

        /**
         * Amount of video memory used, in megabytes.
         */
        float render_video_memory_used_ = 0.f;

        /**
         * Amount of texture memory used, in megabytes.
         */
        float render_texture_memory_used_ = 0.f;

        /**
         * Amount of buffer memory used, in megabytes.
         */
        float render_buffer_memory_used_ = 0.f;

    protected:
        static void _bind_methods();

    public:
        /**
         * @return Instantaneous frames-per-second reading for the frame this data snapshot was taken.
         */
        float GetFps() const;

        void SetFps(float value);

        /**
         * @see UniversalAutomationPerformanceManager::update_frequency_in_seconds_
         * @return Frames-per-second averaged over the manager's update window, smoothing out
         * single-frame spikes.
         */
        float GetAverageFps() const;

        void SetAverageFps(float value);

        /**
         * @return Time spent in processing logic, in milliseconds.
         */
        float GetTimeProcess() const;

        void SetTimeProcess(float value);

        /**
         * @return Current static memory usage, in megabytes.
         */
        float GetMemoryStatic() const;

        void SetMemoryStatic(float value);

        /**
         * @return Maximum static memory usage recorded, in megabytes.
         */
        float GetMemoryStaticMax() const;

        void SetMemoryStaticMax(float value);

        /**
         * @return Number of objects rendered in the last frame.
         */
        int GetRenderTotalObjectsInFrame() const;

        void SetRenderTotalObjectsInFrame(int value);

        /**
         * @return Number of primitives (vertices/triangles) rendered in the last frame.
         */
        int GetRenderTotalPrimitivesInFrame() const;

        void SetRenderTotalPrimitivesInFrame(int value);

        /**
         * @return Number of draw calls issued in the last frame.
         */
        int GetRenderTotalDrawCallsInFrame() const;

        void SetRenderTotalDrawCallsInFrame(int value);

        /**
         * @return Amount of video memory used, in megabytes.
         */
        float GetRenderVideoMemoryUsed() const;

        void SetRenderVideoMemoryUsed(float value);

        /**
         * @return Amount of texture memory used, in megabytes.
         */
        float GetRenderTextureMemoryUsed() const;

        void SetRenderTextureMemoryUsed(float value);

        /**
         * @return Amount of buffer memory used, in megabytes.
         */
        float GetRenderBufferMemoryUsed() const;

        void SetRenderBufferMemoryUsed(float value);
    };

    /**
     * Manager class responsible for collecting and calculating performance metrics.
     * It interfaces with Godot's Performance singleton and aggregates data for reporting.
     */
    class UniversalAutomationPerformanceManager : public Node
    {
        GDCLASS(UniversalAutomationPerformanceManager, Node)

    private:
        Performance* performance_manager_ = nullptr;

        float update_timer_ = 0.f;

        /**
         * Frequency in seconds at which performance data is updated.
         */
        float update_frequency_in_seconds_;

        /**
         * History of recent FPS values used to compute average FPS.
         */
        Vector<float> fps_history_ = {};

        float last_fps_average_ = 0.f;

        /**
         * Calculates the average of a float array.
         * @param float_array    Array of float values.
         * @return Average value.
         */
        float CalculateAverage(const Vector<float>& float_array) const;

    protected:
        static void _bind_methods();

    public:
        UniversalAutomationPerformanceManager();

        ~UniversalAutomationPerformanceManager();

        /**
         * Retrieves the current performance data.
         * @return Reference to a performance data resource.
         */
        Ref<UniversalAutomationPerformanceData> GetPerformanceData();

        /**
         * Called every frame to update performance metrics.
         * @param delta    Time elapsed since the last frame, in seconds.
         */
        void _process(double delta) override;

        /**
         * Called when the node is added to the scene.
         * Initializes performance tracking.
         */
        void _ready() override;
    };
}
