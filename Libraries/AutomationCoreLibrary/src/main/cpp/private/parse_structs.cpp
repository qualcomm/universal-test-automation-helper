/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#include "parse_structs.h"
#include "utils/string_conversion.h"

namespace qualcomm::automation_core_library
{

#pragma region "Dictionary Structs"

    void from_json(const nlohmann::json& j, MinAppVersion& v)
    {
        v.major = j.value("major", 0);
        v.minor = j.value("minor", 0);
        v.build = j.value("build", 0);
        v.revision = j.value("revision", 0);
    }

    void from_json(const nlohmann::json& j, SupportedApps& v)
    {
        v.name = j.value("name", "");
        v.min_app_version = j.value("minAppVersion", MinAppVersion{});
    }

    void from_json(const nlohmann::json& j, Hook& v)
    {
        v.type = j.value("type", "");
        v.controller = j.value("controller", "");
        v.arguments = ParseArgumentsToMap(j.value("arguments", ""));
    }

    void from_json(const nlohmann::json& j, Assertion& v)
    {
        v.name = j.value("name", "");
        v.description = j.value("description", "");
        v.description_args = j.value("descriptionArgs", "");
        v.description_pass = j.value("descriptionPass", "");
        v.accepts_arguments = j.value("acceptsArguments", false);
        v.requires_arguments = j.value("requiresArguments", false);
        v.supported_apps = j.value("supportedApps", std::vector<SupportedApps>{});
        v.hook = j.value("hook", Hook{});
    }

    void from_json(const nlohmann::json& j, Action& v)
    {
        v.name = j.value("name", "");
        v.description = j.value("description", "");
        v.description_args = j.value("descriptionArgs", "");
        v.accepts_arguments = j.value("acceptsArguments", false);
        v.requires_arguments = j.value("requiresArguments", false);
        v.supported_apps = j.value("supportedApps", std::vector<SupportedApps>{});
        v.hook = j.value("hook", Hook{});
    }

    void from_json(const nlohmann::json& j, MetadataDictionary& v)
    {
        v.name = j.value("name", "");
        v.description = j.value("description", "");
        v.format_version = j.value("formatVersion", 0);
    }

    void from_json(const nlohmann::json& j, Dictionary& v)
    {
        v.metadata = j.value("metadata", MetadataDictionary{});
        v.actions = j.value("actions", std::vector<Action>{});
        v.assertions = j.value("assertions", std::vector<Assertion>{});
    }

#pragma endregion

#pragma region "Timeline Structs"

    void from_json(const nlohmann::json& j, SequenceItem& v)
    {
        v.delay = j.value("delay", 0);
        v.play = j.value("play", "");
        v.assertion = j.value("assert", "");
        v.arguments = ParseArgumentsToMap(j.value("arguments", ""));
        v.duration = j.value("duration", 0);
        v.timeout = j.value("timeout", 0);
        v.force_timeout = j.value("forceTimeout", false);
        v.abort_on_fail = j.value("abortOnFail", false);
        v.label = j.value("label", "");
    }

    void from_json(const nlohmann::json& j, TimelineItem& v)
    {
        v.name = j.value("name", "");
        v.description = j.value("description", "");
        v.estimated_time = j.value("estimatedTime", "");
        v.sequence = j.value("sequence", std::vector<SequenceItem>{});
    }

    void from_json(const nlohmann::json& j, MetadataTimeline& v)
    {
        v.name = j.value("name", "");
        v.description = j.value("description", "");
        v.estimated_time = j.value("estimatedTime", "");
        v.supported_apps = j.value("supportedApps", std::vector<SupportedApps>{});
        v.format_version = j.value("formatVersion", 0);
    }

    void from_json(const nlohmann::json& j, AutomationTestTimeline& v)
    {
        v.metadata = j.value("metadata", MetadataTimeline{});
        v.timeline = j.value("timeline", std::vector<TimelineItem>{});
    }

#pragma endregion
}