# Reporting Format (UTAH)

UTAH produces three report types per automation run, all in **CSV format** with a developer-defined separator (comma or semicolon).

| Report type | Quantity per run | Named after | Primary audience |
|-------------|-----------------|-------------|-----------------|
| Performance Report | 1 (per timeline) | Timeline name | QA / KPI analysis |
| Test Report | 1 per sequence | Sequence name | QA / pass-fail determination |
| Automation Report | 1 per sequence | Sequence name | Developers / debug |

---

## Performance Report

A Performance Report logs the performance of the application during its execution, reporting data such as framerate, frame times, memory consumption, and hardware utilization.

- **One** performance report is generated per automation run.
- Named after the **Timeline**.
- Not separated into sub-sequences.

The Performance Report is analogous to a log aimed at extracting KPIs.

### When is a Performance Report successful?

Success depends on the application's requirements — for example, a minimum FPS, sustained performance over time, or a maximum memory consumption threshold.

---

## Test Report

A Test Report records the result of the Assertions executed during a test. Only steps defined with the `assert` keyword in the timeline are reported (provided they are compatible with the running application). Intermediary action steps are not included.

- **One** test report is generated per sub-sequence inside a timeline.
- Named after the **sequence**.

The Test Report is the primary report for determining whether a test run was successful.

### Status field

| Status | Step type | Description | Timeline condition |
|--------|-----------|-------------|-------------------|
| `WAITING` | Mandatory (1)* | Waiting to be executed for the first time, or waiting for a condition to begin normal execution | — |
| `EXECUTING` | Optional (2) | The step is currently being executed and may be stopped manually | `"duration"` value specified |
| `DELAYING` | Optional (3)* | The step is introducing a delay after execution | `"delay"` value specified |
| `COMPLETED` | Mandatory (4) | The step has completed execution | — |
| `TIMEOUT` | Mandatory (4)* | The step has timed out | `"timeout"` value specified |

**Status lifecycle**: `WAITING` → (`EXECUTING`) → (`DELAYING`) → `COMPLETED` / `TIMEOUT`

*Pure Delay steps follow a simplified lifecycle: `DELAYING` → `COMPLETED`

### Result field

| Result | Description |
|--------|-------------|
| `PASSED` | The check passed and is considered a success |
| `FAILED` | The check did not pass and is considered a failure. Additional details may be in the Comments field |
| `ERROR` | The check did not execute correctly and is considered a failure. Additional details may be in the Comments field |

### When is a Test Report PASSED?

A Test Report is considered **Passed** if, for every entry reported:

1. `Result` is `PASSED`
2. `Status` is `COMPLETED` or `DELAYING`

> **Note**: An empty report (no `assert` steps defined) may be considered successful.

### When is a Test Report FAILED?

A Test Report is considered **Failed** if, for any entry reported:

- `Result` is `FAILED` or `ERROR`, **or**
- `Result` is `PASSED` but `Status` is not `COMPLETED` or `DELAYING`

---

## Automation Report

An Automation Report logs the execution of **all** steps during a test (actions, assertions, and delays), provided they are compatible with the running application.

- **One** automation report is generated per sub-sequence inside a timeline.
- Named after the **sequence**.

The Automation Report is analogous to a debug log intended primarily for developers to diagnose test failures. Correctness of the report can still be verified.

### Status field

| Status | Step type | Description | Timeline condition |
|--------|-----------|-------------|-------------------|
| `WAITING` | Mandatory (1)* | Waiting to be executed for the first time, or waiting for a condition to begin normal execution | — |
| `EXECUTING` | Optional (2) | The step is currently being executed and may be stopped manually | `"duration"` value specified |
| `DELAYING` | Optional (3)* | The step is introducing a delay after execution | `"delay"` value specified |
| `COMPLETED` | Mandatory (4)* | The step has completed execution | — |
| `TIMEOUT` | Mandatory (4)* | The step has timed out | `"timeout"` value specified |

**Status lifecycle**: `WAITING` → (`EXECUTING`) → (`DELAYING`) → `COMPLETED` / `TIMEOUT`

*Pure Delay steps follow a simplified lifecycle: `DELAYING` → `COMPLETED`

### Result field

| Result | Description |
|--------|-------------|
| `PENDING` | The step is pending execution |
| `EXECUTED` | The step was executed correctly |
| `FAILURE_GENERIC` | The step failed for unspecified reasons |
| `FAILURE_PARSE_ARGUMENTS` | The step failed because one or more arguments are incorrectly formatted |
| `FAILURE_INVALID_ARGUMENTS` | The step failed because one or more arguments do not satisfy the test criteria |
| `FAILURE_CONDITIONS_NOT_MET` | The application cannot perform the requested action at this time — one or more required conditions were not met. The step was not executed |
| `ERROR` | The step failed due to an unhandled exception |

### When is an Automation Report correct?

An Automation Report is considered **correct** if, for every step reported (per ID):

1. The first entry has `Status: WAITING` and `Result: PENDING`
2. The last entry has `Status: COMPLETED` and `Result: EXECUTED`
   - The `COMPLETED`/`EXECUTED` combination may be absent and still correct if the step intentionally closes the application
3. Intermediary entries do not affect these criteria, as long as the Status lifecycle is respected

Any other case can be inferred to be a failure.

---

## Related Documentation

- [JSON Format: Timeline](json-format-timeline.md) — How `assert` and `play` steps are defined
- [JSON Format: Dictionary](json-format-dictionary.md) — Action and assertion definitions
- [Android Usage Guide](android-usage.md) — How to retrieve reports from a device