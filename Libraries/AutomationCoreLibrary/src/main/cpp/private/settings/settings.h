/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "automation_core_library.h"
#include <iostream>

struct ACL_TestAutomationSettings;

namespace qualcomm::automation_core_library
{
    /**
     * Device-relative paths used to locate dictionaries, timelines, and write reports.
     */
    struct SettingsPaths
    {
        /**
         * Base folder all other paths in this struct are resolved relative to, not to each other.
         */
        std::string root_folder;

        /**
         * Folder, relative to RootFolder, scanned for dictionary JSON files.
         */
        std::string dictionary_repository;

        /**
         * Folder, relative to RootFolder, scanned for timeline JSON files.
         */
        std::string timeline_repository;

        /**
         * Folder, relative to RootFolder, where automation/test/performance reports are written.
         */
        std::string output_folder;
    };

    /**
     * Singleton holding the active test automation configuration, populated once via
     * SetSettings() during Manager::Initialize().
     */
    class Settings
    {
    public:
        Settings(const Settings&) = delete;

        Settings& operator=(const Settings&) = delete;

        /**
         * Returns the process-wide Settings instance.
         * @note Values are default-constructed until SetSettings() is called from
         * Manager::Initialize().
         * @return Reference to the singleton instance.
         */
        static Settings& GetInstance();

        /**
         * Copies fields from the public ACL_TestAutomationSettings (fixed-size char arrays) into
         * this instance's std::string members, so the rest of the core library can work with
         * ordinary strings instead of the C ABI representation.
         * @param settings    Settings supplied by the integrating application via ACL_Initialize.
         */
        void SetSettings(const ACL_TestAutomationSettings& settings);

        /**
         * Logs the current settings at info verbosity.
         * @note Useful for diagnosing report/timeline path issues at timeline start.
         */
        void Print() const;

        /**
         * Identifier for the running application, checked against each dictionary/timeline's
         * supportedApps list to determine compatibility.
         */
        std::string app_id;

        /**
         * Version of the running application, compared against each supportedApps entry's
         * MinAppVersion to determine compatibility.
         */
        std::string app_version;

        /**
         * Resolved paths used to locate dictionaries, timelines, and write reports.
         */
        SettingsPaths settings_paths;

        /**
         * When false, all report writing (automation/test/performance) is skipped entirely,
         * regardless of whether a timeline is running.
         */
        bool enable_reporting;

        /**
         * Locale name used to format numeric/date values written to reports.
         */
        std::string report_format_culture;

        /**
         * When true, report CSV columns are separated with ';' instead of ',' (useful
         * for locales where ',' is the decimal separator).
         */
        bool use_semicolon_separator;

        /**
         * When true on Windows, RootFolder is rooted at the user documents directory instead of
         * the application's own working directory. Ignored on non-Windows platforms.
         */
        bool use_user_document_dir_as_root_for_windows;

        /**
         * Lowest severity level of log messages that will be recorded.
         */
        ACL_LogVerbosity min_log_verbosity_level;

    private:
        /**
         * Private constructor to prevent instantiation.
         */
        Settings();
    };
}
