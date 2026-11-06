/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#pragma once

#if LOGGING_ENABLED
#if defined(__ANDROID__)
#include "automation_core_library.h"
#include "settings/settings.h"
#include <android/log.h>
#define MODULE_NAME "ACL_Android"

#define LOGV(...)                                                                             \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= \
        ACL_LOG_VERBOSE)                                                                      \
    {                                                                                         \
        __android_log_print(ANDROID_LOG_VERBOSE, MODULE_NAME, __VA_ARGS__);                   \
    }
#define LOGD(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_DEBUG) \
    {                                                                                                        \
        __android_log_print(ANDROID_LOG_DEBUG, MODULE_NAME, __VA_ARGS__);                                    \
    }
#define LOGI(...)                                                                                           \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_INFO) \
    {                                                                                                       \
        __android_log_print(ANDROID_LOG_INFO, MODULE_NAME, __VA_ARGS__);                                    \
    }
#define LOGW(...)                                                                             \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= \
        ACL_LOG_WARNING)                                                                      \
    {                                                                                         \
        __android_log_print(ANDROID_LOG_WARN, MODULE_NAME, __VA_ARGS__);                      \
    }
#define LOGE(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_ERROR) \
    {                                                                                                        \
        __android_log_print(ANDROID_LOG_ERROR, MODULE_NAME, __VA_ARGS__);                                    \
    }
#define LOGF(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_FATAL) \
    {                                                                                                        \
        __android_log_print(ANDROID_LOG_FATAL, MODULE_NAME, __VA_ARGS__);                                    \
    }

#define ASSERT(cond, ...)                                      \
    if (!(cond))                                               \
    {                                                          \
        __android_log_assert(#cond, MODULE_NAME, __VA_ARGS__); \
    }

#elif defined(_WIN32)
#include "automation_core_library.h"
#include "settings/settings.h"
#include <stdio.h>
#define MODULE_NAME "ACL_Windows"

#define LOGV(...)                                                                             \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= \
        ACL_LOG_VERBOSE)                                                                      \
    {                                                                                         \
        printf("VERBOSE: " MODULE_NAME ": " __VA_ARGS__);                                     \
        printf("\n");                                                                         \
        fflush(stdout);                                                                       \
    }

#define LOGD(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_DEBUG) \
    {                                                                                                        \
        printf("DEBUG: " MODULE_NAME ": " __VA_ARGS__);                                                      \
        printf("\n");                                                                                        \
        fflush(stdout);                                                                                      \
    }

#define LOGI(...)                                                                                           \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_INFO) \
    {                                                                                                       \
        printf("INFO: " MODULE_NAME ": " __VA_ARGS__);                                                      \
        printf("\n");                                                                                       \
        fflush(stdout);                                                                                     \
    }

#define LOGW(...)                                                                             \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= \
        ACL_LOG_WARNING)                                                                      \
    {                                                                                         \
        printf("WARN: " MODULE_NAME ": " __VA_ARGS__);                                        \
        printf("\n");                                                                         \
        fflush(stdout);                                                                       \
    }

#define LOGE(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_ERROR) \
    {                                                                                                        \
        printf("ERROR: " MODULE_NAME ": " __VA_ARGS__);                                                      \
        printf("\n");                                                                                        \
        fflush(stdout);                                                                                      \
    }

#define LOGF(...)                                                                                            \
    if (qualcomm::automation_core_library::Settings::GetInstance().min_log_verbosity_level <= ACL_LOG_FATAL) \
    {                                                                                                        \
        printf("FATAL: " MODULE_NAME ": " __VA_ARGS__);                                                      \
        printf("\n");                                                                                        \
        fflush(stdout);                                                                                      \
    }

#define ASSERT(cond, ...)                                \
    if (!(cond))                                         \
    {                                                    \
        printf("ASSERT: " MODULE_NAME ": " __VA_ARGS__); \
        printf("\n");                                    \
        fflush(stdout);                                  \
        assert(cond);                                    \
    }

#else

#define MODULE_NAME "ACL_Undefined"
#define LOGV(...)
#define LOGD(...)
#define LOGI(...)
#define LOGW(...)
#define LOGE(...)
#define LOGF(...)
#define ASSERT(cond, ...)

#endif
#else

#define MODULE_NAME
#define LOGV(...)
#define LOGD(...)
#define LOGI(...)
#define LOGW(...)
#define LOGE(...)
#define LOGF(...)
#define ASSERT(cond, ...)

#endif
