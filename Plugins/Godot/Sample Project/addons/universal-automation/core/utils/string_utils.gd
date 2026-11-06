## Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
## SPDX-License-Identifier: BSD-3-Clause-Clear

extends Node

func to_bool(s: String) -> bool:
    if s.strip_edges().to_lower() in ["true", "1", "yes", "on"]:
        return true
    return false

func to_int(s: String) -> int:
    return int(s)

func to_float(s: String) -> float:
    return float(s.strip_edges())
