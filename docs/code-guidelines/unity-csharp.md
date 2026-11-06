# Unity C# Code Guidelines

This document is a guideline for best practices and common understanding when writing Unity C# code in this project (e.g. Unity plugins/modules). It follows the [coding conventions](https://learn.microsoft.com/en-us/dotnet/csharp/fundamentals/coding-style/coding-conventions) established by Microsoft and reinforced by [Unity's own recommendations](https://blog.unity.com/technology/clean-up-your-code-how-to-create-your-own-c-code-style), with a few project-specific clarifications below. [This example style guide](https://github.com/thomasjacobsen-unity/Unity-Code-Style-Guide) provided by Unity is a good practical reference. When there is a conflict between this guide and any of the official references, this guide takes precedence.

## Naming

* Use Pascal case (e.g. `ExamplePlayerController`, `MaxHealth`, etc.) unless noted otherwise.
* Use camel case (e.g. `examplePlayerController`, `maxHealth`, etc.) for local/private variables and parameters.
* Avoid snake case, kebab case, and Hungarian notation.
* If you have a `MonoBehaviour` in a file, the source file name must match the class name.

### Namespaces

* Pascal case, without special symbols or underscores.
* Add a `using` line at the top to avoid typing the namespace repeatedly.
* Create sub-namespaces with the dot (`.`) operator, e.g. `MyApplication.GameFlow`, `MyApplication.AI`, etc.

Use a top-level namespace for your plugin's runtime code (e.g. `MyProject`), and a dedicated sub-namespace for samples (e.g. `MyProject.Samples`).

### Enums

Use a singular type name, with no prefix or suffix.

```csharp
public enum Direction
{
    North,
    South,
    East,
    West,
}
```

Flags enums use a plural type name, no prefix or suffix, and column-alignment for the binary values:

```csharp
[Flags]
public enum AttackModes
{
    //                       Decimal // Binary
    None = 0,             // 000000
    Melee = 1,            // 000001
    Ranged = 2,           // 000010
    Special = 4,          // 000100
    MeleeAndSpecial = Melee | Special // 000101
}
```

### Interfaces

Name interfaces with adjective phrases and use the `I` prefix.

```csharp
public interface IDamageable
{
    string damageTypeName { get; }
    float damageValue { get; }

    bool ApplyDamage(string description, float damage, int numberOfHits);
}
```

### Classes and Structs

* Name them with nouns or noun phrases.
* Avoid prefixes.
* One `MonoBehaviour` per file. If a file has a `MonoBehaviour`, the source file name must match.

### Fields

* Avoid special characters (backslashes, symbols, Unicode characters); these can interfere with command line tools.
* Use nouns for names, but prefix booleans with a verb.
* Use meaningful, searchable, pronounceable names. Don't abbreviate (unless it's math).
* Use Pascal case for public fields. Use camel case for private variables.
* Add an underscore (`_`) in front of private fields to differentiate from local variables.
* You can alternatively use more explicit prefixes: `m_` = member variable, `s_` = static, `k_` = const.
* Specify (or omit) the default access modifier; just be consistent with your style guide.

```csharp
private int _elapsedTimeInDays;

// Use [SerializeField] to display a private field in the Inspector.
// Booleans ask a question that can be answered true or false.
[SerializeField] private bool _isPlayerDead;
```

### Properties

* Preferable to a public field.
* Pascal case, without special characters.
* Use expression-bodied properties to shorten, but choose your preferred format — e.g. use expression-bodied for read-only properties but `{ get; set; }` for everything else.
* Use the Auto-Implemented Property for a public property without a backing field.

```csharp
// the private backing field
private int _maxHealth;

// read-only, returns backing field
public int MaxHealthReadOnly => _maxHealth;

// explicitly implementing getter and setter
public int MaxHealth
{
    get => _maxHealth;
    set => _maxHealth = value;
}

// auto-implemented property without backing field
public string DescriptionName { get; set; } = "Fireball";
```

### Events

* Name with a verb phrase.
* Present participle means "before" and past participle means "after."
* Use `System.Action` delegate for most events (can take 0 to 16 parameters).
* Define a custom `EventArgs` only if necessary (either `System.EventArgs` or a custom struct).
* OR alternatively, use `System.EventHandler`; choose one and apply consistently.
* Choose a naming scheme for events, event handling methods (subscriber/observer), and event raising methods (publisher/subject), e.g. event/action = `OpeningDoor`, event raising method = `OnDoorOpened`, event handling method = `MySubject_DoorOpened`.

```csharp
// event before
public event Action OpeningDoor;
// event after
public event Action DoorOpened;

public event Action<int> PointsScored;

// This is an event raising method, e.g. OnDoorOpened, OnPointsScored, etc.
public void OnPointsScored(int points)
{
    PointsScored?.Invoke(points);
}
```

### Methods

Start a method name with a verb or verb phrase to show an action. Parameter names are camel case. Methods that return `bool` should read as a question.

```csharp
// Methods start with a verb.
public void SetInitialPosition(float x, float y, float z)
{
    transform.position = new Vector3(x, y, z);
}

// Methods ask a question when they return bool.
public bool IsNewPosition(Vector3 newPosition)
{
    return (transform.position == newPosition);
}
```

## Formatting

* Use Allman style (opening curly braces on a new line).
* Use a single space before flow control conditions, e.g. `while (x == y)`.
* Avoid spaces inside brackets, e.g. `x = dataArray[index]`.
* Use a single space after a comma between function arguments.
* Don't add a space after the parenthesis and function arguments, e.g. `CollectItem(myObject, 0, 1);`
* Don't use spaces between a function name and parenthesis, e.g. `DropPowerUp(myPrefab, 0, 1);`
* Use vertical spacing (extra blank line) for visual separation.
* Keep `using` lines at the top of your file. Remove unused lines.

```csharp
using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using System;
```

### Braces

Keep braces for clarity when using single-line statements, or avoid single-line statements entirely for debuggability. Always keep braces in nested multi-line statements.

```csharp
// This single-line statement keeps the braces...
for (int i = 0; i < 100; i++) { DoSomething(i); }

// ... but this is more debuggable. You can set a breakpoint on the clause.
for (int i = 0; i < 100; i++)
{
    DoSomething(i);
}

// Don't remove the braces here.
for (int i = 0; i < 10; i++)
{
    for (int j = 0; j < 10; j++)
    {
        DoSomething(j);
    }
}
```

### Switch Statements

The formatting can vary. Select one for your style guide and follow it consistently. This example indents each case and the `break` underneath:

```csharp
switch (someExpression)
{
    case 0:
        // ..
        break;
    case 1:
        // ..
        break;
}
```

### Var

Use `var` if it helps readability, especially with long type names. Avoid `var` if it makes the type ambiguous.

```csharp
var powerUps = new List<PlayerStats>();
var dict = new Dictionary<string, List<GameObject>>();
```

## Comments

* Rather than simply answering "what" or "how," comments should tell us "why."
* Use the `//` comment to keep the explanation next to the logic.
* Use a `Tooltip` instead of a comment for serialized fields.
* Avoid Regions. They encourage large class sizes. Collapsed code is more difficult to read.
* Use a link to an external reference for legal information or licensing to save space.
* Use a summary XML tag in front of public methods or functions for output documentation/IntelliSense.

```csharp
/* DO */
// Opens the door
// and lets someone in.
void OpenDoorAndLetSomeoneIn();

/* DON'T */
/* Opens the door
 * and lets someone in.*/
void OpenDoorAndLetSomeoneIn();
```

### Documentation Comments

* XML documentation starts with `///`.
* Document all publicly visible types and their public members.
* Types and members need to have at least the `<summary>` tag.
* Do not use "I", "we", or "our" when documenting.
* Reference existing documentation using the `href` attribute for websites, and `cref` attribute for code references.
* Explain each type, member, method, etc. thoroughly and with full sentences.
* Use verbs like 'Set' or 'Get' instead of 'Sets' or 'Gets'.
* Return values should just describe the returned value, e.g. `<returns>The name of the saved anchor</returns>`.
* Subject/object of the property summary should resemble the "X that does Y" format.
* See the [recommended XML tags](https://learn.microsoft.com/en-us/dotnet/csharp/language-reference/xmldoc/recommended-tags) for more tags and attributes.

```csharp
/// <summary>
/// Saves a tracked spatial anchor with a given name to local storage.
/// </summary>
/// <param name="anchor">The tracked <a href="https://docs.unity3d.com/Packages/com.unity.xr.arfoundation@4.2/api/UnityEngine.XR.ARFoundation.ARAnchor.html">ARAnchor</a>
/// that should be saved and persisted to local storage.</param>
/// <param name="anchorName">The name as a string under which the tracked anchor should be saved for later reference.</param>
/// <param name="onSavedCallback">(Optional) A callback delegate with a bool parameter that can be defined to be triggered if the saving was successful or not.</param>
/// <example>
/// <code>
/// _anchorStore.SaveAnchor(anchor, "SpawnPoint", success =>
/// {
///     Debug.Log("Saved anchor: " + success);
/// });
/// </code>
/// </example>
public void SaveAnchor(ARAnchor anchor, string anchorName, Action<bool> onSavedCallback = null)
{
    //...
}
```

## Language-Specific Features and Good Practices

### Setup

Add an `.editorconfig` file at the root of your Unity project to enforce these settings automatically across editors and IDEs. If using Rider, also make sure the *Serialized Field Naming Rules Style* is set to *UpperCamelCase* (found under *Settings > Languages & Frameworks > Unity Engine*).

### Serialized Fields

Use `[SerializeField]` to display a private field in the Inspector. Use `[Range(min, max)]` to limit values and create a slider. Use `[Tooltip("...")]` to document a serialized field — it can replace a comment and double as in-editor documentation.

```csharp
[SerializeField] private PlayerStats _stats;

[Range(0f, 1f)] [SerializeField] private float _rangedStat;

[Tooltip("This is another statistic for the player.")]
[SerializeField] private float _anotherStat;
```

### Serializable Data Types

Define serializable helper structs/classes to group related data in the Inspector:

```csharp
[Serializable]
public struct PlayerStats
{
    public int MovementSpeed;
    public int HitPoints;
    public bool HasHealthPotion;
}
```

### Editor Component Icons

If your project provides custom `MonoBehaviour` components with a dedicated project icon:

1. Locate the script asset in the project.
2. In the Inspector, click the script icon and select **Other**.
3. Select your project's custom icon asset.
4. Verify the icon is displayed correctly on the script and its instances.

## Other Resources

* [C++ Code Guidelines](cpp.md) — for any native/C++ code used alongside Unity plugins.
* [Microsoft C# Coding Conventions](https://learn.microsoft.com/en-us/dotnet/csharp/fundamentals/coding-style/coding-conventions)
* [Unity: Clean Up Your Code](https://blog.unity.com/technology/clean-up-your-code-how-to-create-your-own-c-code-style)
* [Unity Code Style Guide (example repository)](https://github.com/thomasjacobsen-unity/Unity-Code-Style-Guide)