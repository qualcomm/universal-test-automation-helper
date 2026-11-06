##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os


def is_package_installed(package_name):
    result = os.popen(f"adb shell pm list packages '{package_name}'").read()
    return package_name in result


def get_permissions(package_name):
    result = os.popen(f"adb shell dumpsys package '{package_name}'").read()
    in_requested_permissions = False
    permissions = []
    for line in result.splitlines():
        if "requested permissions:" in line:
            in_requested_permissions = True
            continue
    
        if in_requested_permissions:
            if "install permissions:" in line:
                break
            if "android.permission." in line:
                permission = line.strip().replace("android.permission.", "")
                permissions.append(permission)
            

    return permissions


def grant_permision(package_name):
    if(is_package_installed(package_name)):
        print(f"Preparing to grant permissions for {package_name}...")
        os.system(f"adb shell am force-stop '{package_name}'")
        os.system(f"adb shell pm reset-permissions '{package_name}'")
        print(f"Granting permissions for {package_name} ...")
        for permission in get_permissions(package_name):
            # Always run both commands to ensure permissions are granted
            command_appops = f"adb shell appops set --uid '{package_name}' '{permission}' allow"
            command_pm = f"adb shell pm grant '{package_name}' android.permission.{permission}"
            
            if os.name == 'nt':  # For Windows silent call
                os.system(f"{command_appops} > NUL 2>&1")
                os.system(f"{command_pm} > NUL 2>&1")
            else: #For non windows silent call
                os.system(f"{command_appops} > /dev/null 2>&1")
                os.system(f"{command_pm} > /dev/null 2>&1")
            
            print(f"Granted permission {permission} for {package_name}")
