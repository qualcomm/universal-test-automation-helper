/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

namespace Qualcomm.QTI.Automation.CoreLibrary
{
    /// <summary>
    /// Enum for defining verbosity levels for logging.
    /// </summary>
    public enum LogVerbosityType
    {
        /// <summary>
        /// Most detailed logging level, useful for deep debugging.
        /// </summary>
        Verbose = 0,
        
        /// <summary>
        /// Debug-level messages for development diagnostics.
        /// </summary>
        Debug = 1,

        /// <summary>
        /// Informational messages about normal application operation.
        /// </summary>
        Info = 2,

        /// <summary>
        /// Warnings about potential issues that do not interrupt execution.
        /// </summary>
        Warning = 3,

        /// <summary>
        /// Errors that occurred but allow the application to continue.
        /// </summary>
        Error = 4,

        /// <summary>
        /// Critical errors that cause immediate termination.
        /// </summary>
        Fatal = 5
    }
}