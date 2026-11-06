/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>

#include "nlohmann/json.hpp"
#include "parser.h"
#include "settings/settings.h"
#include "utils/log.h"

using namespace qualcomm::automation_core_library;

std::vector<std::string> Parser::FindFilesInDirectory(const std::string& directory, const std::string& extension)
{
    std::vector<std::string> found_files = {};

    try
    {
        for (const auto& entry : std::filesystem::directory_iterator(directory))
        {
            if (entry.is_regular_file() && entry.path().extension() == extension)
            {
                found_files.push_back(entry.path().filename().string());
            }
        }
    }
    catch (const std::filesystem::filesystem_error& error)
    {
        LOGW("[Parser::FindFilesInDirectory] Error: %s", error.what());
    }
    catch (const std::exception& error)
    {
        LOGW("[Parser::FindFilesInDirectory] Error: %s", error.what());
    }

    return found_files;
}

void Parser::Initialize()
{
    if (initialized_)
    {
        return;
    }

    Settings& settings = Settings::GetInstance();
    app_id_ = settings.app_id;
    app_version_ = settings.app_version;
    known_alias_ = {};
    initialized_ = true;
}

std::vector<std::string> Parser::SplitString(const std::string& str, char delimiter)
{
    std::vector<std::string> parts;
    std::stringstream stream(str);
    std::string item;
    while (std::getline(stream, item, delimiter))
    {
        parts.push_back(item);
    }
    return parts;
}

std::string Parser::ToPureNumericVersion(const std::string& version)
{
    const char delimiter = '.';

    /* Hyphens are treated as another dot separator, so pre-release suffixes like
     * "1.3.2-b2" are folded into the numeric comparison instead of being dropped. */
    std::string version_dot_forced = version;
    std::replace(version_dot_forced.begin(), version_dot_forced.end(), '-', delimiter);

    std::regex pattern("[0-9.]");
    std::smatch matcher;
    std::string numeric_version;

    std::string::const_iterator search_start(version_dot_forced.cbegin());
    while (std::regex_search(search_start, version_dot_forced.cend(), matcher, pattern))
    {
        numeric_version += matcher[0];
        search_start = matcher.suffix().first;
    }

    return numeric_version;
}

std::string Parser::ToFormattedVersion(const std::string& version)
{
    const char delimiter = '.';

    std::string version_dot_forced = version;
    std::replace(version_dot_forced.begin(), version_dot_forced.end(), '-', delimiter);

    std::vector<std::string> version_parts = SplitString(version_dot_forced, delimiter);

    /* Pad to 4 parts so shorter version strings (e.g. "1.3") compare correctly
     * against the always-4-part MinAppVersion format. */
    while (version_parts.size() < 4)
    {
        version_parts.push_back("0");
    }

    std::string formatted_version = version_parts[0] + delimiter + version_parts[1] + delimiter + version_parts[2] + delimiter + version_parts[3];

    return formatted_version;
}

bool Parser::IsAppSupported(const std::vector<SupportedApps>& supported_apps)
{
    if (supported_apps.empty())
    {
        return true;
    }
    const auto supported_app_iterator = std::find_if(supported_apps.begin(), supported_apps.end(), [&](const SupportedApps& app)
                                                     { return app.name == app_id_; });
    if (supported_app_iterator == supported_apps.end())
    {
        return false;
    }

    const MinAppVersion& min_app_version = supported_app_iterator->min_app_version;

    std::string min_app_version_str = std::to_string(min_app_version.major) + '.' +
                                      std::to_string(min_app_version.minor) + '.' +
                                      std::to_string(min_app_version.build) + '.' +
                                      std::to_string(min_app_version.revision);

    return ToPureNumericVersion(ToFormattedVersion(app_version_)) >= ToPureNumericVersion(min_app_version_str);
}

std::optional<AutomationTestTimeline> Parser::GetTimelineFromFile(const std::string& filename)
{
    Initialize();

    /* Check if the file exists to avoid file not found errors. */
    if (!std::filesystem::exists(filename))
    {
        LOGW("[Parser::GetTimelineFromFile] %s: File not found", filename.c_str());
        return std::nullopt;
    }

    std::ifstream file(filename);
    nlohmann::json json_helper;
    file >> json_helper;
    AutomationTestTimeline timeline;

    /* Parse the JSON file into an AutomationTestTimeline object */
    try
    {
        timeline = json_helper.get<AutomationTestTimeline>();
    }
    catch (const std::exception& error)
    {
        LOGW("[Parser::GetTimelineFromFile] Exception parsing from json: %s", error.what());
        return std::nullopt;
    }
    return timeline;
}

std::optional<TimelineInfo> Parser::GetTimelineInfo(const std::string& file_path)
{
    TimelineInfo info;
    info.file_name = std::filesystem::path(file_path).filename().string();

    std::optional<AutomationTestTimeline> loaded_timeline = GetTimelineFromFile(file_path);

    if (!loaded_timeline.has_value())
    {
        LOGW("[Parser::GetTimelineInfo] Timeline not valid, could not load timeline file '%s'", file_path.c_str());
        return std::nullopt;
    }

    if (loaded_timeline->timeline.empty())
    {
        LOGW("[Parser::GetTimelineInfo] Timeline not valid, '%s' has no sequences.", file_path.c_str());
        return std::nullopt;
    }

    if (loaded_timeline->metadata.name.empty())
    {
        LOGW("[Parser::GetTimelineInfo] Timeline not valid, '%s' has no metadata.name field.", file_path.c_str());
        return std::nullopt;
    }

    if (!IsAppSupported(loaded_timeline->metadata.supported_apps))
    {
        LOGW("[Parser::GetTimelineInfo] Timeline not valid, '%s': %s version %s not supported.", file_path.c_str(), app_id_.c_str(), app_version_.c_str());
        return std::nullopt;
    }

    const MetadataTimeline& metadata = loaded_timeline->metadata;
    info.name = metadata.name;
    info.description = metadata.description;
    info.estimated_time = metadata.estimated_time;

    return info;
}

std::optional<std::shared_ptr<TestStep>> Parser::ParseSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Action>& action_map, const std::map<std::string, Assertion>& assertion_map)
{
    const bool is_action = !sequence_item.play.empty();
    const bool is_assertion = !sequence_item.assertion.empty();

    /* Ensure that 'play' and 'assert' fields are not specified together */
    if (is_action && is_assertion)
    {
        LOGW("[Parser::ParseSequenceItem] Sequence item skipped: 'assert', 'play' fields cannot be specified together (%s - %s) ...", sequence_item.play.c_str(), sequence_item.assertion.c_str());
        return std::nullopt;
    }

    /* Parse the sequence item as an action if 'play' field is specified */
    if (is_action)
    {
        return GetActionStepFromSequenceItem(sequence_item, action_map);
    }

    /* Parse the sequence item as an assert if 'assert' field is specified */
    if (is_assertion)
    {
        return GetAssertionStepFromSequenceItem(sequence_item, assertion_map);
    }

    /* Handle empty sequence items by creating a delay test step */
    if (!(is_action || is_assertion))
    {
        if (sequence_item.delay == 0)
        {
            LOGW("[Parser::ParseSequenceItem] Empty sequence item skipped: 'play', 'assert', 'delay' fields empty");
            return std::nullopt;
        }
        return TestStep::CreateDelayTestStep(sequence_items_ids_++, sequence_item.label, static_cast<float>(sequence_item.delay) / 1000.f);
    }

    return std::nullopt;
}

std::optional<std::shared_ptr<TestStep>> Parser::GetActionStepFromSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Action>& action_map)
{
    auto action_iterator = action_map.find(sequence_item.play);

    /* Skip the sequence item if the action is not found in the action dictionary */
    if (action_iterator == action_map.end())
    {
        LOGW("[Parser::GetActionStepFromSequenceItem] Sequence item skipped: failed to find %s in action dictionary", sequence_item.play.c_str());
        return std::nullopt;
    }

    const Action& action_dictionary_item = action_iterator->second;

    /* Ensure required arguments are provided for the action */
    if (action_dictionary_item.requires_arguments && sequence_item.arguments.empty())
    {
        LOGW("[Parser::GetActionStepFromSequenceItem] Sequence item skipped: %s requires arguments, none found. - %s", sequence_item.play.c_str(), action_dictionary_item.description_args.c_str());
        return std::nullopt;
    }
    Hook action_hook = action_dictionary_item.hook;
    if (!sequence_item.arguments.empty())
    {
        /* Assign arguments to the action hook if accepted */
        if (action_dictionary_item.accepts_arguments)
        {
            /* Merge sequence item arguments into the hook, overriding any matching default keys. */
            for (const auto& [key, value] : sequence_item.arguments)
            {
                action_hook.arguments[key] = value;
            }
        }
        else
        {
            LOGW("[Parser::GetAssertionStepFromSequenceItem] %s does not accept arguments, field will be ignored", sequence_item.play.c_str());
        }
    }

    LOGD("[Parser::GetAssertionStepFromSequenceItem] Sequence item parsed: %s", sequence_item.play.c_str());

    /* Create and return an action test step */
    return TestStep::CreateActionTestStep(
        sequence_items_ids_++,
        sequence_item.play,
        action_dictionary_item.description,
        sequence_item.label,
        action_hook,
        static_cast<float>(sequence_item.delay) / 1000.f,
        static_cast<float>(sequence_item.timeout) / 1000.f,
        sequence_item.force_timeout,
        sequence_item.abort_on_fail);
}

std::optional<std::shared_ptr<TestStep>> Parser::GetAssertionStepFromSequenceItem(const SequenceItem& sequence_item, const std::map<std::string, Assertion>& assertion_map)
{
    auto assertion_iterator = assertion_map.find(sequence_item.assertion);

    /* Skip the sequence item if the assert is not found in the assert dictionary */
    if (assertion_iterator == assertion_map.end())
    {
        LOGW("[Parser::GetAssertionStepFromSequenceItem] Sequence item skipped: failed to find %s in assert dictionary", sequence_item.assertion.c_str());
        return std::nullopt;
    }

    const Assertion& assertion_dictionary_item = assertion_iterator->second;

    /* Ensure required arguments are provided for the assert */
    if (assertion_dictionary_item.requires_arguments && sequence_item.arguments.empty())
    {
        LOGW("[Parser::GetAssertionStepFromSequenceItem] Sequence item skipped: %s requires arguments, none found. - %s", sequence_item.assertion.c_str(), assertion_dictionary_item.description_args.c_str());
        return std::nullopt;
    }
    Hook assertion_hook = assertion_dictionary_item.hook;
    if (!sequence_item.arguments.empty())
    {
        /* Assign arguments to the assert hook if accepted */
        if (assertion_dictionary_item.accepts_arguments)
        {
            /* Merge sequence item arguments into the hook, overriding any matching default keys. */
            for (const auto& [key, value] : sequence_item.arguments)
            {
                assertion_hook.arguments[key] = value;
            }
        }
        else
        {
            LOGW("[Parser::GetAssertionStepFromSequenceItem] %s does not accept arguments, field will be ignored", sequence_item.assertion.c_str());
        }
    }

    LOGD("[Parser::GetAssertionStepFromSequenceItem] Sequence item parsed: %s", sequence_item.assertion.c_str());

    /* Create and return an assert test step */
    return TestStep::CreateAssertionTestStep(
        sequence_items_ids_++,
        sequence_item.assertion,
        assertion_dictionary_item.description,
        sequence_item.label,
        assertion_hook,
        static_cast<float>(sequence_item.delay) / 1000.f,
        static_cast<float>(sequence_item.duration) / 1000.f,
        static_cast<float>(sequence_item.timeout) / 1000.f,
        sequence_item.force_timeout,
        sequence_item.abort_on_fail);
}

Parser::Parser()
    : format_version_(2)
    , protected_dictionaries_filenames_({ "index.json" })
    , app_id_("-1")
    , app_version_("-1")
    , known_alias_({})
    , initialized_(false)
    , sequence_items_ids_(0)
{
}

void Parser::ParseDictionaries(const std::string& dictionary_folder, std::map<std::string, Action>& out_action_map, std::map<std::string, Assertion>& out_assertion_map)
{
    Initialize();

    /* Verify the existence of the dictionary folder to avoid errors */
    if (!std::filesystem::exists(dictionary_folder) || !std::filesystem::is_directory(dictionary_folder))
    {
        LOGW("[Parser::ParseDictionaries] Directory %s does not exist", dictionary_folder.c_str());
        return;
    }
    std::vector<std::string> dictionary_filenames = FindFilesInDirectory(dictionary_folder, ".json");

    for (const std::string& dictionary_filename : dictionary_filenames)
    {
        /* Skip protected dictionary files to avoid conflicts */
        if (protected_dictionaries_filenames_.find(dictionary_filename) != protected_dictionaries_filenames_.end())
        {
            continue;
        }
        LOGD("[Parser::ParseDictionaries] Reading actions and asserts for file: %s", dictionary_filename.c_str());

        std::string absolute_dictionary_path = std::filesystem::path(dictionary_folder).append(dictionary_filename).string();
        std::ifstream file(absolute_dictionary_path);
        nlohmann::json json_helper;
        file >> json_helper;
        Dictionary found_dictionary;

        try
        {
            found_dictionary = json_helper.get<Dictionary>();
        }
        catch (const std::exception& error)
        {
            LOGW("[Parser::ParseDictionaries] Exception parsing from json: %s", error.what());
            continue;
        }

        /* Ensure the dictionary format version matches the expected version */
        if (found_dictionary.metadata.format_version != format_version_)
        {
            LOGW("[Parser::ParseDictionaries] Dictionary skipped: format version mismatch (Expected %d - Found %d)", format_version_, found_dictionary.metadata.format_version);
            continue;
        }

        for (const auto& entry : found_dictionary.actions)
        {
            /* Skip actions not supported by the current app version */
            if (entry.supported_apps.size() >= 0 && !IsAppSupported(entry.supported_apps))
            {
                LOGW("[Parser::ParseDictionaries] Failed to add action with alias %s: %s version %s not supported.", entry.name.c_str(), app_id_.c_str(), app_version_.c_str());
                continue;
            }
            /* Ensure action names are unique to avoid conflicts */
            if (known_alias_.find(entry.name) != known_alias_.end())
            {
                LOGW("[Parser::ParseDictionaries] Failed to add action with alias %s: defined multiple times. Ensure your dictionaries use unique names!", entry.name.c_str());
                continue;
            }
            LOGD("[Parser::ParseDictionaries] Adding action: %s", entry.name.c_str());
            known_alias_.insert(entry.name);
            out_action_map.insert({ entry.name, entry });
        }

        for (const auto& entry : found_dictionary.assertions)
        {
            /* Skip asserts not supported by the current app version */
            if (entry.supported_apps.size() >= 0 && !IsAppSupported(entry.supported_apps))
            {
                LOGW("[Parser::ParseDictionaries] Failed to add assert with alias %s: %s version %s not supported.", entry.name.c_str(), app_id_.c_str(), app_version_.c_str());
                continue;
            }
            /* Ensure assert names are unique to avoid conflicts */
            if (known_alias_.find(entry.name) != known_alias_.end())
            {
                LOGW("[Parser::ParseDictionaries] Failed to add assert with alias %s: defined multiple times. Ensure your dictionaries use unique names!", entry.name.c_str());
                continue;
            }
            LOGD("[Parser::ParseDictionaries] Adding assertion: %s", entry.name.c_str());
            known_alias_.insert(entry.name);
            out_assertion_map.insert({ entry.name, entry });
        }
    }
}

std::optional<TimelineData> Parser::ParseTimeline(const std::string& filename, const std::map<std::string, Action>& action_map, const std::map<std::string, Assertion>& assertion_map)
{
    std::optional<AutomationTestTimeline> loaded_timeline = GetTimelineFromFile(filename);

    /* Return null if the timeline file cannot be loaded */
    if (!loaded_timeline.has_value())
    {
        return std::nullopt;
    }

    /* Skip timelines not supported by the current app version */
    if (!IsAppSupported(loaded_timeline->metadata.supported_apps))
    {
        LOGW("[Parser::ParseTimeline] Failed to parse timeline %s: %s version %s not supported", filename.c_str(), app_id_.c_str(), app_version_.c_str());
        return std::nullopt;
    }

    TimelineData timeline_data;
    timeline_data.file_name = std::filesystem::path(filename).filename().string();
    timeline_data.name = loaded_timeline->metadata.name;
    timeline_data.description = loaded_timeline->metadata.description;
    timeline_data.estimated_time = loaded_timeline->metadata.estimated_time;
    int sequence_index = 0;
    int total_steps_count = 0;
    float total_worst_case = 0.f;
    float total_best_case = 0.f;
    for (const TimelineItem& timeline_item : loaded_timeline->timeline)
    {
        LOGD("[Parser::ParseTimeline] Parsing Sequence %s ...", timeline_item.name.c_str());
        SequenceData sequence_as_queue;
        sequence_as_queue.sequence_id = sequence_index;
        sequence_as_queue.sequence_name = timeline_item.name;
        for (const SequenceItem& sequence_item : timeline_item.sequence)
        {
            /* Parse each sequence item and add valid test steps to the sequence queue */
            std::optional<std::shared_ptr<TestStep>> test_step = ParseSequenceItem(sequence_item, action_map, assertion_map);
            if (!test_step.has_value())
            {
                continue;
            }
            sequence_as_queue.test_steps_queue.push(*test_step);
            total_steps_count++;

            /* Worst case: timeout always runs in full.
             * Best case: timeout contributes only when forceTimeout is set (step is forced to run
             * for the full timeout even if it succeeds earlier); otherwise it contributes 0.
             * delay and duration are always fixed and contribute equally to both cases.
             * A fixed per-step overhead of 1/60 s is added to account for the one extra frame. */
            const float timeout_sec = static_cast<float>(sequence_item.timeout) / 1000.f;
            const float duration_sec = static_cast<float>(sequence_item.duration) / 1000.f;
            const float delay_sec = static_cast<float>(sequence_item.delay) / 1000.f;
            const float frame_overhead_sec = 1.f / 60.f;
            total_worst_case += timeout_sec + duration_sec + delay_sec + frame_overhead_sec;
            total_best_case += (sequence_item.force_timeout ? timeout_sec : 0.f) + duration_sec + delay_sec + frame_overhead_sec;
        }
        sequence_index++;
        timeline_data.sequences_queue.push(sequence_as_queue);
    }
    timeline_data.total_steps = total_steps_count;
    timeline_data.estimated_time_worst_case_seconds = total_worst_case;
    timeline_data.estimated_time_best_case_seconds = total_best_case;
    LOGD("[Parser::ParseTimeline] %s parsed successfully", filename.c_str());
    return timeline_data;
}
