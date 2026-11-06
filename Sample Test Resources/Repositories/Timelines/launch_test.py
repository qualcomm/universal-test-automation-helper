##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
import sys
import time

import grant_permissions

# Search for config_reader.py in parent directories
current_dir = os.path.dirname(os.path.abspath(__file__))
config_reader_found = False
while current_dir:
    if os.path.exists(os.path.join(current_dir, 'config_reader.py')):
        sys.path.append(current_dir)
        config_reader_found = True
        break
    parent_dir = os.path.dirname(current_dir)
    if parent_dir == current_dir:  # Reached root directory
        break
    current_dir = parent_dir

if not config_reader_found:
    print("Failed to import XML config reader: make sure that you are running this script from inside the provided Test Resources, and that the top-most folder contains the config reader Python script.")
    input('Press Enter to continue...')
    sys.exit(1)

from config_reader import load_config


# Check if app is installed
def is_app_installed(app_name):
    result = os.popen(f"adb shell pm list packages '{app_name}'").read()
    return app_name in result


# Launch test with timeline for a specific app variant
def launch_test(app_variant, timeline_file):
    config = load_config()

    # Get app info from config
    bundle_package_name, activity = config.get_app_info(app_variant)
    if not bundle_package_name or not activity:
        print(f"Error: App variant '{app_variant}' not found in configuration")
        input('Press Enter to continue...')
        return False
    
    # Check if app is installed
    if not is_app_installed(bundle_package_name):
        print(f"Failed to find \"{bundle_package_name}\" app. Please install the apk before launching a test.")
        input('Press Enter to continue...')
        return False
    
    # Get timelines device path
    timelines_path = config.get_device_path('Timelines')
    
    # Push timeline to device
    filename = os.path.basename(timeline_file)
    os.system(f'adb push "{timeline_file}" "{timelines_path}/{filename}"')
    
    # Find activity name
    try:
        activity_name = os.popen(f"adb shell \"dumpsys package -f {bundle_package_name} | grep {activity} \"").read().strip().split()[1]
    except IndexError:
        print(f"Error: Activity '{activity}' not found in package '{bundle_package_name}'")
        input('Press Enter to continue...')
        return False
    print(f'Activity name found: {activity_name}')
    
    # Grant permissions if auto-grant is enabled
    if config.is_auto_grant_enabled():
        grant_permissions_packages = [bundle_package_name] + config.get_extra_grant_permission_bundles()
        for package in grant_permissions_packages:
            grant_permissions.grant_permision(package)
    
    # Send KEYCODE_HOME before launching to clear any foreground immersive app
    if config.is_home_before_launch_enabled():
        os.system('adb shell input keyevent KEYCODE_HOME')
        time.sleep(config.get_home_before_launch_sleep())

    # Launch the app with timeline
    os.system(f"adb shell am start -n {activity_name} --es timeline '{os.path.basename(timeline_file)}'")

    input('Press Enter to continue...')
    return True

# Main entry point when script is run directly
if __name__ == "__main__":
    if len(sys.argv) < 3:
        config = load_config()
        app_variants = config.get_available_app_variants()
        print("Usage: python launch_test.py <app_variant> <timeline_file>")
        print("Available app variants:")
        for variant in app_variants:
            print(f"  - {variant}")
        input('Press Enter to continue...')
        sys.exit()
    
    app_variant = sys.argv[1]
    timeline_file = sys.argv[2]
    launch_test(app_variant, timeline_file)
