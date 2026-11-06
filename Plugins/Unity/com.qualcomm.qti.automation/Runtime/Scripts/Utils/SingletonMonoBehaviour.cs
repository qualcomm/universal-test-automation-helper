/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnityEngine;

// Generic singleton base on git-amend: https://www.youtube.com/watch?v=LFOXge7Ak3E
namespace Qualcomm.QTI.Automation
{
    public class SingletonMonoBehaviour<T> : MonoBehaviour where T : Component
    {
        protected static T _instance;
        
        public static bool HasInstance => _instance != null;
        public static T TryGetInstance() => HasInstance ? _instance : null;

        // If instance not defined, find it in the active scene or auto-generate one.
        public static T Instance
        {
            get
            {
                if (_instance == null)
                {
                    _instance = FindAnyObjectByType<T>(FindObjectsInactive.Include);
                    if (_instance == null)
                    {
                        var obj = new GameObject(typeof(T).Name + " (Auto-generated)");
                        _instance = obj.AddComponent<T>();
                    }
                }
                return _instance;
            }
        }

        public virtual void Awake()
        {
            _instance = this as T;
        }
    }
    
    public class Singleton<T> where T : new()
    {
        protected static T _instance;

        public static T Instance
        {
            get
            {
                _instance ??= new T();
                return _instance;
            }
        }
    }
}