##############################################################################
# Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
# SPDX-License-Identifier: BSD-3-Clause-Clear
##############################################################################

import sys

from launch_test import launch_test

if not len(sys.argv) > 1:
    print("No parameter for launch test, please provide path to timeline json as parameter")
    input('Press Enter to continue...')
    sys.exit()

launch_test('Jetpack', sys.argv[1])
