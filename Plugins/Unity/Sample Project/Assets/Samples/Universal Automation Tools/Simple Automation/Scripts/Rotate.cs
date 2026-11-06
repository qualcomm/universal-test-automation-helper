/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries. 
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

using UnityEngine;

public class Rotate : MonoBehaviour
{
    public float RotationSpeed = 90f;
    
    void Update()
    {
        transform.RotateAround(transform.position, Vector3.up, Time.deltaTime * RotationSpeed);
    }
}