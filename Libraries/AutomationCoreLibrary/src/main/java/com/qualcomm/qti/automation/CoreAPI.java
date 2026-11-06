/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation;

import android.content.Context;
import android.content.Intent;
import android.os.Build;
import android.os.Environment;
import android.provider.Settings;

public final class CoreAPI {

    /**
     * Returns true if the MANAGE_EXTERNAL_STORAGE permission is granted.
     * @note On devices below Android R (API 30) this always returns true.
     * @return True if the permission is granted (or not required), false otherwise.
     */
    public static boolean isManageExternalStoragePermissionGranted() {
        return Build.VERSION.SDK_INT < Build.VERSION_CODES.R || Environment.isExternalStorageManager();
    }

    /**
     * Launches the system settings screen to let the user grant MANAGE_EXTERNAL_STORAGE.
     * @param context    Context used to resolve the package name and launch the intent.
     * @return True if the intent was launched, false if the permission is already granted.
     */
    public static boolean launchIntentManageExternalStoragePermission(Context context) {
        if (isManageExternalStoragePermissionGranted()) {
            return false;
        }
        Intent intent = new Intent(
            Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
            android.net.Uri.parse("package:" + context.getPackageName())
        );
        context.startActivity(intent);
        return true;
    }

    /**
     * Manually enqueue a new high priority action.
     * This queue will run immediately after the current step ends.
     * @param name          Action to play.
     * @param args          Action arguments.
     * @param timeout       Action timeout.
     * @param abortOnFail   Indicates if the action should abort on failure.
     */
    public static native void EnqueuePriorityAction(String name, String args, int timeout, boolean abortOnFail);

    /**
     * Manually enqueue a new high priority assert.
     * This queue will run immediately after the current step ends.
     * @param name          Assert to check.
     * @param args          Assert arguments.
     * @param duration      Assert duration.
     * @param timeout       Assert timeout.
     * @param abortOnFail   Indicates if the assert should abort on failure.
     */
    public static native void EnqueuePriorityAssertion(String name, String args, int duration, int timeout, boolean abortOnFail);


    /**
     * Auto start timeline from commandline arg "timeline".
     * @param timelineFilename    Filename of the timeline JSON file, including extension, relative to the configured timeline repository folder.
     */
    public static native void AutoStartTimeline(String timelineFilename);

    static {
        System.loadLibrary("AutomationCoreLibrary");
    }
}
