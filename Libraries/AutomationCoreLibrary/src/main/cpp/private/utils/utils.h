/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace qualcomm::automation_core_library::string_utils
{
    /**
     * Joins elements into a single string, inserting separator between each pair.
     * @param elements     Strings to join, in order.
     * @param separator    Text inserted between each pair of elements.
     * @return Concatenated string; empty string if elements is empty.
     */
    inline std::string Join(const std::vector<std::string>& elements, const std::string& separator)
    {
        std::string result;
        for (size_t i = 0; i < elements.size(); ++i)
        {
            if (i != 0)
            {
                result += separator;
            }
            result += elements[i];
        }
        return result;
    }

    /**
     * Gets the current local time formatted for the given locale.
     * @note Falls back to the "C" locale if culture is not installed on the host system.
     * @param culture    Locale name (e.g. "en_US") used to format the time string.
     * @return Locale-formatted current time string.
     */
    inline std::string GetCurrentTime(const std::string& culture = "en_US")
    {
        std::time_t now = std::time(nullptr);
        std::tm local_time = *std::localtime(&now);

        std::ostringstream oss;
        try
        {
            std::locale loc = std::locale(culture + ".UTF-8");
            oss.imbue(loc);
        }
        catch (const std::runtime_error&)
        {
            oss.imbue(std::locale("C"));
        }

        oss << std::put_time(&local_time, "%X");
        return oss.str();
    }

    /**
     * Gets the current local date formatted for the given locale.
     * @note Falls back to the "C" locale if culture is not installed on the host system.
     * @param culture    Locale name (e.g. "en_US") used to format the date string.
     * @return Locale-formatted current date string.
     */
    inline std::string GetCurrentDate(const std::string& culture = "en_US")
    {
        std::time_t now = std::time(nullptr);
        std::tm local_time = *std::localtime(&now);

        std::ostringstream oss;
        try
        {
            std::locale loc = std::locale(culture + ".UTF-8");
            oss.imbue(loc);
        }
        catch (const std::runtime_error&)
        {
            oss.imbue(std::locale("C"));
        }

        oss << std::put_time(&local_time, "%x");
        return oss.str();
    }

    /**
     * Formats a float with a fixed number of decimal digits.
     * @param source       Value to format.
     * @param precision    Number of digits to print after the decimal point. Must be >= 0.
     * @return String representation of source with exactly precision decimal digits.
     */
    inline std::string SetPrecision(float source, int precision)
    {
        std::ostringstream os;
        os << std::fixed << std::setprecision(precision) << source;
        return os.str();
    }
}