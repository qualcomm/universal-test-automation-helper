# Python Code Guidelines

This document is a guideline for best practices and common understanding when writing Python scripts in this project (e.g. build/release tooling and sample test-resource scripts). It follows [PEP 8](https://peps.python.org/pep-0008/) and [PEP 257](https://peps.python.org/pep-0257/) (docstrings), with a few project-specific clarifications below. When there is a conflict between this guide and the official references, this guide takes precedence.

## Naming

### Files and Modules

Module (file) names use `snake_case` with a `.py` extension, and should be short and descriptive.

```
/* DO */
config_reader.py
launch_test.py
/* DON'T */
ConfigReader.py
```

### Classes

Class names use PascalCase (CapWords).

```python
# DO
class AutomationConfig:
    ...

# DON'T
class automation_config:
    ...
```

### Functions and Methods

Function and method names use `snake_case`, and are typically verbs or verb phrases.

```python
# DO
def load_config():
    ...

def is_app_installed(app_name):
    ...
```

Functions that return a boolean should read as a yes/no question (`is_...`, `has_...`, `should_...`).

### Variables

Variables use `snake_case`.

```python
# DO
bundle_package_name, activity = config.get_app_info(app_variant)
# DON'T
bundlePackageName, Activity = config.get_app_info(app_variant)
```

### Constants

Module-level constants use `CONSTANT_CASE`.

```python
DEFAULT_TIMEOUT_SECONDS = 30
```

### Private / Internal Members

Prefix an attribute or method with a single leading underscore (`_name`) to indicate it is internal/non-public, matching the convention already used in this codebase:

```python
# DO
self._repository_folder = os.path.join("..")
self._release_version = release_version

def _internal_helper(self):
    ...
```

## Formatting

### Indentation

Use 4 spaces per indentation level. Never mix tabs and spaces.

### Blank Lines

Surround top-level function and class definitions with two blank lines. Use a single blank line to separate logical sections inside a function or method.

```python
def read_file(self, path):
    with open(path, 'r', encoding='utf-8') as f:
        return f.readlines()


def write_file(self, path, lines):
    with open(path, 'w', encoding='utf-8') as f:
        f.writelines(lines)
```

### Imports

Keep imports at the top of the file, one import per line, grouped in this order with a blank line between groups: standard library, third-party, then local/project modules.

```python
# DO
import os
import sys
import time

import grant_permissions
```

### String Formatting

Prefer f-strings for interpolated strings.

```python
# DO
print(f"Failed to find \"{bundle_package_name}\" app.")
# DON'T
print("Failed to find \"" + bundle_package_name + "\" app.")
```

### Section Dividers

For scripts with many related methods grouped by subsystem (e.g. one method per platform/plugin being updated), a short comment divider is an acceptable way to visually group them, matching the existing convention in this codebase:

```python
# ── Unity ──────────────────────────────────────────────────────────────

def update_unity_automation_package(self):
    ...
```

## Comments

Use a `#` comment directly above the code it describes, explaining *why* something is done, not restating *what* the code already makes clear.

```python
# DO
# Search for config_reader.py in parent directories
current_dir = os.path.dirname(os.path.abspath(__file__))

# DON'T
# set current_dir
current_dir = os.path.dirname(os.path.abspath(__file__))
```

A short one-line `#` comment immediately above a function definition is an acceptable lightweight alternative to a full docstring for simple/internal helper functions, matching the existing convention in this codebase:

```python
# Get the automation root path on the Android device
def get_automation_root_path(self):
    ...
```

### Docstrings

For functions/methods whose behavior is not obvious from the name and a one-line comment, use a [PEP 257](https://peps.python.org/pep-0257/)-style docstring instead:

```python
def update_define(self, file, var, value):
    """Replace a #define macro value."""
    ...

def update_json_file(self, path, updates: dict):
    """Load a JSON file, apply key→value updates, and write it back.
    Keys support '/' notation for nested fields (e.g. 'dependencies/my-package').
    """
    ...
```

`TODO` comments should include enough context to be actionable:

```python
# TODO: Replace os.system calls with subprocess.run for better error handling.
```

## Language-Specific Features and Good Practices

### Type Hints

Use type hints for function signatures where the return type or parameter types are not obvious, especially for public/reusable functions:

```python
def is_valid_release(self) -> bool:
    ...
```

### Argument Parsing

Use the standard library's `argparse` for command-line scripts, with a clear `description` and per-argument `help` text:

```python
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description='Update release version across all plugins.')
    parser.add_argument('release_version', type=str, help='Release version (e.g. X.X.X).')
    args = parser.parse_args()
```

### Script Entry Points

Guard script-execution logic with `if __name__ == "__main__":` so the module can also be safely imported elsewhere without side effects.

### File Path Handling

Use `os.path.join(...)` (or `pathlib`) to build file paths instead of manual string concatenation, so scripts remain portable across operating systems.

```python
# DO
path = os.path.join(self._repository_folder, "Plugins", "Unity", "package.json")
# DON'T
path = self._repository_folder + "/Plugins/Unity/package.json"
```

### Error Handling

Prefer explicit, narrow exception handling over bare `except:`. Catch only the exception types you expect and provide a fallback or clear error message:

```python
try:
    return str_to_bool(element.text)
except (ValueError, AttributeError):
    return False
```

Use `warnings.warn(...)` for non-fatal conditions the caller should be aware of but that shouldn't stop execution (e.g. a missing optional file), matching the existing convention in this codebase.

### Boolean Coercion Helpers

When parsing boolean-like values from external input (e.g. XML/JSON config), use a small dedicated helper function rather than repeating ad hoc string comparisons inline:

```python
def str_to_bool(value):
    if value is None:
        return False
    return value.lower() in ('true', '1', 'yes', 'on')
```

## Other Resources

* [PEP 8 – Style Guide for Python Code](https://peps.python.org/pep-0008/)
* [PEP 257 – Docstring Conventions](https://peps.python.org/pep-0257/)
* [Google Python Style Guide](https://google.github.io/styleguide/pyguide.html)