/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Collections.Generic;

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Hook data passed to action and assertion handlers.
    /// Contains the hook key and the arguments as a key-value dictionary.
    /// </summary>
    public readonly struct HookData
    {
        /// <summary>
        /// The key identifying the hook by controller and type.
        /// </summary>
        public readonly HookKey HookKey;

        /// <summary>
        /// Arguments as a dictionary of key-value pairs.
        /// </summary>
        public readonly IReadOnlyDictionary<string, string> Arguments;

        /// <summary>
        /// Optional user-defined label from the timeline JSON sequence item.
        /// </summary>
        public readonly string Label;

        internal HookData(NativeHookData nativeHookData)
        {
            HookKey = nativeHookData.HookKey;
            Label = nativeHookData.Label ?? string.Empty;

            var dict = new Dictionary<string, string>(nativeHookData.HookArguments.NumberOfArguments);
            for (int i = 0; i < nativeHookData.HookArguments.NumberOfArguments; i++)
            {
                NativeArgument arg = nativeHookData.HookArguments.Arguments[i];
                dict[arg.Key] = arg.Value;
            }
            Arguments = dict;
        }
    }
}
