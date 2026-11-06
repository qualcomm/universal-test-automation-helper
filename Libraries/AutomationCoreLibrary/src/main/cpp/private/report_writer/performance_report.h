/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <set>
#include <string>

#include "report_writer/report_writer.h"

namespace qualcomm::automation_core_library
{
    struct PerformanceReportArgs;

    /**
     * CSV report writer for performance metrics. Unlike the other report writers, the
     * header is derived lazily from the additional metric names seen on the first
     * WriteContentLine() call, since the set of engine-specific metrics is not known upfront.
     */
    class PerformanceReport : public ReportWriter
    {
    private:
        /**
         * Builds and writes the header row, including any additional metric columns
         * present in args.AdditionalPerformanceArgs.
         * @param args    First content row, used to discover which additional metric columns to add.
         */
        void WritePerformanceHeader(const PerformanceReportArgs& args);

        /**
         * Guards against writing the header more than once, since it is generated
         * on the first call to WriteContentLine() rather than at construction time.
         */
        bool performance_header_written_;

        /**
         * Additional metric header names already written, used to keep column order
         * stable across subsequent WriteContentLine() calls.
         */
        std::set<std::string> known_additional_headers_;

    public:
        /**
         * Default-constructs an inactive writer (empty output path); used as a placeholder
         * until CreateWriter<PerformanceReport>() produces a real instance.
         */
        PerformanceReport();

        /**
         * Opens (or creates) the CSV file at outputPath.
         * @see WritePerformanceHeader()
         * @note The header row is not written here; it is deferred to the first WriteContentLine() call.
         * @param output_path    Absolute filesystem path where the report file will be written.
         */
        explicit PerformanceReport(const std::string& output_path);

        /**
         * Appends one row of performance metrics, writing the header first if this is the
         * first call for this writer instance.
         * @param args    Column values for this frame's performance metrics.
         */
        void WriteContentLine(const PerformanceReportArgs& args);
    };
}