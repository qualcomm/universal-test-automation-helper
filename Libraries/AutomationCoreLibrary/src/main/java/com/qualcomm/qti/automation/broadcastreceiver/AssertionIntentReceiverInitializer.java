/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

package com.qualcomm.qti.automation.broadcastreceiver;

import android.content.Context;

import androidx.startup.Initializer;

import java.util.Collections;
import java.util.List;

/**
 * AndroidX App Startup hook that registers AssertionIntentReceiver automatically at app launch,
 * so integrating apps do not need to instantiate it manually in their Application class.
 * @see AssertionIntentReceiver
 */
public class AssertionIntentReceiverInitializer implements Initializer<AssertionIntentReceiver> {

    /**
     * Instantiates and registers the assertion broadcast receiver for this app.
     * @param context    Application context supplied by the App Startup framework.
     * @return The newly registered receiver instance.
     */
    @Override
    public AssertionIntentReceiver create(Context context) {
        return new AssertionIntentReceiver(context);
    }

    /**
     * Declares startup dependencies for this initializer.
     * @return Empty list; this initializer has no dependencies on other initializers.
     */
    @Override
    public List<Class<? extends Initializer<?>>> dependencies() {
        return Collections.emptyList();
    }
}
