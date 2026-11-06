/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#include <set>
#include <string>
#include <vector>

#include "report_writer/performance_report.h"
#include "report_writer/report_writer_structs.h"
#include "settings/settings.h"
#include "utils/log.h"
#include "utils/utils.h"

using namespace qualcomm::automation_core_library;

PerformanceReport::PerformanceReport(const std::string& output_path)
    : ReportWriter(output_path)
    , performance_header_written_(false)
    , known_additional_headers_({})
{
}

void PerformanceReport::WritePerformanceHeader(const PerformanceReportArgs& args)
{
    std::vector<std::string> header_items = {
        "Date",
        "Time",
        "FPS",
        "FPS (avg since last)",
    };

    /* Additional headers are accumulated across calls since not every engine reports
     * the same set of metrics on every frame. */
    for (const std::pair<std::string, std::string>& additional_arg : args.additional_performance_args)
    {
        known_additional_headers_.insert(additional_arg.first);
    }

    for (const auto& header : known_additional_headers_)
    {
        header_items.push_back(header);
    }

    WriteLine(string_utils::Join(header_items, separator_));
}

void PerformanceReport::WriteContentLine(const PerformanceReportArgs& args)
{
    if (!performance_header_written_)
    {
        WritePerformanceHeader(args);
        performance_header_written_ = true;
    }

    const std::string new_line = "\n";
    const std::string time = string_utils::GetCurrentTime(culture_name_);
    const std::string date = string_utils::GetCurrentDate(culture_name_);
    const std::string frames_per_second = string_utils::SetPrecision(args.frames_per_second, 2);
    const std::string frames_per_second_average = string_utils::SetPrecision(args.frames_per_second_average, 2);

    std::vector<std::string> items = {
        date,
        time,
        frames_per_second,
        frames_per_second_average
    };

    for (const std::string& additional_item : known_additional_headers_)
    {
        auto found_item = std::find_if(
            args.additional_performance_args.begin(),
            args.additional_performance_args.end(),
            [&additional_item](const std::pair<std::string, std::string>& element)
            {
                return element.first == additional_item;
            });

        /* This line's args may not carry a value for a header seen on a previous line
         * (metric not reported this frame), so keep column alignment with an empty cell. */
        if (found_item != args.additional_performance_args.end())
        {
            items.push_back(found_item->second);
        }
        else
        {
            items.push_back("");
        }
    }

    const std::string content_line = string_utils::Join(items, separator_);
    WriteLine(new_line + content_line);
}