/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>

#include "report_writer/report_writer.h"
#include "settings/settings.h"
#include "utils/log.h"

using namespace qualcomm::automation_core_library;

ReportWriter::ReportWriter(const std::string& output_path)
    : output_path_(output_path)
    , separator_(Settings::GetInstance().use_semicolon_separator ? ";" : ",")
    , culture_name_(Settings::GetInstance().report_format_culture)
{
}

void ReportWriter::WriteLine(const std::string& line) const
{
    if (output_path_.empty())
    {
        return;
    }

    std::filesystem::path dir = std::filesystem::path(output_path_).parent_path();
    if (!std::filesystem::exists(dir))
    {
        std::filesystem::create_directories(dir);
    }

    std::ofstream file;
    file.open(output_path_, std::ios_base::out | std::ios_base::app);
    if (file.is_open())
    {
        file << line;
        file.close();
    }
    else
    {
        LOGW("[ReportWriter::WriteLine] Unable to open file: %s", output_path_.c_str());
    }
}

void ReportWriter::WriteHeader() const
{
    /* Intentionally Left Blank -> base class provides no default header;
     * derived report classes override this to write their specific column headers. */
}
