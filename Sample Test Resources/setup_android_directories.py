##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
from config_reader import load_config

config = load_config()

root_path = config.get_automation_root_path()
dictionaries_path = config.get_device_path('Dictionaries')
timelines_path = config.get_device_path('Timelines')

# Create base directories
os.system(f"adb shell mkdir -p -v '{dictionaries_path}'")
os.system(f"adb shell mkdir -p -v '{timelines_path}'")

# Create output directories for each platform
app_variants = config.get_available_app_variants()
for app_variant in app_variants:
    package, activity = config.get_app_info(app_variant)
    if package:
        os.system(f"adb shell mkdir -p -v '{root_path}/Output/{app_variant}'")

input('Press Enter to continue...')
