/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.timelineparamreceiver;

import android.app.Activity;
import android.content.Intent;

/**
 * Helper methods for reading string extras from the launching Activity's intent, used to accept
 * timeline parameters passed via the Android launch intent.
 */
public class IntentUtils {

    /**
     * Checks whether the activity's launch intent carries the given extra key.
     * @param activity    Activity whose launch intent is inspected.
     * @param key         Extra key to check for.
     * @return True if the launch intent exists and contains key, false otherwise.
     */
    public static boolean hasExtra(Activity activity, String key) {
        Intent intent = activity.getIntent();
        return intent != null && intent.hasExtra(key);
    }

    /**
     * Reads a string extra from the activity's launch intent.
     * @param activity    Activity whose launch intent is inspected.
     * @param key         Extra key to read.
     * @return The extra's string value, or null if the launch intent is missing or does not
     * contain key.
     */
    public static String getExtra(Activity activity, String key) {
        Intent intent = activity.getIntent();
        if (intent != null && intent.hasExtra(key)) {
            return intent.getStringExtra(key);
        }
        return null;
    }
}
