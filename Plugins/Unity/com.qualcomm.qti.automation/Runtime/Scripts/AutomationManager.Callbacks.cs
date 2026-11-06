/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using AOT;
using Qualcomm.QTI.Automation.CoreLibrary;
using UnityEngine;
using UnityEngine.Events;

namespace Qualcomm.QTI.Automation
{
    public partial class AutomationManager
    {
        /// <summary>
        /// Configurable callbacks during the automation lifecycle.
        /// </summary>
        [Serializable]
        public class LifecycleCallbacksGroup
        {
            /// <summary>
            /// Called before a new timeline starts playing.
            /// </summary>
            /// <typeparam name="string">Timeline name</typeparam>
            [Tooltip("Called before a new timeline starts playing.")]
            public UnityEvent<string> StartedTimeline;
        
            /// <summary>
            /// Called after the current timeline has finished playing.
            /// </summary>
            /// <typeparam name="string">Timeline name</typeparam>
            /// <typeparam name="TimelineFinishedData">Data describing the reason and comment for the timeline finish.</typeparam>
            [Tooltip("Called after the current timeline has finished playing.")]
            public UnityEvent<string, TimelineFinishedData> FinishedTimeline;
        
            /// <summary>
            /// Called before a new sequence starts playing.
            /// </summary>
            /// <typeparam name="string">Sequence name</typeparam>
            [Tooltip("Called before a new sequence starts playing.")]
            public UnityEvent<string> StartedSequence;
        
            /// <summary>
            /// Called after the current sequence has finished playing.
            /// </summary>
            /// <typeparam name="string">Sequence name</typeparam>
            [Tooltip("Called after the current sequence has finished playing.")]
            public UnityEvent<string> FinishedSequence;

            /// <summary>
            /// Called after a test step (action, assertion, or delay) has finished execution.
            /// </summary>
            /// <typeparam name="TestStepFinishedData">Data describing the finished test step.</typeparam>
            [Tooltip("Called after a test step (action, assertion, or delay) has finished execution.")]
            public UnityEvent<TestStepFinishedData> TestStepFinished;
        }
        
        [Tooltip("Configurable callbacks during the automation lifecycle.")]
        public LifecycleCallbacksGroup LifecycleCallbacks;
        
        [MonoPInvokeCallback(typeof(Delegates.StartedTimelineDelegate))]
        private static void OnStartedTimeline(string timelineName)
        {
            if (!HasInstance)
            {
                Debug.LogWarning("[AutomationManager] Failed to invoke UnityEvent StartedTimeline: AutomationManager not found.");
                return;
            }
            
            try
            {
                Instance.LifecycleCallbacks.StartedTimeline.Invoke(timelineName);
            }
            catch (Exception e)
            {
                Debug.LogError($"[AutomationManager] Unhandled exception in user code: \n{e.Message}\n{e.StackTrace}");
            }
        }
        
        [MonoPInvokeCallback(typeof(Delegates.FinishedTimelineDelegate))]
        private static void OnFinishedTimeline(string timelineName, TimelineFinishedData data)
        {
            if (!HasInstance)
            {
                Debug.LogWarning("[AutomationManager] Failed to invoke UnityEvent FinishedTimeline: AutomationManager not found.");
                return;
            }
            
            try
            {
                Instance.LifecycleCallbacks.FinishedTimeline.Invoke(timelineName, data);
            }
            catch (Exception e)
            {
                Debug.LogError($"[AutomationManager] Unhandled exception in user code: \n{e.Message}\n{e.StackTrace}");
            }

            if (Instance.ExitWhenFinished)
            {
                if (data.FinishedReason == TimelineFinishedReason.Success)
                {
                    Application.Quit();
                }
                else
                {
                    Application.Quit(-1);
                }
            }
        }
        
        [MonoPInvokeCallback(typeof(Delegates.StartedSequenceDelegate))]
        private static void OnStartedSequence(string sequenceName)
        {
            if (!HasInstance)
            {
                Debug.LogWarning("[AutomationManager] Failed to invoke UnityEvent StartedSequence: AutomationManager not found.");
                return;
            }

            try
            {
                Instance.LifecycleCallbacks.StartedSequence.Invoke(sequenceName);
            }
            catch (Exception e)
            {
                Debug.LogError($"[AutomationManager] Unhandled exception in user code: \n{e.Message}\n{e.StackTrace}");
            }
        }
        
        [MonoPInvokeCallback(typeof(Delegates.FinishedSequenceDelegate))]
        private static void OnFinishedSequence(string sequenceName)
        {
            if (!HasInstance)
            {
                Debug.LogWarning("[AutomationManager] Failed to invoke UnityEvent FinishedSequence: AutomationManager not found.");
                return;
            }

            try
            {
                Instance.LifecycleCallbacks.FinishedSequence.Invoke(sequenceName);
            }
            catch (Exception e)
            {
                Debug.LogError($"[AutomationManager] Unhandled exception in user code: \n{e.Message}\n{e.StackTrace}");
            }
        }

        [MonoPInvokeCallback(typeof(Delegates.TestStepFinishedDelegate))]
        private static void OnTestStepFinished(TestStepFinishedData data)
        {
            if (!HasInstance)
            {
                Debug.LogWarning("[AutomationManager] Failed to invoke UnityEvent TestStepFinished: AutomationManager not found.");
                return;
            }

            try
            {
                Instance.LifecycleCallbacks.TestStepFinished.Invoke(data);
            }
            catch (Exception e)
            {
                Debug.LogError($"[AutomationManager] Unhandled exception in user code: \n{e.Message}\n{e.StackTrace}");
            }
        }
    }
}
