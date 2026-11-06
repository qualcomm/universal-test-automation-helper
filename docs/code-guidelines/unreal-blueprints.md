# Unreal Blueprints Guidelines

This document is a guideline for best practices and common understanding when developing Blueprint code in this project (e.g. Unreal Engine plugins/modules). It extends the [Recommended Asset Naming Conventions](https://dev.epicgames.com/documentation/en-us/unreal-engine/recommended-asset-naming-conventions-in-unreal-engine-projects) established by Epic Games, with a few project-specific clarifications below. When there is a conflict between this guide and the official reference, this guide takes precedence.

## Naming

Names must describe the purpose of the object they represent and avoid abbreviations, with the exception of widely used ones (e.g. `XR`).

Names should aim to strike a balance between brevity and clarity. Single-letter variables are to be avoided.

### Assets

The naming conventions below extend the [standard asset naming](https://dev.epicgames.com/documentation/en-us/unreal-engine/recommended-asset-naming-conventions-in-unreal-engine-projects) established by Epic Games.

![Asset naming pattern](../images/unreal-blueprints/assets.jpg)

Assets use PascalCase and follow this pattern:

```
[AssetTypePrefix][ProjectPrefix][AssetName]_[Descriptor]_[OptionalVariantLetterOrNumber]
```

* `AssetTypePrefix` identifies the type of asset, followed by `_` — see the table below.
* `ProjectPrefix` is optionally used to identify assets that include a custom implementation specific to your project/plugin.
* `AssetName` is the descriptive name of the asset. Children of a Blueprint class must keep the same prefixes.
* `Descriptor` provides additional context about how the asset is used.
* `OptionalVariantLetterOrNumber` optionally differentiates between multiple versions or variations of an asset.

### Asset Prefixes and Suffixes

The table below extends Epic's standard for the most common asset types.

| Blueprint Type | Prefix | Suffix |
| --- | --- | --- |
| Material | `M_` | ∅ |
| Material Instance | `MI_` | ∅ |
| Material Function | `MF_` | ∅ |
| Physics Asset | `PHYS_` | ∅ |
| Skeletal Mesh | `SK_` | ∅ |
| Skeleton | `SKEL_` | ∅ |
| Static Mesh | `SM_` | ∅ |
| Texture | `T_` | ∅ |
| Sprite | `SPR_` | ∅ |
| Game Instance | `GI_` | ∅ |
| Game Mode | `GM_` | ∅ |
| Actor Component | `AC_` | ∅ |
| Blueprint Interface | `BI_` | ∅ |
| Data Asset | `D_` | ∅ |
| Enum | `E_` | ∅ |
| Structure | `F_` | ∅ |
| Widget Blueprint | `WBP_` | ∅ |
| Persistent Level | ∅ | `_PL` |
| Sublevel | ∅ | ∅ |
| Other Blueprints | `BP_` | ∅ |

### Functions, Events and Macros

Functions, events, event graphs, and macros are verbs and use PascalCase.

### Variables

Variables use PascalCase. Member variables don't use any additional prefixes or suffixes, with the exception of boolean variables, which always use the `b` prefix.

Local variables, used within the function scope, use the `L_` prefix.

The name should describe the value stored, and boolean names should read as a question or confirmation of an action.

```
/* Member variables */
[FName]    TagComponent
[Float]    DelayStart
[Boolean]  bIsEnable
[Boolean]  bHasDelay
[Boolean]  bAutoActivate
[Boolean]  bSpawnVolume

/* Local variables */
[FName]    L_TagComponent
[Float]    L_DelayStart
[Boolean]  L_bIsEnable
```

### Parameters

Parameters use PascalCase. If the parameter is passed by reference use the `Out` prefix; otherwise use the `In` prefix.

```
[Boolean] InIsEnable
[Actor]   OutActor
```

### Dispatchers

Dispatchers use PascalCase names with an `On` prefix.

## Formatting

Avoid visual "spaghetti" by minimizing wire crossings as much as possible. Achieve this by caching values, using reroute nodes, or distributing logic across different functions or macros.

Instead of using a function's result in multiple places, cache the return value in a variable and reuse it in subsequent nodes.

![Flow control: cache values instead of repeating a function call](../images/unreal-blueprints/flow_control_dont.jpg)
![Flow control: cache the result once and reuse it](../images/unreal-blueprints/flow_control_do.jpg)

Keep nodes aligned with one another for clarity. Select the nodes you wish to align and press `Q` to align them.

![Node alignment: unaligned nodes](../images/unreal-blueprints/aligment_dont.jpg)
![Node alignment: aligned nodes](../images/unreal-blueprints/aligment_do.jpg)

Do not use macros, except for reusable, collapsed nodes.

Preferably do not create new custom events. Limit event usage to default engine events or remote procedure call (RPC) functions.

![Preferring default engine events over custom events](../images/unreal-blueprints/events.jpg)

Whenever possible, organize different `Event Graphs` for better readability.

Almost all custom implementation should live inside functions, to organize the code better.

Functions designed to calculate or return values should be marked `Pure` and `const`. A pure function can never modify the state of the Blueprint.

![Function marked as Pure and const](../images/unreal-blueprints/functions.jpg)

Set the `Access Specifier` to `Protected` or `Private` if the function is not intended to be called from other Blueprints.

Use `const` to prevent modification of the Blueprint's state.

Use function parameters as a `Get` node — use a wired connection when the target node is near the function start.

![Function parameters: avoid re-fetching values](../images/unreal-blueprints/funtion_parameters_dont.jpg)
![Function parameters: use a wired Get node](../images/unreal-blueprints/funtion_parameters_do.jpg)

Use an early `return` node to exit a function when possible. Avoid creating variables only to determine the function's exit condition.

![Early return: using a variable to track exit condition](../images/unreal-blueprints/early_return_dont.jpg)
![Early return: exiting immediately with a return node](../images/unreal-blueprints/early_return_do.jpg)

Use the `Create Event` node to bind a function to a delegate or to set a timer — prefer `Set Timer By Event` over `Set Timer by Function Name`.

![Using the Create Event node to bind a delegate/timer](../images/unreal-blueprints/create_event.jpg)

## Comments

Use the `Category` property to organize functions, dispatchers, macros, and variables. Group anything custom to your project under a project-specific category.

![Category property for functions and macros](../images/unreal-blueprints/category_functions_macros.jpg)
![Category property for variables](../images/unreal-blueprints/catagory_variables.jpg)

Add a project-specific `Keyword` to make searching easier in custom projects.

Add a `Description` property to detail functions and macros.

Add a `Tooltip` property to explain variables and dispatchers.

Comments should augment the code.

Rather than answering *what* or *how*, comments should fill in the gaps and explain *why*.

Do not use pronouns such as "I", "we", or "our".

`TODO` comments should include enough context to be actionable.

### Color Code

* White (`FFFFFFFF`): standard code comments.
* Blue (`0000FFFF`): `TODO` comments.
* Yellow (`FFFF00FF`): warning for deprecated code.

## Language-Specific Features and Good Practices

Remove default events from a Blueprint if they aren't implemented, to keep it clean and efficient.

Avoid overusing `Event Tick`; disable tick on non-tickable classes to optimize performance.

Prefer Blueprint interfaces over casting — this improves performance and allows other developers to use your behavior in their own classes without direct dependencies.

Use only cached variables as input to a `Select` node. Do not feed a calculation result directly into it.

Implement component actors to share behavior across different Blueprints, promoting reusability and modularity.

Remove all unused nodes before pushing.

## Other Resources

* [Recommended Asset Naming Conventions (Epic Games)](https://dev.epicgames.com/documentation/en-us/unreal-engine/recommended-asset-naming-conventions-in-unreal-engine-projects)
* [Unreal C++ Code Guidelines](unreal-cpp.md)