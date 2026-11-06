/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using Qualcomm.QTI.Automation;
using Qualcomm.QTI.Automation.CoreLibrary;
using UnityEngine;
using UnityEngine.InputSystem;

/// <summary>
/// Handles input actions for controlling the active automation timeline.
/// Attach this component to any GameObject in the scene alongside an InputActionAsset
/// that contains a "SampleTimelineController" action map with "PauseResume" and "Cancel" actions.
///
/// PauseResume: Press interaction with Trigger Behavior = Release Only — fires on finger release.
/// Cancel:      Hold interaction with Hold Time = 1.5s — fires after a sustained press.
/// </summary>
public class TimelineInputController : MonoBehaviour
{
    [Tooltip("Input action asset containing the SampleTimelineController actions.")]
    [SerializeField] private InputActionAsset _inputActions;

    private InputAction _pauseResumeAction;
    private InputAction _cancelAction;
    private bool _longPressConsumed;

    private void Start()
    {
        if (_inputActions == null)
        {
            Debug.LogWarning("[TimelineInputController] No InputActionAsset assigned.");
            return;
        }

        _pauseResumeAction = _inputActions.FindAction("SampleTimelineController/PauseResume");
        _cancelAction      = _inputActions.FindAction("SampleTimelineController/Cancel");

        if (_pauseResumeAction != null)
        {
            _pauseResumeAction.performed += OnPauseResume;
            _pauseResumeAction.Enable();
        }
        else
        {
            Debug.LogWarning("[TimelineInputController] Action 'SampleTimelineController/PauseResume' not found in asset.");
        }

        if (_cancelAction != null)
        {
            _cancelAction.performed += OnCancel;
            _cancelAction.Enable();
        }
        else
        {
            Debug.LogWarning("[TimelineInputController] Action 'SampleTimelineController/Cancel' not found in asset.");
        }
    }

    private void OnPauseResume(InputAction.CallbackContext ctx)
    {
        if (_longPressConsumed)
        {
            _longPressConsumed = false;
            return;
        }

        if (!AutomationManager.HasInstance) return;

        switch (AutomationManager.Instance.GetTimelineStatus().State)
        {
            case TimelineState.Running:
                Debug.Log("[TimelineInputController] Tap detected — pausing timeline.");
                AutomationManager.Instance.PauseTimeline();
                break;
            case TimelineState.Paused:
                Debug.Log("[TimelineInputController] Tap detected — resuming timeline.");
                AutomationManager.Instance.ResumeTimeline();
                break;
            case TimelineState.Idle:
                Debug.Log("[TimelineInputController] Tap detected — no active timeline.");
                break;
        }
    }

    private void OnCancel(InputAction.CallbackContext ctx)
    {
        _longPressConsumed = true;
        if (!AutomationManager.HasInstance) return;
        Debug.Log("[TimelineInputController] Long press detected — cancelling timeline.");
        AutomationManager.Instance.CancelTimeline();
    }

    private void OnDestroy()
    {
        if (_pauseResumeAction != null)
        {
            _pauseResumeAction.performed -= OnPauseResume;
            _pauseResumeAction.Disable();
        }

        if (_cancelAction != null)
        {
            _cancelAction.performed -= OnCancel;
            _cancelAction.Disable();
        }
    }
}
