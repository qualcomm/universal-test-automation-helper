/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System.Collections.Generic;
using AOT;
using Qualcomm.QTI.Automation.CoreLibrary;
using UnityEngine;

namespace Qualcomm.QTI.Automation
{
    using ActionDictionary = Dictionary<string, TestController.ActionHandler>;
    using AssertionDictionary = Dictionary<string, TestController.AssertionHandler>;
    
    /// <summary>
    /// Manages dictionaries of action and assertion handlers, organized by controller names.
    /// </summary>
    internal class HandlerManager : Singleton<HandlerManager>
    {
        /// <summary>
        /// Get the dictionary of action handlers, organized by controller names. Key is the controller name, Value is the sub-dictionary.
        /// </summary>
        public Dictionary<string, ActionDictionary> ControllerActionDictionary => _controllerActionDictionary;
        
        /// <summary>
        /// Get the dictionary of assertion handlers, organized by controller names. Key is the controller name, Value is the <see cref="AssertionDictionary"/> sub-dictionary.
        /// </summary>
        public Dictionary<string, AssertionDictionary> ControllerAssertionDictionary => _controllerAssertionDictionary;
        
        private Dictionary<string, ActionDictionary> _controllerActionDictionary = new();
        private Dictionary<string, AssertionDictionary> _controllerAssertionDictionary = new();

        /// <summary>
        /// Registers an action handler for a specific controller and type to the corresponding dictionary.
        /// If a handler is already registered with the specified keys, registration will fail.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        /// <param name="type">The type of the action handler.</param>
        /// <param name="handler">The action handler to register.</param>
        public void RegisterHandler(string controller, string type, TestController.ActionHandler handler)
        {
            if (!ControllerActionDictionary.ContainsKey(controller))
            {
                ControllerActionDictionary[controller] = new ActionDictionary();
            }

            if (ControllerActionDictionary[controller].ContainsKey(type))
            {
                Debug.LogWarning($"[HandlerManager] Action handler '{type}' already registered for controller '{controller}'. Skipping.");
                return;
            }

            ControllerActionDictionary[controller][type] = handler;
        }
        
        /// <summary>
        /// Registers an assertion handler for a specific controller and type to the corresponding dictionary.
        /// If a handler is already registered with the specified keys, registration will fail.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        /// <param name="type">The type of the assertion handler.</param>
        /// <param name="handler">The assertion handler to register.</param>
        public void RegisterHandler(string controller, string type, TestController.AssertionHandler handler)
        {
            if (!ControllerAssertionDictionary.ContainsKey(controller))
            {
                ControllerAssertionDictionary[controller] = new AssertionDictionary();
            }

            if (ControllerAssertionDictionary[controller].ContainsKey(type))
            {
                Debug.LogWarning($"[HandlerManager] Assertion handler '{type}' already registered for controller '{controller}'. Skipping.");
                return;
            }

            ControllerAssertionDictionary[controller][type] = handler;
        }

        /// <summary>
        /// Unregisters all handlers for a specific controller, removing its dictionaries.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        public void UnregisterController(string controller)
        {
            UnregisterControllerActions(controller);
            UnregisterControllerAssertions(controller);
        }

        /// <summary>
        /// Unregisters all action handlers for a specific controller, removing its action dictionary.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        public void UnregisterControllerActions(string controller)
        {
            _controllerActionDictionary.Remove(controller);
        }

        /// <summary>
        /// Unregisters all assertion handlers for a specific controller, removing its assertion dictionary.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        public void UnregisterControllerAssertions(string controller)
        {
            _controllerAssertionDictionary.Remove(controller);
        }

        /// <summary>
        /// Unregisters a specific action handler for a controller and type, removing it from the action dictionary.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        /// <param name="type">The type of the action handler.</param>
        public void UnregisterActionHandler(string controller, string type)
        {
            _controllerActionDictionary[controller]?.Remove(type);
        }

        /// <summary>
        /// Unregisters a specific assertion handler for a controller and type, removing it from the assertion dictionary.
        /// </summary>
        /// <param name="controller">The name of the controller.</param>
        /// <param name="type">The type of the assertion handler.</param>
        public void UnregisterAssertionHandler(string controller, string type)
        {
            _controllerAssertionDictionary[controller]?.Remove(type);
        }
        
        // Note(CH): Callback entrypoint for the automation core, needs to be static since IL2CPP only supports static native callbacks.
        [MonoPInvokeCallback(typeof(Delegates.PlayActionDelegate))]
        internal static ActionResult OnPlayAction(NativeHookData data)
        {
            return Instance.PlayAction(data);
        }

        // Note(CH): Callback entrypoint for the automation core, needs to be static since IL2CPP only supports static native callbacks.
        [MonoPInvokeCallback(typeof(Delegates.CheckAssertionDelegate))]
        internal static AssertionResult OnCheckAssertion(NativeHookData data)
        {
            return Instance.CheckAssertion(data);
        }

        private ActionResult PlayAction(NativeHookData data)
        {
            if (!ControllerActionDictionary.ContainsKey(data.HookKey.Controller))
            {
                Debug.LogError($"Failed to play '{data.HookKey.Controller}'.'{data.HookKey.Type}': No handlers in '{data.HookKey.Controller}'");
                return new ActionResult
                {
                    ExecutionResultType = ExecutionResultType.Error,
                    Comment = $"No handlers in '{data.HookKey.Controller}"
                };
            }

            if (!ControllerActionDictionary[data.HookKey.Controller].ContainsKey(data.HookKey.Type))
            {
                Debug.LogError($"Failed to play '{data.HookKey.Controller}'.'{data.HookKey.Type}': No handler for '{data.HookKey.Type}' in '{data.HookKey.Controller}' TestController");
                return new ActionResult
                {
                    ExecutionResultType = ExecutionResultType.Error,
                    Comment = $"No handler for '{data.HookKey.Type}' in '{data.HookKey.Controller}' TestController"
                };
            }
            
            return ControllerActionDictionary[data.HookKey.Controller][data.HookKey.Type](new HookData(data));
        }

        private AssertionResult CheckAssertion(NativeHookData data)
        {
            if (!ControllerAssertionDictionary.ContainsKey(data.HookKey.Controller))
            {
                Debug.LogError($"Failed to play '{data.HookKey.Controller}'.'{data.HookKey.Type}': No handlers in '{data.HookKey.Controller}'");
                return new AssertionResult
                {
                    ExecutionResultType = ExecutionResultType.Error,
                    AssertionResultType = AssertionResultType.Error,
                    Comment = $"No handlers in '{data.HookKey.Controller}"
                };
            }

            if (!ControllerAssertionDictionary[data.HookKey.Controller].ContainsKey(data.HookKey.Type))
            {
                Debug.LogError($"Failed to evaluate '{data.HookKey.Controller}'.'{data.HookKey.Type}': No handler for '{data.HookKey.Type}' in '{data.HookKey.Controller}' TestController");
                return new AssertionResult
                {
                    ExecutionResultType = ExecutionResultType.Error,
                    AssertionResultType = AssertionResultType.Error,
                    Comment = $"No handler for '{data.HookKey.Type}' in '{data.HookKey.Controller}' TestController"
                };
            }
            
            return ControllerAssertionDictionary[data.HookKey.Controller][data.HookKey.Type](new HookData(data));
        }
    }
}
