/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.timelineparamreceiver;

import android.app.Activity;
import android.app.Application;
import android.content.Context;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;

import androidx.startup.Initializer;

import com.qualcomm.qti.automation.CoreAPI;

import java.util.Collections;
import java.util.List;

/**
 * AndroidX App Startup hook that watches every Activity for a "timeline" launch intent extra and
 * forwards it to the native AutoStartTimeline call, letting a timeline be launched directly from
 * the OS activity-start intent.
 */
public class TimelineParamInitializer implements Initializer<Void> {

    /**
     * Registers an activity lifecycle callback that checks each started activity for a "timeline"
     * launch extra.
     * @param context    Application context supplied by the App Startup framework; only Application
     * instances are handled.
     * @return Always null; this initializer has no product to expose.
     */
    @Override
    public Void create(Context context) {
        if (context instanceof Application) {
            Application app = (Application) context;

            app.registerActivityLifecycleCallbacks(new Application.ActivityLifecycleCallbacks() {
                /**
                 * Reads the "timeline" extra from the started activity's launch intent, if present,
                 * and forwards it to the native automation core to start playback.
                 * @param activity    Activity that has just started.
                 */
                @Override
                public void onActivityStarted(Activity activity) {
                    if (activity == null) {
                        return;
                    }
                    Intent intent = activity.getIntent();
                    if (intent != null && IntentUtils.hasExtra(activity, "timeline")) {
                        String timeline = IntentUtils.getExtra(activity, "timeline");
                        if (timeline == null) {
                            Log.w("TimelineParamInitializer", "[TimelineParamInitializer::onActivityCreated] Timeline extra is null.");
                            return;
                        }
                        String activityName = activity.getClass().getSimpleName();
                        Log.d("TimelineParamInitializer", "[TimelineParamInitializer::onActivityCreated] Activity: " + activityName + " | timeline received: " + timeline);
                        CoreAPI.AutoStartTimeline(timeline);
                    }
                }

                @Override
                public void onActivityCreated(Activity activity, Bundle savedInstanceState) { }

                @Override
                public void onActivityResumed(Activity activity) { }

                @Override
                public void onActivityPaused(Activity activity) { }

                @Override
                public void onActivityStopped(Activity activity) { }

                @Override
                public void onActivitySaveInstanceState(Activity activity, Bundle outState) { }

                @Override
                public void onActivityDestroyed(Activity activity) { }
            });
        }

        return null;
    }

    @Override
    public List<Class<? extends Initializer<?>>> dependencies() {
        return Collections.emptyList();
    }
}
