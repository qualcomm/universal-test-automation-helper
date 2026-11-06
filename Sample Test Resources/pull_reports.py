##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
from config_reader import load_config

config = load_config()

output_path = config.get_device_path('Output')
local_output = config.get_local_path('Output')

if os.name == 'nt':
    os.system(f'rmdir /s /q "{local_output}"')
else:
    os.system(f'rm -rf "{local_output}"')
os.system(f'adb pull "{output_path}/" "./{local_output}/"')
input('Press Enter to continue...')
