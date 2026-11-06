/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <vector>

#include "report_writer/report_writer_structs.h"
#include "report_writer/test_report.h"
#include "settings/settings.h"
#include "utils/log.h"
#include "utils/string_conversion.h"
#include "utils/utils.h"

using namespace qualcomm::automation_core_library;

void TestReport::WriteHeader() const
{
    const std::vector<std::string> header = {
        "Date",
        "Time",
        "Execution Time",
        "Id",
        "Source",
        "Alias",
        "Arguments",
        "Status",
        "Result",
        "Comments"
    };
    const std::string header_line = string_utils::Join(header, separator_);
    WriteLine(header_line);
}

TestReport::TestReport(const std::string& output_path)
    : ReportWriter(output_path)
{
}

void TestReport::WriteContentLine(const TestReportArgs& args) const
{
    const std::string new_line = "\n";
    const std::string time = string_utils::GetCurrentTime(culture_name_);
    const std::string date = string_utils::GetCurrentDate(culture_name_);
    const std::string id = std::to_string(args.id);
    const std::string elapsed_time = string_utils::SetPrecision(args.execution_time, 2) + std::string("s");
    const std::vector<std::string> items = {
        date,
        time,
        elapsed_time,
        id,
        args.source,
        args.alias,
        MapToArgumentsString(args.hook.arguments),
        args.status,
        args.result,
        args.comments
    };
    const std::string content_line = string_utils::Join(items, separator_);
    WriteLine(new_line + content_line);
}