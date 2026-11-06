@echo off
REM  Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
REM  SPDX-License-Identifier: BSD-3-Clause-Clear

python "%~dpn0.py" %1
if %ERRORLEVEL% neq 0 (
    echo.
    echo Python exited with error code %ERRORLEVEL%
    pause
)