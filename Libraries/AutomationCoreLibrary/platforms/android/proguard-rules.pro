# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear

-keepnames class * extends androidx.startup.Initializer
# These Proguard rules ensures that ComponentInitializers are are neither shrunk nor obfuscated,
# and are a part of the primary dex file. This is because they are discovered and instantiated
# during application startup.
-keep class * extends androidx.startup.Initializer {
    # Keep the public no-argument constructor while allowing other methods to be optimized.
    <init>();
}

# Keep only the two permission helper methods in CoreAPI that are called via reflection
# (Unity AndroidJavaClass / JNI FindClass). ProGuard cannot detect reflection-based references.
-keep class com.qualcomm.qti.automation.CoreAPI {
    public static boolean isManageExternalStoragePermissionGranted();
    public static boolean launchIntentManageExternalStoragePermission(android.content.Context);
}
