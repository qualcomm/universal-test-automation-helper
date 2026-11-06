/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnityEditor;
using UnityEngine;
using Qualcomm.QTI.Automation.CoreLibrary;

namespace Qualcomm.QTI.Automation
{
    public class AutomationSettings : ScriptableObject
    {
#if UNITY_EDITOR
        internal static class Defaults
        {
            public const string RootRelativePath = "Automation/YourAppName";
            public const string DictionaryRepositoryRelativePath = "Repositories/Dictionaries";
            public const string TimelineRepositoryRelativePath = "Repositories/Timelines";
            public const string TestOutputRelativePath = "Output/Unity";
        }

        public const string AutomationSettingsPath = "Assets/Settings/Automation/AutomationSettings.asset";

        internal static AutomationSettings GetOrCreateSettings()
        {
            var settings = AssetDatabase.LoadAssetAtPath<AutomationSettings>(AutomationSettingsPath);
            if (settings == null) {
                settings = CreateInstance<AutomationSettings>();
                AssetDatabase.CreateAsset(settings, AutomationSettingsPath);
                AssetDatabase.SaveAssets();
            }

            return settings;
        }

        internal static SerializedObject GetSerializedSettings()
        {
            return new SerializedObject(GetOrCreateSettings());
        }
#endif

#pragma warning disable 0414 // CS0414: The field is assigned but its value is never used
        [SerializeField] private string _rootRelativePath;
        [SerializeField] private string _dictionaryRepositoryRelativePath;
        [SerializeField] private string _timelineRepositoryRelativePath;
        [SerializeField] private string _testOutputRelativePath;
        [SerializeField] private string _applicationId;
        [SerializeField] private bool _userDocumentDirAsRootForWindows;
        [SerializeField] private bool _enableReporting;
        [SerializeField] private bool _saveReportFileOnStep;
        [SerializeField] private string _reportFormatCulture = "en-US";
        [SerializeField] private bool _useSemicolonSeparator;
        [SerializeField] private bool _exitWhenFinished;
        [SerializeField] private LogVerbosityType _minLogVerbosityLevel = LogVerbosityType.Info;
        [SerializeField] private bool _pollTimelineStatus = true;
#pragma warning restore 0414

        public string RootRelativePath => _rootRelativePath;
        public string DictionaryRepositoryRelativePath => _dictionaryRepositoryRelativePath;
        public string TimelineRepositoryRelativePath => _timelineRepositoryRelativePath;
        public string TestOutputRelativePath => _testOutputRelativePath;
        public string ApplicationId => _applicationId;
        public bool UserDocumentDirAsRootForWindows => _userDocumentDirAsRootForWindows;
        public bool EnableReporting => _enableReporting;
        public bool SaveReportFileOnStep => _saveReportFileOnStep;
        public string ReportFormatCulture => _reportFormatCulture;
        public bool UseSemicolonSeparator => _useSemicolonSeparator;
        public bool ExitWhenFinished => _exitWhenFinished;
        public LogVerbosityType MinLogVerbosityLevel => _minLogVerbosityLevel;
        public bool PollTimelineStatus => _pollTimelineStatus;
    }
}
