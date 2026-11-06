/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include "automation_core_library.h"
#include "log.h"
#include <cstring>
#include <map>
#include <string>
#include <vector>

#define ACL_CHAR_ARRAY_TO_STRING(arr) std::string(arr, strnlen(arr, sizeof(arr)))

#define ACL_STRING_TO_CHAR_ARRAY(str, arr) \
    std::memset(arr, 0, sizeof(arr));      \
    (str).copy(arr, sizeof(arr) - 1);      \
    (arr)[std::min((str).size(), sizeof(arr) - 1)] = '\0';

namespace qualcomm::automation_core_library
{

    /**
     * Splits a string by a delimiter using last/next index tracking.
     * Supports multi-character delimiters. Returns all segments including empty ones.
     * @param str         String to split.
     * @param delimiter   Delimiter to split by.
     * @return Vector of segments.
     */
    inline std::vector<std::string> Split(const std::string& str, const std::string& delimiter)
    {
        std::vector<std::string> tokens;
        size_t last = 0;
        size_t next = 0;
        while ((next = str.find(delimiter, last)) != std::string::npos)
        {
            tokens.push_back(str.substr(last, next - last));
            last = next + delimiter.length();
        }
        tokens.push_back(str.substr(last));
        return tokens;
    }

    /**
     * Trims leading and trailing whitespace from a string.
     * @param str    String to trim.
     * @return Trimmed string.
     */
    inline std::string Trim(const std::string& str)
    {
        const size_t start = str.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) { return ""; }
        const size_t end = str.find_last_not_of(" \t\r\n");
        return str.substr(start, end - start + 1);
    }

    /**
     * Parses a "--key value" argument string into a key-value map.
     * @param str    Raw argument string from the timeline definition (e.g. "--key1 val1 --key2 val2").
     * @return Map of argument key-value pairs.
     */
    inline std::map<std::string, std::string> ParseArgumentsToMap(const std::string& str)
    {
        std::map<std::string, std::string> parsed_args;

        /* Split by "--" to isolate each key-value token. */
        std::vector<std::string> raw_tokens = Split(str, "--");

        /* Legacy format: first raw token is non-empty, meaning the string had no "--" prefix. */
        if (!raw_tokens.empty() && !raw_tokens[0].empty())
        {
            LOGW("[ParseArgumentsToMap] Deprecated argument format: '%s'. Use '--key value' format instead.",
                 str.c_str());
            parsed_args["default"] = str;
            return parsed_args;
        }

        /* Each token is "key value" — split on the first space to extract key and value. */
        for (const std::string& raw_token : raw_tokens)
        {
            if (raw_token.empty())
            {
                continue;
            }
            size_t space_pos = raw_token.find(' ');
            parsed_args[Trim(raw_token.substr(0, space_pos))] = Trim(raw_token.substr(space_pos + 1, std::string::npos));
        }

        return parsed_args;
    }

    /**
     * Serializes a key-value map into a "--key value" argument string.
     * @param args    Map of argument key-value pairs.
     * @return Serialized argument string (e.g. "--key1 val1 --key2 val2").
     */
    inline std::string MapToArgumentsString(const std::map<std::string, std::string>& args)
    {
        std::string result;
        for (const auto& pair_arg : args)
        {
            if (!result.empty())
            {
                result += " ";
            }
            result += "--" + pair_arg.first + " " + pair_arg.second;
        }
        return result;
    }

    /**
     * Converts a key-value map into an ACL_Arguments struct using ACL_STRING_TO_CHAR_ARRAY.
     * Writes directly into the provided output struct to avoid a large stack allocation.
     * @param parsed_args    Map of argument key-value pairs.
     * @param out_args       Output struct to populate.
     */
    inline void MapToACLArguments(const std::map<std::string, std::string>& parsed_args, ACL_Arguments& out_args)
    {
        out_args = {};
        for (const auto& pair_arg : parsed_args)
        {
            if (out_args.number_of_arguments >= ACL_MAX_ARGUMENTS_SIZE)
            {
                break;
            }
            int index = out_args.number_of_arguments;
            ACL_STRING_TO_CHAR_ARRAY(pair_arg.first, out_args.arguments[index].key);
            ACL_STRING_TO_CHAR_ARRAY(pair_arg.second, out_args.arguments[index].value);
            out_args.number_of_arguments++;
        }
    }

}
