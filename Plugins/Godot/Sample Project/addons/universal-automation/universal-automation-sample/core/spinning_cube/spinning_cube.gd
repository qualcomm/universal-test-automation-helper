## Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
## SPDX-License-Identifier: BSD-3-Clause-Clear.

class_name SpinningCube
extends MeshInstance3D

var _rotation_speed: float = 90.0
@export_group("Rotation properties")
## Rotation speed in degrees.
@export var rotation_speed: float:
    get:
        return _rotation_speed
    set(value):
        _rotation_speed = value

var _enable_rotation: bool = true
@export_group("Rotation properties")
## When false, rotation_speed is ignored and the cube stays still.
@export var enable_rotation: bool:
    get:
        return _enable_rotation
    set(value):
        _enable_rotation = value

func _process(delta: float) -> void:
    if enable_rotation:
        rotate_y(deg_to_rad(rotation_speed) * delta)
