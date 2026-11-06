# JSON Format: Timeline (UTAH)

A Timeline file describes a set of test sequences to be executed sequentially. It references actions and assertions defined in [Dictionary](json-format-dictionary.md) files.

---

## Top-Level Structure

```json
{
  "metadata": { ... },
  "timeline": [ ... ]
}
```

| Field | Description |
|-------|-------------|
| `metadata` | Describes the contents of the timeline |
| `timeline` | Ordered list of test sequences to execute |

---

## `metadata`

Describes the contents of a particular timeline.

```json
{
  "metadata": {
    "name": "Spinning Cube",
    "description": "Showcases basic automation commands from the Automation sample.",
    "estimatedTime": "<2min",
    "supportedApps": [ ... ],
    "formatVersion": 2
  }
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name of the timeline. Determines the report folder and file name |
| `description` | String | Description of the purpose of the timeline |
| `estimatedTime` | String | Estimated execution time for the entire timeline |
| `supportedApps` | Array | List of apps that support this timeline (same structure as in [Dictionary `supportedApps`](json-format-dictionary.md#supportedapps)) |
| `formatVersion` | Integer | Automation format version, used to determine compatibility with the application |

---

## `timeline` — Sequences

The `timeline` array contains one or more test sequences, executed in order.

Each sequence is defined as follows:

```json
{
  "name": "SpinningCube_BasicTest",
  "description": "Enables and disables cube rotation, then verifies the rotation state.",
  "estimatedTime": "< 1min",
  "sequence": [ ... ]
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name of the test sequence. Determines the report file name |
| `description` | String | Describes what the sequence does |
| `estimatedTime` | String | Estimated execution time for the sequence |
| `sequence` | Array | Ordered list of test steps to execute (see [Test Steps](#test-steps)) |

---

## Test Steps

A sequence contains an ordered list of test steps. There are three step types:

### Delay Step

Pauses execution for a specified duration without performing any action.

```json
{
  "delay": 5000,
  "label": "Wait for scene to settle"
}
```

| Field | Type | Description |
|-------|------|-------------|
| `delay` | Integer | Duration (ms) to wait |
| `label` | String | (Optional) User-defined label for this step. Exposed in `ACL_HookData.Label` and in the `ACL_TestStepFinishedDelegate` callback. Empty if absent |

---

### Action Step

Executes an action that may change the state of the application. Actions are not reported in the test report.

```json
{
  "play": "CUBE_setRotationSpeed",
  "arguments": "--speed 45",
  "label": "Set rotation speed",
  "delay": 2000,
  "timeout": 5000,
  "forceTimeout": true,
  "abortOnFail": true
}
```

| Field | Type | Required? | Description |
|-------|------|-----------|-------------|
| `play` | String | **Required** | Name of the action to play, as defined in any dictionary |
| `arguments` | String | Optional¹ | Parameters to pass to the hook. Requires `acceptsArguments=true` on the hook. See [Arguments format](#arguments-format) below |
| `label` | String | Optional | User-defined label for this step. Exposed in `ACL_HookData.Label` and in the `ACL_TestStepFinishedDelegate` callback. Empty if absent |
| `delay` | Integer | Optional | Duration (ms) to wait *after* execution of the step |
| `timeout` | Integer | Optional | Time (ms) to wait for successful execution *before* the step. If not successful in time, the step times out |
| `forceTimeout` | Boolean | Optional | `true`: after the step executes, delay is introduced to ensure total elapsed time is at least `timeout` ms (e.g., if `timeout=5000ms` and execution finishes after 4 s, at least 1 s of delay is added). `false`: no extra delay beyond `delay` |
| `abortOnFail` | Boolean | Optional | `true`: if the step fails or times out, the application closes prematurely (developer code may intercept this to close gracefully). `false`: nothing happens on failure |

¹ Required if the hook's `requiresArguments=true`.

**Example interpretation**: `"play": "CUBE_setRotationSpeed", "arguments": "--speed 45", "timeout": 5000, "forceTimeout": true, "delay": 2000, "abortOnFail": true` → *"Set the cube rotation speed to 45°/s. Keep trying for at least 5 seconds until successful, otherwise close the application. After setting the speed, wait for at least 2 seconds and ensure a minimum of 5 seconds total before moving on."*

---

### Assertion Step

Evaluates the state of the application and determines whether it meets certain conditions. Assertion results are recorded in the test report.

```json
{
  "assert": "CUBE_ASSERT_isRotating",
  "arguments": "--expected true",
  "label": "Verify cube is rotating",
  "duration": 5000,
  "delay": 2000,
  "timeout": 10000,
  "forceTimeout": true,
  "abortOnFail": true
}
```

| Field | Type | Required? | Description |
|-------|------|-----------|-------------|
| `assert` | String | **Required** | Name of the assertion to evaluate, as defined in any dictionary |
| `arguments` | String | Optional¹ | Parameters to pass to the hook. Requires `acceptsArguments=true` on the hook. See [Arguments format](#arguments-format) below |
| `label` | String | Optional | User-defined label for this step. Exposed in `ACL_HookData.Label` and in the `ACL_TestStepFinishedDelegate` callback. Empty if absent |
| `duration` | Integer | Optional | Time (ms) *after the first success* for which the assertion must hold true. If evaluation fails during this window, the assertion is considered failed |
| `delay` | Integer | Optional | Duration (ms) to wait *after* execution of the step |
| `timeout` | Integer | Optional | Time (ms) to wait for a successful evaluation *before* the step. If not successful in time (whether it could not execute or the evaluation failed), the step times out |
| `forceTimeout` | Boolean | Optional | `true`: after the step executes, delay is introduced to ensure total elapsed time is at least `timeout` ms. `false`: no extra delay beyond `delay` |
| `abortOnFail` | Boolean | Optional | `true`: if the evaluation fails or times out, the application closes prematurely. `false`: nothing happens on failure |

¹ Required if the hook's `requiresArguments=true`.

**Example interpretation**: `"assert": "CUBE_ASSERT_isRotating", "arguments": "--expected true", "timeout": 10000, "duration": 5000, "delay": 2000, "forceTimeout": true, "abortOnFail": true` → *"Check that the cube is rotating. Keep checking for at least 10 seconds until successful, otherwise close the application. Once the cube is confirmed rotating, check that this holds true for 5 seconds, otherwise close the application. After checking for 5 seconds, wait for at least 2 seconds and ensure a minimum of 10 seconds total before moving on."*

---

## Arguments Format

The `arguments` field in Action and Assertion steps supports two formats:

### New format — `--key value` pairs (preferred)

```
"--key1 val1 --key2 val2"
```

Each `--key value` pair is parsed into a separate `ACL_Argument` entry (with `Key` and `Value` fields) inside the `ACL_Arguments` struct passed to the hook delegate. Up to 16 pairs are supported.

```json
{ "play": "CUBE_setRotationSpeed", "arguments": "--speed 45" }
```

The hook delegate receives:
- `HookArguments.Arguments[0].Key = "speed"`, `Value = "45"`
- `HookArguments.NumberOfArguments = 1`

### Legacy format — plain string (deprecated)

```
"someValue"
```

A plain string without a `--` prefix is still accepted but deprecated. The entire string is stored under the key `"default"`:
- `HookArguments.Arguments[0].Key = "default"`, `Value = "someValue"`
- `HookArguments.NumberOfArguments = 1`

> **Note**: Prefer the `--key value` format for new timelines. The legacy format will produce a deprecation warning in the application log.

---

## Full Example

```json
{
  "metadata": {
    "name": "Spinning Cube",
    "description": "Showcases basic automation commands from the Automation sample.",
    "estimatedTime": "<2min",
    "formatVersion": 2,
    "supportedApps": [
      {
        "name": "com.qualcomm.automation.sample.unity",
        "minAppVersion": {"major": 0, "minor": 1, "build": 0, "revision": 0}
      }
    ]
  },
  "timeline": [
    {
      "name": "SpinningCube_BasicTest",
      "description": "Enables and disables cube rotation, then verifies the rotation state.",
      "estimatedTime": "<2min",
      "sequence": [
        {"play": "CUBE_enableRotation", "delay": 2000, "label": "Start rotation"},
        {"play": "CUBE_disableRotation", "delay": 2000},
        {"assert": "CUBE_ASSERT_isRotating", "arguments": "--expected false"},
        {"play": "CUBE_enableRotation"},
        {"play": "CUBE_setRotationSpeed", "arguments": "--speed 45", "delay": 1000},
        {"assert": "CUBE_ASSERT_isRotating", "arguments": "--expected true"}
      ]
    }
  ]
}
```

---

## Related Documentation

- [JSON Format: Dictionary](json-format-dictionary.md) — Action and assertion definitions referenced by timelines
- [Architecture](architecture.md) — How timelines fit into the overall system
- [Android Usage Guide](android-usage.md) — How to upload and launch timelines on a device
- [Reporting Format](reporting-format.md) — How assertion results from timelines are reported