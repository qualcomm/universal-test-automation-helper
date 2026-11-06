/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#include <cstring>

/**
 * Copies a Godot String into a fixed-size char array with null-termination.
 * The destination is always null-terminated even if the source is truncated.
 * @param destination_char_array    Destination char array (must be a fixed-size array, not a pointer).
 * @param source_string             Source Godot String to copy from.
 */
#define UA_GD_STRING_TO_CHAR_ARRAY(destination_char_array, source_string) \
    std::strncpy((destination_char_array), (source_string).utf8().get_data(), sizeof(destination_char_array) - 1); \
    (destination_char_array)[sizeof(destination_char_array) - 1] = '\0';

/**
 * Returns a transient const char* pointer to the UTF-8 data of a Godot String.
 * @note The returned pointer is only valid for the lifetime of the temporary utf8() object.
 *       Use only as a direct function argument, never store the result.
 * @param source_string    Source Godot String.
 * @return Transient const char* pointer to the UTF-8 encoded string data.
 */
#define UA_GD_STRING_TO_CHAR_POINTER(source_string) \
    ((source_string).utf8().get_data())

/**
 * Constructs a Godot String from a null-terminated char array or pointer.
 * @param source_char_pointer    Source null-terminated C string.
 * @return Godot String constructed from the C string.
 */
#define UA_CHAR_ARRAY_TO_GD_STRING(source_char_pointer) \
    String(source_char_pointer)
