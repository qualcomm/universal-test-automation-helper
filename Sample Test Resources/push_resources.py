##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
import glob
from config_reader import load_config

config = load_config()

dictionaries_path = config.get_device_path('Dictionaries')
timelines_path = config.get_device_path('Timelines')
local_dictionaries = config.get_local_path('Dictionaries')
local_timelines = config.get_local_path('Timelines')

# Push only JSON files from Dictionaries
for json_file in glob.glob(os.path.join(local_dictionaries, '*.json')):
    filename = os.path.basename(json_file)
    os.system(f'adb push "{json_file}" "{dictionaries_path}/{filename}"')

# Push only JSON files from Timelines
for json_file in glob.glob(os.path.join(local_timelines, '*.json')):
    filename = os.path.basename(json_file)
    os.system(f'adb push "{json_file}" "{timelines_path}/{filename}"')

input('Press Enter to continue...')
