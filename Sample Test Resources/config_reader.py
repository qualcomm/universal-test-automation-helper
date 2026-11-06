##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import xml.etree.ElementTree as ET
import os


def str_to_bool(value):
    if value is None:
        return False
    return value.lower() in ('true', '1', 'yes', 'on')


class AutomationConfig:
    # Initialize the configuration reader with the XML config file
    def __init__(self, config_path='config.xml'):
        script_dir = os.path.dirname(os.path.abspath(__file__))
        full_config_path = os.path.join(script_dir, config_path)
        
        if not os.path.exists(full_config_path):
            raise FileNotFoundError(f"Configuration file not found: {full_config_path}")
        
        tree = ET.parse(full_config_path)
        self.root = tree.getroot()
    
    # Get app info (package and activity) for a specific app variant (Unity, Unreal, Godot, Jetpack)
    def get_app_info(self, app_variant):
        package_element = self.root.find(f'.//AppBundles/{app_variant}/Package')
        activity_element = self.root.find(f'.//AppBundles/{app_variant}/Activity')
        
        package = package_element.text if package_element is not None else None
        activity = activity_element.text if activity_element is not None else None
        
        return package, activity
    
    # Get the automation root path on the Android device
    def get_automation_root_path(self):
        element = self.root.find('.//Paths/AutomationRootPath')
        if element is not None:
            return element.text
        return None
    
    # Get a device path (Dictionaries, Timelines, Output)
    def get_device_path(self, path_type):
        root_path = self.get_automation_root_path()
        element = self.root.find(f'.//Paths/{path_type}')
        if element is not None and root_path is not None:
            return f"{root_path}/{element.text}"
        return None
    
    # Get a local path (Dictionaries, Timelines, Output)
    def get_local_path(self, path_type):
        element = self.root.find(f'.//LocalPaths/{path_type}')
        if element is not None:
            return element.text
        return None
    
    # Check if auto-grant permissions is enabled
    def is_auto_grant_enabled(self):
        element = self.root.find('.//GrantPermissions/AutoGrant')
        if element is not None:
            try:
                return str_to_bool(element.text)
            except (ValueError, AttributeError):
                return False
        return False

    # Get all extra bundles that need permissions granted
    def get_extra_grant_permission_bundles(self):
        packages = []
        bundles = self.root.findall('.//GrantPermissions/ExtraBundles/Bundle')
        for bundle in bundles:
            if bundle.text:
                packages.append(bundle.text)
        return packages

    # Check if KEYCODE_HOME should be sent before launching the activity
    def is_home_before_launch_enabled(self):
        element = self.root.find('.//HomeBeforeLaunch/Enabled')
        if element is not None:
            try:
                return str_to_bool(element.text)
            except (ValueError, AttributeError):
                return False
        return False

    # Get the sleep duration (seconds) to wait after sending KEYCODE_HOME
    def get_home_before_launch_sleep(self):
        element = self.root.find('.//HomeBeforeLaunch/SleepAfterHome')
        if element is not None:
            try:
                return float(element.text)
            except (ValueError, TypeError):
                return 0.0
        return 0.0
    
    # Get list of all available app variants from config
    def get_available_app_variants(self):
        app_bundles = self.root.find('.//AppBundles')
        if app_bundles is None:
            return []
        
        variants = []
        for child in app_bundles:
            variants.append(child.tag)
        return variants


# Load and return the automation configuration
def load_config():
    return AutomationConfig()
