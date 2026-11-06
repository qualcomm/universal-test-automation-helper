##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
from config_reader import load_config

config = load_config()

output_path = config.get_device_path('Output')

os.system(f"adb shell rm -r '{output_path}'")
input('Press Enter to continue...')
