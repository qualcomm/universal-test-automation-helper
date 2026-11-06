/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.broadcastreceiver;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.util.Log;

import com.qualcomm.qti.automation.CoreAPI;

/**
 * Listens for "package.automation.ASSERT" broadcasts and forwards them to the native
 * priority-assertion queue, allowing assertions to be triggered externally (e.g. via adb).
 */
public class AssertionIntentReceiver extends BroadcastReceiver {
    static final String TAG = "BroadcastReceiver";
    static final String IntentKey = "ASSERT";

    /**
     * Registers this receiver for the package-scoped ASSERT action.
     * @param context    Context used to resolve the package name and register the receiver.
     */
    public AssertionIntentReceiver(Context context) {
        IntentFilter filter = new IntentFilter(context.getPackageName());
        filter.addAction(context.getPackageName() + ".automation." + IntentKey);
        context.registerReceiver(this, filter, Context.RECEIVER_EXPORTED);
    }

    /**
     * Extracts the assertion name/args/duration/timeout/abortOnFail extras from the broadcast
     * intent and forwards them to the native priority-assertion queue.
     * @param context    Context the broadcast was received in.
     * @param intent     Broadcast intent containing the "name", "args", "duration", "timeout", and
     * "abortOnFail" extras.
     */
    @Override
    public void onReceive(Context context, Intent intent) {
        if (!intent.hasExtra("name")) {
            Log.w(TAG, "[AssertionIntentReceiver] Missing 'name', expected '-e name ASSERTION_NAME' in broadcast command. Skipping");
            return;
        }
        String name = intent.getStringExtra("name");
        if (name == null) {
            name = "";
        }
        String args = intent.getStringExtra("args");
        if (args == null) {
            args = "";
        }
        int duration = intent.getIntExtra("duration", 0);
        int timeout = intent.getIntExtra("timeout", 0);
        boolean abortOnFail = intent.hasExtra("abortOnFail");

        CoreAPI.EnqueuePriorityAssertion(name, args, duration, timeout, abortOnFail);
    }
}
