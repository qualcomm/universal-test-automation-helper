# Command-line Input (UTAH)

As an alternative to pre-defined timelines, UTAH offers the ability to remotely execute individual commands via the command line. This approach allows for tighter integration with external systems that require additional external input or more complex flows than what a static timeline provides.

---

## Android Intents

When building an Android application with UTAH, it is extended with additional Android broadcast intents:

| Intent suffix | Purpose |
|--------------|---------|
| `automation.PLAY` | Executes an Action explicitly using intent extras |
| `automation.ASSERT` | Executes an Assertion explicitly using intent extras |
| `automation.JSON` | Injects a JSON command to be parsed and executed |

If the application's package name is `com.qualcomm.automation.sample`, the full intent names are:

- `com.qualcomm.automation.sample.automation.PLAY`
- `com.qualcomm.automation.sample.automation.ASSERT`
- `com.qualcomm.automation.sample.automation.JSON`

---

## Intent Reference

### `automation.PLAY`

Executes an Action explicitly.

| Extra name | Type | Required? | Description |
|------------|------|-----------|-------------|
| `name` | `--es` (String) | **Required** | Name of the action to play, as defined in any dictionary. |
| `args` | `--es` (String) | Optional¹ | Parameters to pass to the hook. Requires `acceptsArguments=true` on the hook. See [Arguments format](#arguments-format) below. |
| `timeout` | `--el` (Long/Integer) | Optional | Time (ms) to wait for successful execution *before* the step. If not successful in time, the step times out. |
| `abortOnFail` | `--ez` (Boolean) | Optional | Whether to exit the application if the step fails. |

¹ Required if the hook's `requiresArguments=true`.

---

### `automation.ASSERT`

Executes an Assertion explicitly.

| Extra name | Type | Required? | Description |
|------------|------|-----------|-------------|
| `name` | `--es` (String) | **Required** | Name of the assertion to evaluate, as defined in any dictionary. |
| `args` | `--es` (String) | Optional¹ | Parameters to pass to the hook. Requires `acceptsArguments=true` on the hook. See [Arguments format](#arguments-format) below. |
| `duration` | `--el` (Long/Integer) | Optional | Time (ms) *after the first success* for which the assertion must hold true. If evaluation fails during this window, the assertion is considered failed. |
| `timeout` | `--el` (Long/Integer) | Optional | Time (ms) to wait for a successful evaluation *before* the step. If not successful in time (whether it could not execute or the evaluation failed), the step times out. |
| `abortOnFail` | `--ez` (Boolean) | Optional | Whether to exit the application if the step fails. |

¹ Required if the hook's `requiresArguments=true`.

---

### `automation.JSON`

Injects a JSON command to be parsed and executed in a single intent extra.

| Extra name | Type | Required? | Description |
|------------|------|-----------|-------------|
| `data` | `--es` (String) | **Required** | JSON object containing the step to execute. |

The JSON object has the following fields:

```json
{
  "play" / "assert": "...",
  "arguments": "...",
  "duration": ...,
  "timeout": ...,
  "abortOnFail": ...
}
```

| Field name | Type | Required? | Description |
|------------|------|-----------|-------------|
| `play` | String | Required¹ | Name of the action to play, as defined in any dictionary. |
| `assert` | String | Required¹ | Name of the assertion to evaluate, as defined in any dictionary. |
| `arguments` | String | Optional² | Parameters to pass to the hook. Requires `acceptsArguments=true` on the hook. See [Arguments format](#arguments-format) below. |
| `duration` | Integer | Optional³ | Time (ms) *after the first success* for which the assertion must hold true. |
| `timeout` | Integer | Optional | Time (ms) to wait for successful execution/evaluation *before* the step. |
| `abortOnFail` | Boolean | Optional | Whether to exit the application if the step fails. |

¹ Either `play` or `assert` is required — they are mutually exclusive. If both are present, `play` takes precedence.  
² Required if the hook's `requiresArguments=true`.  
³ Ignored when a `play` field is defined. Only applies to `assert` type commands.

---

## Arguments Format

The `args` intent extra (and the `arguments` field in `automation.JSON`) supports two formats:

### New format — `--key value` pairs (preferred)

```
"--key1 val1 --key2 val2"
```

Each `--key value` pair is parsed into a separate `ACL_Argument` entry (with `Key` and `Value` fields) inside the `ACL_Arguments` struct passed to the hook delegate. Up to 16 pairs are supported.

```shell
--es args "--speed 45"
```

The hook delegate receives:
- `HookArguments.Arguments[0].Key = "speed"`, `Value = "45"`

### Legacy format — plain string (deprecated)

```
"someValue"
```

A plain string without a `--` prefix is still accepted but deprecated. The entire string is stored under the key `"default"`:
- `HookArguments.Arguments[0].Key = "default"`, `Value = "someValue"`

> **Note**: Prefer the `--key value` format. The legacy format will produce a deprecation warning in the application log.

---

## Usage

1. Connect your device via adb.
2. Launch the target application normally, or via command line:
   ```shell
   adb shell am start com.qualcomm.automation.sample
   ```
3. Send commands using `adb shell am broadcast`:

#### Example — Action (new `--key value` format)

```shell
adb shell --% am broadcast -a com.qualcomm.automation.sample.automation.PLAY --es name "CUBE_enableRotation" --el timeout 5000 --ez abortOnFail true
```

#### Example — Action with arguments (new `--key value` format)

```shell
adb shell --% am broadcast -a com.qualcomm.automation.sample.automation.PLAY --es name "CUBE_setRotationSpeed" --es args "--speed 45" --el timeout 5000 --ez abortOnFail true
```

#### Example — Assertion (new `--key value` format)

```shell
adb shell --% am broadcast -a com.qualcomm.automation.sample.automation.ASSERT --es name "CUBE_ASSERT_isRotating" --es args "--expected true" --el duration 1000 --el timeout 5000 --ez abortOnFail true
```

#### Example — JSON (new `--key value` format)

```shell
adb shell --% am broadcast -a com.qualcomm.automation.sample.automation.JSON --es data '{ "play": "CUBE_setRotationSpeed", "arguments": "--speed 45", "timeout": 5000, "abortOnFail": true }'
```

4. Reports are generated in the output folder configured in the app's UTAH settings (see [Reporting Format](reporting-format.md)).

---

## Shell Escaping Note

Certain terminals pre-process input passed to `adb shell`, which can corrupt command formatting — particularly for complex data like JSON objects.

Use the appropriate escape mechanism for your shell:

| Shell | Escape mechanism |
|-------|-----------------|
| Windows PowerShell / CMD | `--% ` before the `am broadcast` arguments (as shown in the examples above) |
| Linux / macOS bash | No special escaping needed; use single quotes around JSON strings |

Failure to escape correctly can cause commands to not execute or arguments to be silently dropped.

---

## Related Documentation

- [Android Usage Guide](android-usage.md) — Full workflow for running tests on Android
- [JSON Format: Dictionary](json-format-dictionary.md) — Action and assertion name definitions
- [JSON Format: Timeline](json-format-timeline.md) — Timeline-based automation (alternative to command-line)
- [Reporting Format](reporting-format.md) — Report output format