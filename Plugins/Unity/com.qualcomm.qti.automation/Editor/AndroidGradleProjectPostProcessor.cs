/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Xml;
using UnityEditor;
using UnityEditor.Android;
using UnityEngine;

namespace Qualcomm.QTI.Automation.Editor
{
    public class AndroidGradleProjectPostProcessor : IPostGenerateGradleAndroidProject
    {
        public class XmlAttributeContainer
        {
            public string Name;
            public string Value;
            public string Prefix;

            public XmlAttributeContainer(string name, string value)
            {
                Name = name;
                Value = value;
                Prefix = "android";
            }
        }

        public int callbackOrder => 0;

        public XmlNamespaceManager _namespaceManager;

        public void OnPostGenerateGradleAndroidProject(string path)
        {
            var manifestPath = Path.Combine(path, "src", "main", "AndroidManifest.xml");
            var manifest = ReadXmlDocument(manifestPath);
            if (manifest == null)
            {
                return;
            }
            _namespaceManager = new XmlNamespaceManager(manifest.NameTable);
            _namespaceManager.AddNamespace("android", "http://schemas.android.com/apk/res/android");
            _namespaceManager.AddNamespace("tools", "http://schemas.android.com/tools");

            
            AddPermission(manifest, "android.permission.MANAGE_EXTERNAL_STORAGE");
            WriteXmlDocument(manifestPath, manifest);
        }
        
        private void AddPermission(XmlDocument manifest, string name)
        {
            RemoveXmlNode(manifest, "//uses-permission[@android:name='" + name + "']");
            AppendXmlNode(manifest.DocumentElement, "uses-permission", new XmlAttributeContainer("name", name));
        }

        private XmlDocument ReadXmlDocument(string path)
        {
            var xmlDocument = new XmlDocument();
            using (var reader = new XmlTextReader(path))
            {
                reader.Read();
                xmlDocument.Load(reader);
            }

            return xmlDocument;
        }

        private void WriteXmlDocument(string path, XmlDocument xmlDocument)
        {
            using (var writer = new XmlTextWriter(path, new UTF8Encoding(false)))
            {
                writer.Formatting = Formatting.Indented;
                xmlDocument.Save(writer);
            }
        }
        
        private XmlNode CreateXmlNode(XmlDocument xmlDocument, string name, params XmlAttributeContainer[] attributes)
        {
            var node = xmlDocument.CreateNode(XmlNodeType.Element, name, _namespaceManager.DefaultNamespace);
            foreach (var attribute in attributes)
            {
                var xmlAttribute = xmlDocument.CreateAttribute(attribute.Prefix, attribute.Name, _namespaceManager.LookupNamespace(attribute.Prefix));
                xmlAttribute.Value = attribute.Value;
                node.Attributes!.Append(xmlAttribute);
            }

            return node;
        }

        private XmlNode AppendXmlNode(XmlNode parent, string name, params XmlAttributeContainer[] attributes)
        {
            return parent.AppendChild(
                CreateXmlNode(parent.OwnerDocument, name, attributes)
            );
        }

        private XmlNode RemoveXmlNode(XmlDocument xmlDocument, string xpath)
        {
            var node = xmlDocument.SelectSingleNode(xpath, _namespaceManager);
            if (node != null)
            {
                return node.ParentNode!.RemoveChild(node);
            }
            return null;
        }
    }
}
