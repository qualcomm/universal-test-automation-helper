/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "settings/settings.h"
#include "utils/log.h"
#include "utils/string_conversion.h"

using namespace qualcomm::automation_core_library;

Settings& Settings::GetInstance()
{
    static Settings instance;
    return instance;
}

void Settings::SetSettings(const ACL_TestAutomationSettings& settings)
{
    app_id = ACL_CHAR_ARRAY_TO_STRING(settings.app_id);
    app_version = ACL_CHAR_ARRAY_TO_STRING(settings.app_version);
    settings_paths.root_folder = ACL_CHAR_ARRAY_TO_STRING(settings.settings_paths.root_folder);
    settings_paths.dictionary_repository = ACL_CHAR_ARRAY_TO_STRING(settings.settings_paths.dictionary_repository);
    settings_paths.timeline_repository = ACL_CHAR_ARRAY_TO_STRING(settings.settings_paths.timeline_repository);
    settings_paths.output_folder = ACL_CHAR_ARRAY_TO_STRING(settings.settings_paths.output_folder);
    use_user_document_dir_as_root_for_windows = settings.use_user_document_dir_as_root_for_windows;
    enable_reporting = settings.enable_reporting;
    report_format_culture = ACL_CHAR_ARRAY_TO_STRING(settings.report_format_culture);
    use_semicolon_separator = settings.use_semicolon_separator;
    min_log_verbosity_level = settings.min_log_verbosity_level;
}

void Settings::Print() const
{
    LOGI("[Settings::Print] AppId: %s", app_id.c_str());
    LOGI("[Settings::Print] AppVersion: %s", app_version.c_str());
    LOGI("[Settings::Print] SettingsPaths.RootFolder: %s", settings_paths.root_folder.c_str());
    LOGI("[Settings::Print] SettingsPaths.DictionaryRepository: %s", settings_paths.dictionary_repository.c_str());
    LOGI("[Settings::Print] SettingsPaths.TimelineRepository: %s", settings_paths.timeline_repository.c_str());
    LOGI("[Settings::Print] SettingsPaths.OutputFolder: %s", settings_paths.output_folder.c_str());
    LOGI("[Settings::Print] UseUserDocumentDirAsRootForWindows: %d", use_user_document_dir_as_root_for_windows);
    LOGI("[Settings::Print] EnableReporting: %d", enable_reporting);
    LOGI("[Settings::Print] ReportFormatCulture: %s", report_format_culture.c_str());
    LOGI("[Settings::Print] UseSemicolonSeparator: %d", use_semicolon_separator);
    LOGI("[Settings::Print] MinLogVerbosityLevel: %d", min_log_verbosity_level);
}

Settings::Settings()
    : app_id("None")
    , settings_paths({ "", "Repositories/Dictionaries", "Repositories/Timelines", "Output" })
    , enable_reporting(true)
    , report_format_culture("en-US")
    , use_semicolon_separator(false)
    , use_user_document_dir_as_root_for_windows(true)
    , min_log_verbosity_level(ACL_LOG_INFO)
{
}
