/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#include <vector>

#include "report_writer/automation_report.h"
#include "report_writer/report_writer_structs.h"
#include "settings/settings.h"
#include "utils/log.h"
#include "utils/string_conversion.h"
#include "utils/utils.h"

using namespace qualcomm::automation_core_library;

void AutomationReport::WriteHeader() const
{
    /* Prepare header for the report */
    const std::vector<std::string> header = { "Date", "Time", "Elapsed Time", "Id", "Source", "Alias", "Controller", "Type", "Arguments", "Status", "Result", "Comments" };
    const std::string header_line = string_utils::Join(header, separator_);
    LOGD("[AutomationReport::WriteHeader] Writing line in: %s", output_path_.c_str());
    WriteLine(header_line);
}

AutomationReport::AutomationReport(const std::string& output_path)
    : ReportWriter(output_path)
{
}

void AutomationReport::WriteContentLine(const AutomationReportArgs& args) const
{
    const std::string new_line = "\n";
    const std::string time = string_utils::GetCurrentTime(culture_name_);
    const std::string date = string_utils::GetCurrentDate(culture_name_);
    const std::string id = std::to_string(args.id);
    const std::string elapsed_time = string_utils::SetPrecision(args.elapsed_time, 2) + std::string("s");
    const std::vector<std::string> items = { date,
                                             time,
                                             elapsed_time,
                                             id,
                                             args.source,
                                             args.alias,
                                             args.hook.controller,
                                             args.hook.type,
                                             MapToArgumentsString(args.hook.arguments),
                                             args.status,
                                             args.result,
                                             args.comments };
    const std::string content_line = string_utils::Join(items, separator_);
    WriteLine(new_line + content_line);
}