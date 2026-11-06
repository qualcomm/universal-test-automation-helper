/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <nlohmann/json.hpp>
#include <string>

namespace qualcomm::automation_core_library
{
#pragma region "Dictionary Structs"

    /**
     * Minimum application version required to use a dictionary entry or timeline, matched
     * component-by-component against the running app's version.
     */
    struct MinAppVersion
    {
        /**
         * Major version component.
         */
        int32_t major;

        /**
         * Minor version component.
         */
        int32_t minor;

        /**
         * Build version component.
         */
        int32_t build;

        /**
         * Revision version component.
         */
        int32_t revision;
    };

    /**
     * App identifier and minimum version constraint a dictionary entry or timeline is valid for.
     */
    struct SupportedApps
    {
        /**
         * App identifier this entry applies to, matched against ACL_TestAutomationSettings.AppId.
         */
        std::string name;

        /**
         * Lowest app version, for the matched Name, allowed to use this dictionary entry/timeline.
         */
        MinAppVersion min_app_version;
    };

    /**
     * Describes a native controller/type pair to invoke, plus its arguments, shared by
     * both actions and assertions.
     */
    struct Hook
    {
        /**
         * Controller identifier grouping related actions/assertions on the native side.
         */
        std::string controller;

        /**
         * Type identifier naming the specific action or assertion within Controller.
         */
        std::string type;

        /**
         * Default arguments declared in the dictionary entry, merged with per-step overrides at
         * timeline-parse time.
         */
        std::map<std::string, std::string> arguments;
    };

    /**
     * Dictionary entry describing a single assertion that a timeline can reference by Name.
     */
    struct Assertion
    {
        /**
         * Alias used by timelines to reference this assertion.
         */
        std::string name;

        /**
         * Human-readable description of what the assertion checks, surfaced in reports.
         */
        std::string description;

        /**
         * Human-readable description of the accepted arguments format, surfaced in warning logs
         * when a timeline calls this assertion without the arguments RequiresArguments demands.
         */
        std::string description_args;

        /**
         * Description of the condition under which the assertion is considered passed.
         */
        std::string description_pass;

        /**
         * Whether this assertion accepts arguments at all.
         */
        bool accepts_arguments;

        /**
         * Whether a timeline step referencing this assertion must supply arguments.
         */
        bool requires_arguments;

        /**
         * App id/version constraints this assertion is available under; empty means unrestricted.
         */
        std::vector<SupportedApps> supported_apps;

        /**
         * Native controller/type pair and default arguments this assertion resolves to.
         */
        Hook hook;
    };

    /**
     * Dictionary entry describing a single action that a timeline can reference by Name.
     */
    struct Action
    {
        /**
         * Alias used by timelines to reference this action.
         */
        std::string name;

        /**
         * Human-readable description of what the action does, surfaced in reports.
         */
        std::string description;

        /**
         * Human-readable description of the accepted arguments format, surfaced in warning logs
         * when a timeline calls this action without the arguments RequiresArguments demands.
         */
        std::string description_args;

        /**
         * Whether this action accepts arguments at all.
         */
        bool accepts_arguments;

        /**
         * Whether a timeline step referencing this action must supply arguments.
         */
        bool requires_arguments;

        /**
         * App id/version constraints this action is available under; empty means unrestricted.
         */
        std::vector<SupportedApps> supported_apps;

        /**
         * Native controller/type pair and default arguments this action resolves to.
         */
        Hook hook;
    };

    /**
     * Metadata block at the top of a dictionary JSON file.
     */
    struct MetadataDictionary
    {
        /**
         * Human-readable name of the dictionary.
         */
        std::string name;

        /**
         * Human-readable description of the dictionary's purpose.
         */
        std::string description;

        /**
         * Schema version this dictionary file was authored against.
         */
        int32_t format_version;
    };

    /**
     * Fully deserialized contents of a single dictionary JSON file.
     */
    struct Dictionary
    {
        /**
         * Metadata block describing this dictionary.
         */
        MetadataDictionary metadata;

        /**
         * Actions declared by this dictionary file.
         */
        std::vector<Action> actions;

        /**
         * Assertions declared by this dictionary file.
         */
        std::vector<Assertion> assertions;
    };

    /**
     * Deserializes a MinAppVersion from its JSON representation.
     * @param j    JSON node containing the Major/Minor/Build/Revision fields.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, MinAppVersion& v);

    /**
     * Deserializes a SupportedApps entry from its JSON representation.
     * @param j    JSON node containing the app name and minimum version fields.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, SupportedApps& v);

    /**
     * Deserializes a Hook from its JSON representation.
     * @param j    JSON node containing the controller, type, and arguments fields.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, Hook& v);

    /**
     * Deserializes an Assertion dictionary entry from its JSON representation.
     * @param j    JSON node containing the assertion's fields as defined in the dictionary schema.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, Assertion& v);

    /**
     * Deserializes an Action dictionary entry from its JSON representation.
     * @param j    JSON node containing the action's fields as defined in the dictionary schema.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, Action& v);

    /**
     * Deserializes a dictionary file's metadata block from its JSON representation.
     * @param j    JSON node containing the metadata fields.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, MetadataDictionary& v);

    /**
     * Deserializes a full dictionary file from its JSON representation.
     * @param j    Root JSON node of the dictionary file.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, Dictionary& v);

#pragma endregion

#pragma region "Timeline Structs"

    /**
     * A single entry in a timeline's sequence array, referencing either an action (Play) or an
     * assertion (Assert) by alias.
     */
    struct SequenceItem
    {
        /**
         * Delay, in milliseconds, before the sequence item executes.
         */
        int32_t delay;

        /**
         * Alias of the action to play; empty if this item is an assertion instead.
         */
        std::string play;

        /**
         * Alias of the assertion to check; empty if this item is an action instead.
         */
        std::string assertion;

        /**
         * Per-step argument overrides merged with the dictionary entry's default Hook.Arguments.
         */
        std::map<std::string, std::string> arguments;

        /**
         * Duration, in milliseconds, the assertion is checked for (unused for actions).
         */
        int32_t duration;

        /**
         * Timeout, in milliseconds, after which the step is considered failed/forced.
         */
        int32_t timeout;

        /**
         * Whether the step is held open for the full Timeout even if it finishes earlier.
         */
        bool force_timeout;

        /**
         * Whether the active timeline should be aborted if this step does not succeed.
         */
        bool abort_on_fail;

        /**
         * Optional user-defined label for this specific sequence item.
         */
        std::string label;
    };

    /**
     * A single named sequence of steps within a timeline file.
     */
    struct TimelineItem
    {
        /**
         * Human-readable name of the sequence.
         */
        std::string name;

        /**
         * Human-readable description of the sequence's purpose.
         */
        std::string description;

        /**
         * Estimated duration of the sequence, as authored in the timeline JSON.
         */
        std::string estimated_time;

        /**
         * Ordered steps that make up this sequence.
         */
        std::vector<SequenceItem> sequence;
    };

    /**
     * Metadata block at the top of a timeline JSON file.
     */
    struct MetadataTimeline
    {
        /**
         * Human-readable name of the timeline.
         */
        std::string name;

        /**
         * Human-readable description of the timeline's purpose.
         */
        std::string description;

        /**
         * Estimated total duration of the timeline, as authored in the timeline JSON.
         */
        std::string estimated_time;

        /**
         * App id/version constraints this timeline is valid for; empty means unrestricted.
         */
        std::vector<SupportedApps> supported_apps;

        /**
         * Schema version this timeline file was authored against.
         */
        int32_t format_version;
    };

    /**
     * Fully deserialized contents of a single timeline JSON file.
     */
    struct AutomationTestTimeline
    {
        /**
         * Metadata block describing this timeline.
         */
        MetadataTimeline metadata;

        /**
         * Ordered sequences that make up this timeline.
         */
        std::vector<TimelineItem> timeline;
    };

    /**
     * Deserializes a SequenceItem from its JSON representation.
     * @param j    JSON node containing the sequence item's fields as defined in the timeline schema.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, SequenceItem& v);

    /**
     * Deserializes a TimelineItem from its JSON representation.
     * @param j    JSON node containing the sequence's fields as defined in the timeline schema.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, TimelineItem& v);

    /**
     * Deserializes a timeline file's metadata block from its JSON representation.
     * @param j    JSON node containing the metadata fields.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, MetadataTimeline& v);

    /**
     * Deserializes a full timeline file from its JSON representation.
     * @param j    Root JSON node of the timeline file.
     * @param v    Output struct populated from j.
     */
    void from_json(const nlohmann::json& j, AutomationTestTimeline& v);

#pragma endregion

    /**
     * Lightweight metadata for a timeline file discovered in the timeline repository.
     */
    struct TimelineInfo
    {
        /**
         * Filename including extension (e.g. "MyTimeline.json"). Pass this value directly to
         * ACL_StartTimeline.
         */
        std::string file_name;

        /**
         * Human-readable name from the timeline JSON metadata.name field.
         */
        std::string name;

        /**
         * Description from the timeline JSON metadata.description field.
         */
        std::string description;

        /**
         * Estimated duration from the timeline JSON metadata.estimatedTime field.
         */
        std::string estimated_time;
    };
}