/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <string>

#include "report_writer/report_writer.h"

namespace qualcomm::automation_core_library
{
    struct AutomationReportArgs;

    /**
     * CSV report writer for sequence automation runs (logs the execution of the steps during a test).
     */
    class AutomationReport : public ReportWriter
    {
    private:
        /**
         * Writes the fixed column header row matching the fields in AutomationReportArgs.
         */
        virtual void WriteHeader() const override;

    public:
        /**
         * Opens (or creates) the CSV file at outputPath for appending automation report rows.
         * @param output_path    Absolute filesystem path where the report file will be written.
         */
        AutomationReport(const std::string& output_path);

        /**
         * Appends one row describing a single test step execution to the report file.
         * @param args    Column values describing the executed test step.
         */
        void WriteContentLine(const AutomationReportArgs& args) const;
    };
}