/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#define FStringToCharArray(DestCharArray, SrcFString) \
strncpy(DestCharArray,  StringCast<ANSICHAR>(*SrcFString).Get(), sizeof(DestCharArray) - 1);\
DestCharArray[sizeof(DestCharArray) - 1] = '\0';

#define FStringToCharPointer(SrcFString) \
StringCast<ANSICHAR>(*SrcFString).Get()

#define CharArrayToFString(SrcCharArray) \
FString(StringCast<TCHAR>(SrcCharArray).Get())