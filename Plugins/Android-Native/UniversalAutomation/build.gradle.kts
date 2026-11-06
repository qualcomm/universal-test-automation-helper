/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

plugins{
    alias(libs.plugins.android.library)
}

version = "0.3.2"

android {
    namespace = "com.qualcomm.qti.universalautomation"
    compileSdk = 36
    
    // Publish sources for better IDE support
    publishing {
        listOf("release", "debug").forEach { variant -> singleVariant(variant) {
                withSourcesJar()
                withJavadocJar()
            }
        }
    }
    ndkVersion = "25.1.8937393"
    
    defaultConfig {
        minSdk = 33
        ndk{
            abiFilters += listOf("arm64-v8a") // Only build for ARM64 v8a architecture.
        }
    }

    // Configure external native build with CMake
    externalNativeBuild {
        cmake {
            version = "3.25.1"
            path = file("src/main/cpp/CMakeLists.txt")
        }
    }
    
    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_21
        targetCompatibility = JavaVersion.VERSION_21
    }

    buildTypes {
        debug {
            isMinifyEnabled = false
        }
        release {
            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro")
        }
    }
    
    packagingOptions {
        // Exclude AutomationCoreLibrary .so files from being packaged
        // Users must include AutomationCoreLibrary.aar separately in their project
        jniLibs {
            excludes += setOf("**/libAutomationCoreLibrary.so")
        }
    }
}
