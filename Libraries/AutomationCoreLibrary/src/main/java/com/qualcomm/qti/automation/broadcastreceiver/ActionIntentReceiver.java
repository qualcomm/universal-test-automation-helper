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
 * Listens for "package.automation.PLAY" broadcasts and forwards them to the native
 * priority-action queue, allowing actions to be triggered externally (e.g. via adb).
 */
public class ActionIntentReceiver extends BroadcastReceiver {
    static final String TAG = "BroadcastReceiver";
    static final String IntentKey = "PLAY";

    /**
     * Registers this receiver for the package-scoped PLAY action.
     * @param context    Context used to resolve the package name and register the receiver.
     */
    public ActionIntentReceiver(Context context) {
        IntentFilter filter = new IntentFilter(context.getPackageName());
        filter.addAction(context.getPackageName() + ".automation." + IntentKey);
        context.registerReceiver(this, filter, Context.RECEIVER_EXPORTED);
    }

    /**
     * Extracts the action name/args/timeout/abortOnFail extras from the broadcast intent and
     * forwards them to the native priority-action queue.
     * @param context    Context the broadcast was received in.
     * @param intent     Broadcast intent containing the "name", "args", "timeout", and "abortOnFail" extras.
     */
    @Override
    public void onReceive(Context context, Intent intent) {
        if (!intent.hasExtra("name")) {
            Log.w(TAG, "[ActionIntentReceiver] Missing 'name', expected '-e name ACTION_NAME' in broadcast command. Skipping");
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
        int timeout = intent.getIntExtra("timeout", 0);
        boolean abortOnFail = intent.hasExtra("abortOnFail");

        CoreAPI.EnqueuePriorityAction(name, args, timeout, abortOnFail);
    }
}
