##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import os
from config_reader import load_config

config = load_config()

root_path = config.get_automation_root_path()

os.system(f"adb shell rm -r '{root_path}'")
input('Press Enter to continue...')
