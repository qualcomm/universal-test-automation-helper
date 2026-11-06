/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnityEditor;

namespace Qualcomm.QTI.Automation.Editor
{
    [CustomEditor(typeof(AutomationManager))]
    public class AutomationManagerEditor : UnityEditor.Editor
    {
        public override void OnInspectorGUI()
        {
            if (((AutomationManager)target).Settings == null)
            {
                EditorGUILayout.HelpBox("No AutomationSettings asset selected.", MessageType.Error);
            }
            DrawDefaultInspector();
        }
    }
}
