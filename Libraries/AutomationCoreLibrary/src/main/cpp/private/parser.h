/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "parse_structs.h"
#include "timeline_structs.h"

namespace qualcomm::automation_core_library
{
    /**
     * Parses dictionary and timeline JSON files into the in-memory structures the automation core
     * consumes, validating app/version compatibility and cross-referencing step aliases against the
     * loaded dictionaries.
     */
    class Parser
    {
    public:
        Parser();

        /**
         * Scans dictionaryFolder for JSON dictionary files and merges their action/assertion aliases
         * into the output maps, which later timeline parsing resolves step names against.
         * @note Files matching a name in _ProtectedDictionariesFilenames are skipped.
         * @param dictionary_folder    Path to the dictionary folder.
         * @param out_action_map       Output map of actions, keyed by alias; entries are added, not cleared.
         * @param out_assertion_map    Output map of assertions, keyed by alias; entries are added, not cleared.
         */
        void ParseDictionaries(const std::string& dictionary_folder, std::map<std::string, Action>& out_action_map, std::map<std::string, Assertion>& out_assertion_map);

        /**
         * Loads and validates a timeline JSON file, checking app/version compatibility and
         * resolving every referenced step against actionMap/assertionMap before returning.
         * @param filename         Filename of the timeline JSON file, including extension.
         * @param action_map       Dictionary of known actions, keyed by alias.
         * @param assertion_map    Dictionary of known assertions, keyed by alias.
         * @return Parsed timeline, or std::nullopt if the file is malformed, unsupported for this
         * app, or references an alias missing from the dictionaries.
         */
        std::optional<TimelineData> ParseTimeline(
            const std::string& filename,
            const std::map<std::string, Action>& action_map,
            const std::map<std::string, Assertion>& assertion_map);

        /**
         * Retrieves timeline info from a timeline JSON file.
         * @param file_path    Full path to the timeline JSON file.
         * @return TimelineInfo populated from the file's metadata block, or std::nullopt if the file
         * cannot be loaded, metadata.name is absent, or the timeline contains no sequences.
         */
        std::optional<TimelineInfo> GetTimelineInfo(const std::string& file_path);

        /**
         * Determines whether sequenceItem is an action or an assertion and delegates to the
         * corresponding Get*StepFromSequenceItem helper.
         * @note Used for both timeline steps and manually enqueued priority steps.
         * @param sequence_item    Sequence item to parse.
         * @param action_map       Dictionary of known actions, keyed by alias.
         * @param assertion_map    Dictionary of known assertions, keyed by alias.
         * @return Parsed test step, or std::nullopt if the alias is not found in either map.
         */
        std::optional<std::shared_ptr<TestStep>> ParseSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Action>& action_map, const std::map<std::string, Assertion>& assertion_map);

    private:
        /**
         * Timeline JSON schema version this Parser was built to read.
         */
        int format_version_;

        /**
         * Dictionary filenames that are reserved by the library and must be skipped
         * when loading user-provided dictionaries.
         */
        std::set<std::string> protected_dictionaries_filenames_;

        /**
         * Application identifier from ACL_TestAutomationSettings, used by IsAppSupported() to
         * check a timeline's supportedApps entries against the running app.
         */
        std::string app_id_;

        /**
         * Application version from ACL_TestAutomationSettings, compared against a timeline's
         * supportedApps version constraints by IsAppSupported().
         */
        std::string app_version_;

        /**
         * Aliases already assigned to a parsed action/assertion, used to detect and reject
         * duplicate alias definitions across dictionary files.
         */
        std::set<std::string> known_alias_;

        /**
         * Guards Initialize() so _ProtectedDictionariesFilenames and other one-time setup only run once.
         */
        bool initialized_;

        /**
         * Monotonically increasing counter used to assign unique IDs to parsed sequence items.
         */
        int sequence_items_ids_;

        /**
         * Finds all files in directory with a specific extension.
         * @param directory    Path to the directory.
         * @param extension    File extension to search for, including the leading dot (e.g. ".json").
         * @return Full paths of matching files; empty if directory does not exist or has no matches.
         */
        std::vector<std::string> FindFilesInDirectory(const std::string& directory, const std::string& extension);

        /**
         * Populates _ProtectedDictionariesFilenames and other one-time internal state.
         * @note No-ops on subsequent calls once _Initialized is set.
         */
        void Initialize();

        /**
         * Splits a string by a delimiter.
         * @param str          String to split.
         * @param delimiter    Character to split on.
         * @return Substrings between occurrences of delimiter, in order.
         */
        std::vector<std::string> SplitString(const std::string& str, char delimiter);

        /**
         * Converts a version string to a pure numeric version by stripping separators and suffixes.
         * @param version    Version string that is not purely numeric (e.g. "1.3.2-b2").
         * @return Numeric-only version string (e.g. "1322").
         */
        std::string ToPureNumericVersion(const std::string& version);

        /**
         * Converts a version string to a formatted 4-component version string.
         * @param version    Version string that may contain non-numeric characters and hyphens (e.g. "1.3.2").
         * @return Formatted version string in "%s.%s.%s.%s" form (e.g. "1.3.2.0").
         */
        std::string ToFormattedVersion(const std::string& version);

        /**
         * Checks whether the running app matches one of the given supported-app constraints.
         * @param supported_apps    List of app id/version constraints declared by a timeline.
         * @return True if the running app id and version satisfy at least one constraint, false otherwise.
         */
        bool IsAppSupported(const std::vector<SupportedApps>& supported_apps);

        /**
         * Loads and deserializes a timeline JSON file without resolving its step references.
         * @param filename    Filename of the timeline JSON file, including extension.
         * @return Deserialized timeline data, or std::nullopt if the file cannot be found or parsed.
         */
        std::optional<AutomationTestTimeline> GetTimelineFromFile(const std::string& filename);

        /**
         * Parses a sequence item into an action step.
         * @param sequence_item    Sequence item to parse.
         * @param action_map       Dictionary of known actions, keyed by alias.
         * @return Parsed action step, or std::nullopt if sequenceItem's alias is not found in actionMap.
         */
        std::optional<std::shared_ptr<TestStep>> GetActionStepFromSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Action>& action_map);

        /**
         * Parses a sequence item into an assertion step.
         * @param sequence_item    Sequence item to parse.
         * @param assertion_map    Dictionary of known assertions, keyed by alias.
         * @return Parsed assertion step, or std::nullopt if sequenceItem's alias is not found in assertionMap.
         */
        std::optional<std::shared_ptr<TestStep>> GetAssertionStepFromSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Assertion>& assertion_map);
    };
}