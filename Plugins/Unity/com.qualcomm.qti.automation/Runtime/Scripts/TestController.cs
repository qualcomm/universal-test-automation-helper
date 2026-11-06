/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using Qualcomm.QTI.Automation.CoreLibrary;
using UnityEngine;
using UnityEngine.Events;

namespace Qualcomm.QTI.Automation
{
    /// <summary>
    /// Base class for creating and registering custom <see cref="ActionHandler"/> and <see cref="AssertionHandler"/> for test automation.
    /// </summary>
    public abstract class TestController : MonoBehaviour
    {
        /// <summary>
        /// Delegate for handling actions.
        /// </summary>
        /// <param name="data">The input data needed to execute the action.</param>
        /// <returns>A structure describing the result of the action.</returns>
        public delegate ActionResult ActionHandler(HookData data);
        
        /// <summary>
        /// Delegate for handling assertions.
        /// </summary>
        /// <param name="data">The input data needed to evaluate the assertion.</param>
        /// <returns>A structure describing the result of the assertion.</returns>
        public delegate AssertionResult AssertionHandler(HookData data);
        
        /// <summary>
        /// Name of the controller, case-sensitive. Used to bind functionality to automation dictionaries.
        /// </summary>
        [Tooltip("Name of the controller, case-sensitive. Used to bind functionality to automation dictionaries.")]
        public string ControllerName;
        
        [Header("Automation events")]
        
        /// <summary>
        /// Callbacks triggered before executing an action.
        /// </summary>
        [Tooltip("Callbacks triggered before executing an action.")]
        public UnityEvent OnBeforeAction;
        
        /// <summary>
        /// Callbacks triggered after executing an action.
        /// </summary>
        [Tooltip("Callbacks triggered after executing an action.")]
        public UnityEvent OnAfterAction;
        
        /// <summary>
        /// Callbacks triggered before executing an assertion.
        /// </summary>
        [Tooltip("Callbacks triggered before executing an assertion.")]
        public UnityEvent OnBeforeAssertion;
        
        /// <summary>
        /// Callbacks triggered after executing an assertion.
        /// </summary>
        [Tooltip("Callbacks triggered after executing an assertion.")]
        public UnityEvent OnAfterAssertion;
        
        public bool IsInitialized => _initialized;
        private bool _initialized;
        
        /// <summary>
        /// <p>Calls <see cref="RegisterHooks"/> and marks the controller as initialised.</p>
        /// <p>If you need to override this Start function, make sure to call <c>base.Start()</c> in your function.</p>
        /// </summary>
        protected virtual void Start()
        {
            RegisterHooks();
            _initialized = true;
        }

        /// <summary>
        /// Override to bind functions and expose them to the automation core.
        /// <seealso cref="RegisterAction"/>
        /// <seealso cref="RegisterAssertion"/>
        /// </summary>
        protected abstract void RegisterHooks();
        
        /// <summary>
        /// <p>Register an <see cref="ActionHandler"/> function, binding it to the specified <c>string type</c> and exposing it to the automation core.</p>
        /// <p>When a test step is executed, the correct handler will be called based on matching <see cref="ControllerName"/> and <c>string type</c>.</p>
        /// </summary>
        protected void RegisterAction(string type, ActionHandler actionHandler)
        {
            HandlerManager.Instance.RegisterHandler(ControllerName, type,
                data => {
                    try
                    {
                        OnBeforeAction?.Invoke();
                    }
                    catch (Exception e)
                    {
                        Debug.LogWarning($"OnBeforeAction uncaught exception: {e.Message}");
                    }

                    ActionResult result = new();
                    
                    try
                    {
                        result = actionHandler(data);
                    }
                    catch (Exception e)
                    {
                        result.ExecutionResultType = ExecutionResultType.Error;
                        result.Comment = $"Uncaught exception: {e.Message}";
                    }
                    
                    try
                    {
                        OnAfterAction?.Invoke();
                    }
                    catch (Exception e)
                    {
                        Debug.LogWarning($"OnAfterAction uncaught exception: {e.Message}");
                    }

                    return result;
                });
        }
        
        /// <summary>
        /// <p>Register an <see cref="AssertionHandler"/> function, binding it to the specified <c>string type</c> and exposing it to the automation core.</p>
        /// <p>When a test step is executed, the correct handler will be called based on matching <see cref="ControllerName"/> and <c>string type</c>.</p>
        /// </summary>
        protected void RegisterAssertion(string type, AssertionHandler assertionHandler)
        {
            HandlerManager.Instance.RegisterHandler(ControllerName, type,
                data => {
                    try
                    {
                        OnBeforeAssertion?.Invoke();
                    }
                    catch (Exception e)
                    {
                        Debug.LogWarning($"OnBeforeAssertion uncaught exception: {e.Message}");
                    }
                    
                    AssertionResult assertionResult = new();
                    
                    try
                    {
                        assertionResult = assertionHandler(data);
                    }
                    catch (Exception e)
                    {
                        assertionResult.ExecutionResultType = ExecutionResultType.Error;
                        assertionResult.AssertionResultType = AssertionResultType.Error;
                        assertionResult.Comment = $"Uncaught exception: {e.Message}";
                    }
                    
                    try
                    {
                        OnAfterAssertion?.Invoke();
                    }
                    catch (Exception e)
                    {
                        Debug.LogWarning($"OnAfterAssertion uncaught exception: {e.Message}");
                    }

                    return assertionResult;
                });
        }

        private void OnDestroy()
        {
            HandlerManager.Instance.UnregisterController(ControllerName);
        }
    }
}