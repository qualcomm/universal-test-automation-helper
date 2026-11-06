/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Linq;
using Qualcomm.QTI.Automation;
using Qualcomm.QTI.Automation.CoreLibrary;
using UnityEngine;

public class ExampleTestController : TestController
{
    private bool _appInitialized = false;

    protected override void Start()
    {
        if (AutomationManager.HasInstance &&
            !AutomationManager.Instance.IsManageExternalStoragePermissionGranted())
        {
            AutomationManager.Instance.LaunchIntentManageExternalStoragePermission();
            return;
        }
        InitializeApp();
    }

    private void OnApplicationFocus(bool hasFocus)
    {
        /* Re-check permission when returning from the system settings screen. */
        if (hasFocus && !_appInitialized && AutomationManager.HasInstance &&
            AutomationManager.Instance.IsManageExternalStoragePermissionGranted())
        {
            InitializeApp();
        }
    }

    private void InitializeApp()
    {
        if (_appInitialized) return;
        _appInitialized = true;
        base.Start();
        if (AutomationManager.HasInstance)
        {
            LogAvailableTimelines();
            AutomationManager.Instance.LifecycleCallbacks.StartedTimeline.AddListener(OnStartedTimeline);
        }
    }

    private void LogAvailableTimelines()
    {
        TimelineInfo[] timelines = AutomationManager.Instance.GetAvailableTimelines();
        if (timelines.Length == 0)
        {
            Debug.Log("[ExampleTestController] No timelines found in the timeline repository.");
            return;
        }

        Debug.Log($"[ExampleTestController] Available timelines ({timelines.Length}):");
        foreach (TimelineInfo timeline in timelines)
        {
            Debug.Log($"[ExampleTestController]   - FileName: {timeline.FileName} | Name: {timeline.Name} | Description: {timeline.Description} | EstimatedTime: {timeline.EstimatedTime}");
        }
    }

    private void OnDestroy()
    {
        if (AutomationManager.HasInstance)
        {
            AutomationManager.Instance.LifecycleCallbacks.StartedTimeline.RemoveListener(OnStartedTimeline);
        }
    }

    private void OnStartedTimeline(string timelineName)
    {
        OutputInfo outputInfo = AutomationManager.Instance.GetCurrentOutputInfo();
        Debug.Log($"[ExampleTestController] Output info - ValidOutputPath: {outputInfo.ValidOutputPath} | OutputPath: {outputInfo.OutputPath}");
    }

    protected override void RegisterHooks()
    {
        RegisterAction("setRotationEnabled", OnSetRotationEnabled);
        RegisterAction("setRotationSpeed", OnSetRotationSpeed);
        RegisterAssertion("isRotating", IsRotating);
    }

    private ActionResult OnSetRotationEnabled(HookData data)
    {
        ActionResult result = new();

        if (!string.IsNullOrEmpty(data.Label))
            Debug.Log($"[ExampleTestController] OnSetRotationEnabled — Label: {data.Label}");

        if (!data.Arguments.TryGetValue("rotationEnabled", out string valueStr) || !bool.TryParse(valueStr, out var enable))
        {
            result.ExecutionResultType = ExecutionResultType.FailureParseArguments;
            result.Comment = "Failed to parse '--rotationEnabled' argument.";
            Debug.LogWarning(result.Comment);
            return result;
        }
        
        Rotate rotator = FindObjectsByType<Rotate>(FindObjectsInactive.Include, FindObjectsSortMode.None)?.First();
        if (rotator == null)
        {
            result.ExecutionResultType = ExecutionResultType.FailureConditionsNotMet;
            result.Comment = "Failed to find Rotate component in the scene.";
            return result;
        }
        
        rotator.enabled = enable;

        result.ExecutionResultType = ExecutionResultType.Executed;
        return result;
    }

    private ActionResult OnSetRotationSpeed(HookData data)
    {
        ActionResult result = new();

        if (!string.IsNullOrEmpty(data.Label))
            Debug.Log($"[ExampleTestController] OnSetRotationSpeed — Label: {data.Label}");

        if (!data.Arguments.TryGetValue("speed", out string valueStr) || !float.TryParse(valueStr, out var speed))
        {
            result.ExecutionResultType = ExecutionResultType.FailureParseArguments;
            result.Comment = "Failed to parse '--speed' argument.";
            Debug.LogWarning(result.Comment);
            return result;
        }

        if (data.Arguments.TryGetValue("comment", out string comment))
            Debug.Log($"[ExampleTestController] setRotationSpeed comment: {comment}");
        
        Rotate rotator = FindObjectsByType<Rotate>(FindObjectsInactive.Include, FindObjectsSortMode.None)?.First();
        if (rotator == null)
        {
            result.ExecutionResultType = ExecutionResultType.FailureConditionsNotMet;
            result.Comment = "Failed to find Rotate component in the scene.";
            return result;
        }

        rotator.RotationSpeed = speed;

        result.ExecutionResultType = ExecutionResultType.Executed;
        return result;
    }

    private AssertionResult IsRotating(HookData data)
    {
        AssertionResult result = new();

        if (!string.IsNullOrEmpty(data.Label))
            Debug.Log($"[ExampleTestController] IsRotating — Label: {data.Label}");

        if (!data.Arguments.TryGetValue("rotationEnabled", out string valueStr) || !bool.TryParse(valueStr, out var shouldBeEnabled))
        {
            result.ExecutionResultType = ExecutionResultType.FailureParseArguments;
            result.Comment = "Failed to parse '--rotationEnabled' argument.";
            Debug.LogWarning(result.Comment);
            return result;
        }
        
        Rotate rotator = FindObjectsByType<Rotate>(FindObjectsInactive.Include, FindObjectsSortMode.None)?.First();
        if (rotator == null)
        {
            result.ExecutionResultType = ExecutionResultType.FailureConditionsNotMet;
            result.AssertionResultType = AssertionResultType.Failed;
            result.Comment = "Failed to find Rotate component in the scene.";
            return result;
        }

        bool success = rotator.enabled == shouldBeEnabled;
        
        result.AssertionResultType = success ? AssertionResultType.Passed : AssertionResultType.Failed;
        result.ExecutionResultType = ExecutionResultType.Executed;
        return result;
    }
}
