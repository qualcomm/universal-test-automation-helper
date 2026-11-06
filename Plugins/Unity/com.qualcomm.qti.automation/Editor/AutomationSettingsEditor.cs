/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using UnityEditor;
using UnityEngine.UIElements;
using Button = UnityEngine.UIElements.Button;
using Toggle = UnityEngine.UIElements.Toggle;
using Qualcomm.QTI.Automation.CoreLibrary;

namespace Qualcomm.QTI.Automation.Editor
{
    internal static class AutomationSettingsEditor
    {
        [SettingsProvider]
        public static SettingsProvider AutomationSettingsProvider()
        {
            var provider = new SettingsProvider("Project/Automation/GeneralSettings", SettingsScope.Project)
            {
                label = "General Settings",
                activateHandler = (searchContext, rootElement) =>
                {
                    var settings = AutomationSettings.GetSerializedSettings();
                    
                    var settingsPageAsset = AssetDatabase.LoadAssetAtPath<VisualTreeAsset>("Packages/com.qualcomm.qti.automation/Editor/AutomationSettings.uxml");
                    var settingsPage = settingsPageAsset.Instantiate();
                    rootElement.Add(settingsPage);
                    
                    // General
                    BindTextField("ApplicationId");

                    // Android Paths
                    BindToggle("UserDocumentDirAsRootForWindows");
                    BindTextField("RootRelativePath");
                    BindTextField("DictionaryRepositoryRelativePath");
                    BindTextField("TimelineRepositoryRelativePath");
                    BindTextField("TestOutputRelativePath");
                    BindButton("RestoreDefaults", RestoreDefaultPaths);
                    
                    // Reporting
                    BindToggle("EnableReporting");
                    BindToggle("SaveReportFileOnStep");
                    BindCultureDropdown("ReportFormatCulture");
                    BindToggle("UseSemicolonSeparator");
                    
                    // Miscellaneous
                    BindToggle("ExitWhenFinished");

                    // Logging
                    BindVerbosityLevelDropdown("MinLogVerbosityLevel");

                    void BindTextField(string fieldName)
                    {
                        var propertyName = "_" + fieldName[0].ToString().ToLowerInvariant() + fieldName.Substring(1);
                        var field = rootElement.Q<TextField>(fieldName);
                        field.value = settings.FindProperty(propertyName).stringValue;
                        field.RegisterCallback<ChangeEvent<string>>(evt =>
                        {
                            settings.FindProperty(propertyName).stringValue = evt.newValue;
                            settings.ApplyModifiedPropertiesWithoutUndo();
                        });
                    }

                    void BindToggle(string toggleName)
                    {
                        var propertyName = "_" + toggleName[0].ToString().ToLowerInvariant() + toggleName.Substring(1);
                        var toggle = rootElement.Q<Toggle>(toggleName);
                        toggle.value = settings.FindProperty(propertyName).boolValue;
                        toggle.RegisterCallback<ChangeEvent<bool>>(evt =>
                        {
                            settings.FindProperty(propertyName).boolValue = evt.newValue;
                            settings.ApplyModifiedPropertiesWithoutUndo();
                        });
                    }

                    void BindButton(string buttonName, Action function)
                    {
                        var button = rootElement.Q<Button>(buttonName);
                        button.RegisterCallback<ClickEvent>(_ =>
                            {
                                function();
                            }
                        );
                    }

                    void BindCultureDropdown(string dropdownName)
                    {
                        CultureInfo[] cultures = CultureInfo.GetCultures(CultureTypes.SpecificCultures);
                        List<string> cultureNames = cultures.Select(c => c.Name).ToList();
                        cultureNames.Sort();

                        var propertyName = "_" + dropdownName[0].ToString().ToLowerInvariant() + dropdownName.Substring(1);
                        var dropdown = rootElement.Q<DropdownField>(dropdownName);
                        dropdown.value = settings.FindProperty(propertyName).stringValue;
                        dropdown.choices = cultureNames;
                        dropdown.RegisterCallback<ChangeEvent<string>>(evt =>
                        {
                            settings.FindProperty(propertyName).stringValue = evt.newValue;
                            settings.ApplyModifiedPropertiesWithoutUndo();
                        });
                    }

                    void BindVerbosityLevelDropdown(string dropdownName)
                    {
                        var propertyName = "_" + char.ToLowerInvariant(dropdownName[0]) + dropdownName.Substring(1);
                        var enumField = rootElement.Q<EnumField>(dropdownName);
                        var property = settings.FindProperty(propertyName);
                        var currentValue = (LogVerbosityType)property.enumValueIndex;
                        enumField.Init(currentValue);
                        enumField.value = currentValue;
                        enumField.RegisterValueChangedCallback(evt =>
                        {
                            property.enumValueIndex = (int)(LogVerbosityType)evt.newValue;
                            settings.ApplyModifiedPropertiesWithoutUndo();
                        });

                    }

                    void RestoreDefaultPaths()
                    {
                        ApplyTextValue("RootRelativePath", AutomationSettings.Defaults.RootRelativePath);
                        ApplyTextValue("DictionaryRepositoryRelativePath", AutomationSettings.Defaults.DictionaryRepositoryRelativePath);
                        ApplyTextValue("TimelineRepositoryRelativePath", AutomationSettings.Defaults.TimelineRepositoryRelativePath);
                        ApplyTextValue("TestOutputRelativePath", AutomationSettings.Defaults.TestOutputRelativePath);
                    }

                    void ApplyTextValue(string fieldName, string value)
                    {
                        var propertyName = "_" + fieldName[0].ToString().ToLowerInvariant() + fieldName.Substring(1);
                        var field = rootElement.Q<TextField>(fieldName);
                        field.value = value;
                        settings.FindProperty(propertyName).stringValue = value;
                        settings.ApplyModifiedPropertiesWithoutUndo();
                    }
                },
                keywords = new HashSet<string>(new[] { "Qualcomm", "Test", "Automation", "Tools", "Universal", "STAT", "UTAH" })
            };

            return provider;
        }
    }
    
    [CustomEditor(typeof(AutomationSettings))]
    public class SerializedAutomationSettingsEditor : UnityEditor.Editor
    {
        public override void OnInspectorGUI()
        {
            EditorGUILayout.HelpBox("Automation settings must be modified via Project Settings.", MessageType.Warning);
        }
    }

}
