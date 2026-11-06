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

import org.json.JSONException;
import org.json.JSONObject;

/**
 * Listens for "package.automation.JSON" broadcasts carrying a single JSON payload and
 * dispatches it to either the priority-action or priority-assertion queue depending on whether
 * the payload has a "play" or "assert" key, avoiding the need for separate action/assert intents.
 */
public class JsonIntentReceiver extends BroadcastReceiver {
    static final String TAG = "BroadcastReceiver";
    static final String IntentKey = "JSON";

    /**
     * Registers this receiver for the package-scoped JSON action.
     * @param context    Context used to resolve the package name and register the receiver.
     */
    public JsonIntentReceiver(Context context) {
        IntentFilter filter = new IntentFilter(context.getPackageName());
        filter.addAction(context.getPackageName() + ".automation." + IntentKey);
        context.registerReceiver(this, filter, Context.RECEIVER_EXPORTED);
    }

    /**
     * Parses the "data" extra as JSON and forwards it as either a priority action or a priority
     * assertion, based on which key ("play" or "assert") is present.
     * @param context    Context the broadcast was received in.
     * @param intent     Broadcast intent containing the "data" extra with the JSON payload.
     */
    @Override
    public void onReceive(Context context, Intent intent) {
        if (!intent.hasExtra("data")) {
            Log.w(TAG, "[JsonIntentReceiver] Missing 'data', expected '-e data \"{ JsonData... }\"' in broadcast command. Skipping");
            return;
        }

        String data = intent.getStringExtra("data");
        JSONObject jsonObject;

        try {
            jsonObject = new JSONObject(data);

            String args = jsonObject.optString("arguments");
            int duration = jsonObject.optInt("duration", 0);
            int timeout = jsonObject.optInt("timeout", 0);
            boolean abortOnFail = jsonObject.optBoolean("abortOnFail");

            if (jsonObject.has("play")) {
                String name = jsonObject.getString("play");
                CoreAPI.EnqueuePriorityAction(name, args, timeout, abortOnFail);
            } else if (jsonObject.has("assert")) {
                String name = jsonObject.getString("assert");
                CoreAPI.EnqueuePriorityAssertion(name, args, duration, timeout, abortOnFail);
            } else {
                Log.w(TAG, "[JsonIntentReceiver] Missing 'play' or 'assert', expected '-e data \"{ \"play\":... }\"' or '-e data \"{ \"assert\":... }\"' in broadcast command. Skipping");
                return;
            }
        } catch (JSONException e) {
            Log.e(TAG, "[JsonIntentReceiver] JSONException, please verify JSON formatting: " + e.getMessage());
            return;
        }
    }
}
