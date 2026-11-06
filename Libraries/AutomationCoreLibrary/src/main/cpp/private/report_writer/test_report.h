/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <string>

#include "report_writer/report_writer.h"

namespace qualcomm::automation_core_library
{
    struct TestReportArgs;

    /**
     * CSV report writer for sequence test runs (result of the Assertions executed during a test).
     */
    class TestReport : public ReportWriter
    {
    private:
        /**
         * Writes the fixed column header row matching the fields in TestReportArgs.
         */
        void WriteHeader() const override;

    public:
        /**
         * Opens (or creates) the CSV file at outputPath for appending test report rows.
         * @param output_path    Absolute filesystem path where the report file will be written.
         */
        explicit TestReport(const std::string& output_path);

        /**
         * Appends one row describing a single assertion's final pass/fail outcome to the report file.
         * @param args    Column values describing the assertion's outcome.
         */
        void WriteContentLine(const TestReportArgs& args) const;
    };
}
