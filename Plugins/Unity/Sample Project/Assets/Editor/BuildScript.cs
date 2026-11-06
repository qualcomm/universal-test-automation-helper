/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using System.Linq;
using UnityEditor;
using UnityEngine;

/// <summary>
/// CLI build script for the Universal Automation Unity sample project.
/// Invoked by the Gradle packageSample task via:
///   Unity -batchmode -quit -executeMethod BuildScript.BuildAndroid -outputPath &lt;path&gt;
/// </summary>
public static class BuildScript
{
    /// <summary>
    /// Builds the project for Android. Output path is read from the -outputPath command-line argument.
    /// </summary>
    public static void BuildAndroid()
    {
        string outputPath = GetArg("-outputPath");
        if (string.IsNullOrEmpty(outputPath))
        {
            outputPath = "output/sample/UniversalAutomationSample.apk";
            Debug.LogWarning($"[BuildScript] -outputPath not specified, using default: {outputPath}");
        }

        string[] scenes = EditorBuildSettings.scenes
            .Where(s => s.enabled)
            .Select(s => s.path)
            .ToArray();

        // Fallback: if Build Settings has no scenes configured, use the known sample scene.
        if (scenes.Length == 0)
        {
            const string sampleScene = "Assets/Samples/Universal Automation Tools/Simple Automation/Scenes/AutomationSample.unity";
            Debug.LogWarning($"[BuildScript] No scenes in Build Settings — using fallback: {sampleScene}");
            scenes = new[] { sampleScene };
        }

        BuildPlayerOptions options = new BuildPlayerOptions
        {
            scenes = scenes,
            locationPathName = outputPath,
            target = BuildTarget.Android,
            options = BuildOptions.None
        };

        var report = BuildPipeline.BuildPlayer(options);
        if (report.summary.result != UnityEditor.Build.Reporting.BuildResult.Succeeded)
        {
            Debug.LogError($"[BuildScript] Build failed: {report.summary.result}");
            EditorApplication.Exit(1);
        }
    }

    private static string GetArg(string name)
    {
        string[] args = Environment.GetCommandLineArgs();
        for (int i = 0; i < args.Length - 1; i++)
        {
            if (args[i] == name)
                return args[i + 1];
        }
        return null;
    }
}
