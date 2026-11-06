# Godot GDScript Code Guidelines

This document is a guideline for best practices and common understanding when writing GDScript code in this project (e.g. Godot plugins/modules). It follows Godot's official [GDScript style guide](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_styleguide.html), with a few project-specific clarifications below. When there is a conflict between this guide and any of the official references, this guide takes precedence.

## Naming

| Type | Convention | Example |
| --- | --- | --- |
| File names | snake_case | `yaml_parser.gd` |
| Class names | PascalCase | `class_name YAMLParser` |
| Node names | PascalCase | `Camera3D`, `Player` |
| Functions | snake_case | `func load_level():` |
| Variables | snake_case | `var particle_effect` |
| Signals | snake_case | `signal door_opened` |
| Constants | CONSTANT_CASE | `const MAX_SPEED = 200` |
| Enum names | PascalCase | `enum Element` |
| Enum members | CONSTANT_CASE | `{EARTH, WATER, AIR, FIRE}` |

### File Names

Use snake_case for file names and PascalCase for class names.

This mirrors the convention used by C++ files in the Godot engine source, and avoids case-sensitivity issues when exporting from Windows to other platforms.

```gdscript
# This file should be saved as `yaml_parser.gd`.
class_name YAMLParser
extends Object
```

### Classes and Nodes

Use PascalCase for class/node names, including when loading them into a constant or variable. Use `class_name` whenever possible, so other scripts can easily reference and retrieve data from it.

```gdscript
class_name MyCustomCharacterBody3D
extends CharacterBody3D

const Weapon = preload("res://weapon.gd")
```

### Functions and Variables

Use snake_case for functions and variables, and prefix virtual methods, private functions, and private variables with an underscore.

```gdscript
var public_integer: int = 0
var _private_integer: int = 0

func my_public_function() -> void:
    print("This is public")

func _my_private_function() -> void:
    print("This is private by convention")
```

### Signals

Use snake_case and past tense for signal names:

```gdscript
signal door_opened
signal score_changed
```

### Constants

Use CONSTANT_CASE (all uppercase with underscores).

```gdscript
const CONST_VALUE = 200
```

### Enums

Use PascalCase for the enum name. Use CONSTANT_CASE for enum members. Write each enum member on its own line for readability and easier version control.

```gdscript
# DO
enum Element {
    EARTH,
    WATER,
    AIR,
    FIRE,
}

# DON'T
enum Element { EARTH, WATER, AIR, FIRE }
```

## Formatting

### Indentation

Use **spaces** instead of tabs for indentation (this is not the editor default).

Set this up in **Editor Settings > Text Editor > Behavior**.

### Blank Space

To keep your code clean and readable, follow these rules when using blank lines:

* Surround function and class definitions with two blank lines.
* Use one blank line inside functions to separate logical sections.

```gdscript
# DO: Proper use of blank lines
func heal(amount):
    health += amount
    health = min(health, max_health)
    health_changed.emit(health)

    do_other_stuff()


func take_damage(amount, effect = null):
    health -= amount
    health = max(0, health)
    health_changed.emit(health)

    do_other_stuff()


# DON'T: No spacing between functions or logic blocks
func heal(amount):
    health += amount
    health = min(health, max_health)
    health_changed.emit(health)
    do_other_stuff()
func take_damage(amount, effect = null):
    health -= amount
    health = max(0, health)
    health_changed.emit(health)
    do_other_stuff()
```

### Whitespace

To keep your code clean and readable:

* Always use one space around operators (`=`, `+`, etc.) and after commas.
* Avoid extra spaces inside brackets or parentheses.
* Exception: in single-line dictionaries, add a space after `{` and before `}` to distinguish them from arrays.

```gdscript
# DO: Proper whitespace usage
position.x = 5
position.y = target_position.y + 10
dict["key"] = 5
my_array = [4, 5, 6]
my_dictionary = { key = "value" }
print("foo")

# DON'T: Bad spacing and alignment
position.x=5
position.y = mpos.y+10
dict ["key"] = 5
myarray = [4,5,6]
my_dictionary = {key = "value"}
print ("foo")

# DON'T: Don't align code with spaces
x        = 100
y        = 100
velocity = 500
```

## Comments

Documentation comments start with `##`.

They must **immediately precede** the script member or annotation they document.

They are used for tooltips in the editor (e.g. for exported variables) and can be exported as XML for documentation generation.

Structure:

1. **Brief description** (no tag)
2. **Detailed description** (separated by a blank line)
3. **Tags**:
   * `@tutorial:` or `@tutorial(Title): URL`
   * `@deprecated:` (with optional reason)
   * `@experimental:` (with optional note)

### Variables

```gdscript
## Description of the variable.
var my_var
```

### Signals

```gdscript
## Description of the signal.
signal my_signal
```

### Enums

```gdscript
## This is a description of the below enum.
enum MyEnum {
    ## Description of the enum value.
    VALUE_ONE,
    ## Another value.
    VALUE_TWO
}
```

### Constants

```gdscript
## Description of the constant.
const MY_CONST = 42
```

### Functions

```gdscript
## Description of the function.
func my_function():
    pass
```

## Language-Specific Features and Good Practices

### Code Order

Organize GDScript code in this order, placing public members before private ones:

```python
01. @tool, @icon, @static_unload
02. class_name
03. extends
04. ## doc comment

05. signals
06. enums
07. constants
08. static variables
09. @export variables
10. remaining regular variables
11. @onready variables

12. _static_init()
13. remaining static methods
14. overridden built-in virtual methods:
    1. _init()
    2. _enter_tree()
    3. _ready()
    4. _process()
    5. _physics_process()
    6. remaining virtual methods
15. overridden custom methods
16. remaining methods
17. inner classes
```

### Static Typing

Static typing is mandatory when contributing scripts. It has several benefits:

1. **Catch errors early** — type mismatches are caught at compile time, reducing runtime bugs and crashes.
2. **Better editor support** — improves autocompletion, tooltips, and documentation in the Godot editor.
3. **Improved code clarity** — makes code more self-documenting, easier to read, and easier to maintain.
4. **Performance benefits** — typed code can be optimized better by the engine, especially in performance-critical areas.
5. **Team collaboration** — makes it easier for teams to understand and work with each other's code.

```gdscript
# Basic types
var health: int = 100
var speed: float = 200.0
var is_alive: bool = true
var player_name: String = "Hero"
var position: Vector2 = Vector2.ZERO
var direction: Vector3 = Vector3(1, 0, 0)
var inventory: Array[String] = []
var scores: Array[int] = [10, 20, 30]
var config: Dictionary = { "volume": 0.8 }
var dict: Dictionary = {}

# Nodes
@onready var sprite: Sprite2D = $Sprite2D
@onready var camera: Camera2D = $Camera2D

# Constants
const MAX_HEALTH: int = 100
const DEFAULT_NAME: String = "Player"

# Enums
enum Element {
    EARTH,
    WATER,
    FIRE,
    AIR,
}

# Signals
signal health_changed(new_health: int)

# Loop variables
for i: int in range(10):
    print(i)

for item: String in inventory:
    print(item)

# Callables - lambdas
var callback: Callable = func(x: int) -> int:
    return x * 2
```

### Export Properties

Use the `@export` property whenever a variable needs to be editable in the editor. Always provide a group for it with `@export_group(...)`.

If you want to further organize properties, use `@export_subgroup("Extra Properties")` or `@export_category("Main Category")`.

```gdscript
@export_group("My Properties")
@export var custom_string: String = ""
@export var flag: bool = false
```

## Other Resources

* [GDScript style guide](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_styleguide.html)
* [GDScript documentation comments](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_documentation_comments.html)
* [GDScript static typing](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/static_typing.html)
* [GDScript exported properties](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_exports.html)
* [PEP 8 – Style Guide for Python Code](https://peps.python.org/pep-0008/)