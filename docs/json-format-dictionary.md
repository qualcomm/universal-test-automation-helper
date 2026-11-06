# JSON Format: Dictionary (UTAH)

A Dictionary file describes a set of available actions and assertions that can be referenced in [Timeline](json-format-timeline.md) files.

---

## Top-Level Structure

```json
{
  "metadata": { ... },
  "actions": [ ... ],
  "assertions": [ ... ]
}
```

| Field | Description |
|-------|-------------|
| `metadata` | Describes the contents of the dictionary |
| `actions` | Lists the available actions, with descriptions and hooks |
| `assertions` | Lists the available assertions, with descriptions and hooks |

---

## `metadata`

Describes the contents of a particular dictionary.

```json
{
  "metadata": {
    "name": "Spinning Cube",
    "description": "Interaction with the sample spinning cube.",
    "formatVersion": 2
  }
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name of the dictionary, used by automation tools and logging |
| `description` | String | Description of the purpose of the dictionary |
| `formatVersion` | Integer | Automation format version, used to determine compatibility with the application |

---

## `actions`

Lists the available actions, providing descriptions and hooks.

Each action is defined as follows:

```json
{
  "name": "CUBE_setRotationSpeed",
  "description": "Sets the cube rotation speed.",
  "descriptionArgs": "float: Rotation speed in degrees per second",
  "acceptsArguments": true,
  "requiresArguments": true,
  "supportedApps": [ ... ],
  "hook": { ... }
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name of the action, as it should appear in timelines |
| `description` | String | Describes what the action does |
| `descriptionArgs` | String | Describes the arguments that may be provided in the timeline |
| `acceptsArguments` | Boolean | `true`: arguments may be provided in the timeline. `false`: arguments may not be provided (requires `requiresArguments=false`) |
| `requiresArguments` | Boolean | `true`: arguments must be provided in the timeline (requires `acceptsArguments=true`). `false`: arguments are not required |
| `supportedApps` | Array | List of apps that support this action (see [`supportedApps`](#supportedapps)) |
| `hook` | Object | Link to the internal function that will execute the action (see [`hook`](#hook)) |

---

## `assertions`

Lists the available assertions, providing descriptions and hooks.

Each assertion is defined as follows:

```json
{
  "name": "CUBE_ASSERT_isRotating",
  "description": "Checks if the cube is currently rotating.",
  "descriptionArgs": "bool: Expected rotation state (true/false)",
  "descriptionPass": "The cube rotation state matches the expected value.",
  "acceptsArguments": true,
  "requiresArguments": true,
  "supportedApps": [ ... ],
  "hook": { ... }
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name of the assertion, as it should appear in timelines |
| `description` | String | Describes what the assertion checks |
| `descriptionArgs` | String | Describes the arguments that may be provided in the timeline |
| `descriptionPass` | String | Describes the conditions under which the assertion passes |
| `acceptsArguments` | Boolean | `true`: arguments may be provided in the timeline. `false`: arguments may not be provided (requires `requiresArguments=false`) |
| `requiresArguments` | Boolean | `true`: arguments must be provided in the timeline (requires `acceptsArguments=true`). `false`: arguments are not required |
| `supportedApps` | Array | List of apps that support this assertion (see [`supportedApps`](#supportedapps)) |
| `hook` | Object | Link to the internal function that will execute the assertion (see [`hook`](#hook)) |

---

## `supportedApps`

Lists the apps that support a given action or assertion. If the array is empty, no compatibility checks are performed.

If the running app is not listed, or does not meet the minimum version requirement, the step is **skipped** when used in a timeline.

```json
{
  "name": "com.qualcomm.automation.sample.unity",
  "minAppVersion": {
    "major": 0,
    "minor": 1,
    "build": 0,
    "revision": 0
  }
}
```

| Field | Type | Description |
|-------|------|-------------|
| `name` | String | Name (or app ID) of the app, as defined internally by the application |
| `minAppVersion` | Object | Minimum app version from which the hook is supported, defined with four integers: `major`, `minor`, `build`, `revision`. Non-numeric characters in the running app version are ignored (e.g., `v1.0.0-b3` → `1.0.0.3`; `v0.1.3a5` → `0.1.35`) |

---

## `hook`

Links to the internal function that will be executed when the action or assertion is triggered.

```json
{
  "controller": "spinning cube",
  "type": "setRotationEnabled",
  "arguments": "--enabled true"
}
```

| Field | Type | Description |
|-------|------|-------------|
| `controller` | String | Name of the internal controller that contains the hook, as defined within the application |
| `type` | String | Name of the function type that will handle the hook, as defined within the controller |
| `arguments` | String | (Optional) Default parameters for the hook, merged with any per-step `arguments` override from the timeline. If `requiresArguments=true`, this field should be omitted — it will be overridden by the value provided in the timeline. See [Arguments format](#arguments-format) below |

---

## Arguments Format

The `arguments` field (both in hook definitions and in timeline step overrides) supports two formats:

### New format — `--key value` pairs (preferred)

```
"--key1 val1 --key2 val2"
```

Each `--key value` pair is parsed into a separate `ACL_Argument` entry (with `Key` and `Value` fields) inside the `ACL_Arguments` struct passed to the hook delegate. Up to 16 pairs are supported.

```json
{ "arguments": "--speed 45" }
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

> **Note**: Prefer the `--key value` format for new dictionaries. The legacy format will produce a deprecation warning in the application log.

---

## Full Example

```json
{
  "metadata": {
    "name": "Spinning Cube",
    "description": "Interaction with the sample spinning cube.",
    "formatVersion": 2
  },
  "actions": [
    {
      "name": "CUBE_enableRotation",
      "description": "Enables cube rotation.",
      "acceptsArguments": false,
      "requiresArguments": false,
      "supportedApps": [
        {
          "name": "com.qualcomm.automation.sample.unity",
          "minAppVersion": {"major": 0, "minor": 1, "build": 0, "revision": 0}
        }
      ],
      "hook": {
        "controller": "spinning cube",
        "type": "setRotationEnabled",
        "arguments": "true"
      }
    },
    {
      "name": "CUBE_setRotationSpeed",
      "description": "Sets the cube rotation speed.",
      "descriptionArgs": "float: Rotation speed in degrees per second",
      "acceptsArguments": true,
      "requiresArguments": true,
      "supportedApps": [
        {
          "name": "com.qualcomm.automation.sample.unity",
          "minAppVersion": {"major": 0, "minor": 1, "build": 0, "revision": 0}
        }
      ],
      "hook": {
        "controller": "spinning cube",
        "type": "setRotationSpeed"
      }
    }
  ],
  "assertions": [
    {
      "name": "CUBE_ASSERT_isRotating",
      "description": "Checks if the cube is currently rotating.",
      "descriptionArgs": "bool: Expected rotation state (true/false)",
      "descriptionPass": "The cube rotation state matches the expected value.",
      "acceptsArguments": true,
      "requiresArguments": true,
      "supportedApps": [
        {
          "name": "com.qualcomm.automation.sample.unity",
          "minAppVersion": {"major": 0, "minor": 1, "build": 0, "revision": 0}
        }
      ],
      "hook": {
        "controller": "spinning cube",
        "type": "isRotating"
      }
    }
  ]
}
```

---

## Related Documentation

- [JSON Format: Timeline](json-format-timeline.md) — How to reference dictionary actions and assertions in a timeline
- [Architecture](architecture.md) — How dictionaries fit into the overall system
- [Reporting Format](reporting-format.md) — How assertion results are reported