# Unreal C++ Code Guidelines

This document is a guideline for best practices and common understanding when developing C++ code with Unreal Engine in this project (e.g. Unreal Engine plugins/modules). It extends the [coding standard](https://docs.unrealengine.com/en-US/ProductionPipelines/DevelopmentSetup/CodingStandard/) established by Epic Games and complements the project's general [C++ Code Guidelines](cpp.md), with a few project-specific clarifications below. When there is a conflict between this guide and any of the official references, this guide takes precedence.

## Naming

Names must describe the purpose of the object they represent and avoid abbreviations, with the exception of widely used ones (e.g. `XR`).

Names should aim to strike a balance between brevity and clarity. Single-letter variables are to be avoided, even in `for` loops.

### Files

All source files use PascalCase and should use a short, consistent module prefix (e.g. `MyProject`). It is strongly recommended that the header name match the name of the class it contains.

```cpp
/* DO */
MyProjectOpenXRIntercept.h
MyProjectOpenXRIntercept.cpp
/* DON'T */
openXRIntercept.h
```

### Namespaces

Namespaces use PascalCase and should be placed within a project-specific namespace, e.g. `UE::MyProject::`.

```cpp
/* DO */
namespace UE::MyProject { ... }
/* DON'T */
namespace MyProject { ... }
```

### Types

Types are nouns, use PascalCase, and use the Unreal type prefix followed by your module prefix.

```cpp
/* DO */
class FMyProjectSpatialAnchor { ... };
/* DON'T */
class SpatialAnchor { ... };
```

### Functions

Functions are verbs and use PascalCase.

```cpp
void LoadEngineExtensions();
```

Functions that return a boolean are named as a yes/no question.

```cpp
bool CanEnableExtension();
```

### Local Variables

Local variables use PascalCase, without additional prefixes or suffixes.

```cpp
/* DO */
float WorldToMetersScale;
/* DON'T */
float worldToMetersScale;
```

The only exception is boolean variables, which always use the `b` prefix.

```cpp
/* DO */
bool bSuccess;
/* DON'T */
bool Success;
```

### Member Variables

Private member variables use PascalCase with a `_` prefix. Public and protected member variables use only PascalCase.

```cpp
class MyProjectExtension {
private:
    /* DO */
    bool _bEnabled;
    /* DON'T */
    bool enabled;
    bool bEnabled;
public:
    /* DO */
    FName Id;
    /* DON'T */
    FName _Id;
};
```

### Parameters

Parameters use camelCase. If the parameter is passed by reference, use the `out` prefix.

```cpp
bool CreateSpatialAnchorFromPersistenceName(XrSession inSession, XrSpatialAnchorStoreConnectionMSFT anchorStore, XrSpatialAnchorMSFT& outSpatialAnchor, XrSpatialAnchorPersistenceNameMSFT persistenceName);
```

## Formatting

Braces are opened on the next line in most contexts, including namespaces, classes, method declarations, and enums.

```cpp
class FMyProjectExtension
{
    void OnStart()
    {
        if (!IsEnabled())
        {
            /* DO */
            FMyData Data
            {
                1234
            };
            /* DON'T */
            FMyData Data {
                1234
            };
        }
    }
};
```

Braces are opened and closed on the same line for quick checks. Braces are mandatory even for single-statement bodies.

```cpp
/* DO */
class FMyProjectExtension
{
    void OnStart()
    {
        if (!IsEnabled()) { return; }
        /* Perform start extension */
    }
};

/* DON'T */
class FMyProjectExtension
{
    void OnStart()
    {
        if (!IsEnabled()) return;
        /* Perform start extension */
    }
};
```

Use line breaks after each condition when there are more than two checks:

```cpp
/* RECOMMENDED */
const bool IsTracked()
{
    return _bLoadExtension
        && _UpdatedTrackingState != _CurrentTrackingState
        && (_UpdatedTrackingState != EARTrackingState::StoppedTracking || _CurrentTrackingState != EARTrackingState::Unknown);
}
```

Function definition parameters must be kept in-line.

```cpp
/* DO */
const void* OnCreateSession(XrInstance inInstance, XrSystemId inSystem, const void* inNext)
{
    /* Perform on create session extension */
}

/* DON'T */
const void* OnCreateSession(
    XrInstance inInstance,
    XrSystemId inSystem,
    const void* inNext)
{
    /* Perform on create session extension */
}
```

Use 4 spaces for indentation, never tabs.

Trailing whitespace must always be removed before committing.

`*` and `&` are placed next to the type, not the variable.

```cpp
/* DO */
bool GetInfoFromActor(AActor* actor, int64& outHandle);
/* DON'T */
bool GetInfoFromActor(AActor *actor, int64 &outHandle);
```

Member methods and variables inside a struct or class should be ordered and grouped logically, suggesting which of them work closely together. The exception is tightly-packed structs where cache performance matters — there, order members to minimize overall size given padding rules.

Grouped member variables should have their names at the same indentation level.

```cpp
class Settings
{
private:
    bool _bShowLaunchMessageOnHost;
    bool _bExportHeadless;
    bool _bSkipPermissionChecks;
    FString _AlternateStartActivity;
    FFilePath _ControllerArchivePath;
};
```

## Comments

* Comments should augment the code.
* The code documents the implementation; comments document the intent.
* Rather than answering *what* or *how*, comments should explain *why*.
* Do not use pronouns such as "I", "we", or "our".
* All comments use the `/* ... */` syntax.
* Commented-out code is not allowed in the repository — discard it locally before pushing.
* `TODO` comments should include enough context to be actionable.

```cpp
/* DON'T */
/* increment sequence index. */
_CurrentSequenceIndex++;
/* DON'T */
/* we increment number for next automated action. */
_CurrentSequenceIndex++;
/* DON'T */
// _CurrentSequenceIndex++;
/* DON'T */
// New sequence index required for next automated action.
_CurrentSequenceIndex++;
/* DO */
/* New sequence index required for next automated action. */
_CurrentSequenceIndex++;
/* DON'T */
/* TODO fix later. */
/* DO */
/* TODO: Workaround to call raycast only once per linetrace call; the engine calls this once per capture, but we only need it once per call. */
```

### Documentation Formatting

* Code formatting follows the Comments section above.
* Doc-comments are mandatory for public headers and highly recommended for private headers.
* Use [JavaDoc style](https://en.wikipedia.org/wiki/Javadoc) (Doxygen-compatible) for classes, methods, and variables.

There are two comment styles for doc-comments:

* Single-line — **do not use** this style in Unreal code, even for very simple comments:

  ```cpp
  /** New function comment. NOT USED */
  float Foo();
  ```

* Multiline — always use this style:

  ```cpp
  /**
   * New function comment.
   * USE THIS ONE.
   * @tag tag 1 info.
   * @tag tag 2 info.
   */
  float Foo();
  ```

Always add a trailing period at the end of a comment line (even lines starting with a tag). The only exception is a `@see` line pointing to code.

```cpp
/* DON'T */
/**
 * New function comment
 * @see FunctionToSee().
 * @tag tag 1 info
 * @tag tag 2 info
 */
float Foo();

/* DO */
/**
 * New function comment.
 * @see FunctionToSee()
 * @tag tag 1 info.
 * @tag tag 2 info.
 */
float Foo();
```

### Functions and Methods

Use multiline comments to document functions in headers.

For more complex functions, use the following tags, always in this order, to avoid tooltip rendering issues in the Unreal Editor:

* `@see` (optional) — rendered as "See:" in the editor tooltip.
* `@note` (optional) — rendered as "Note:".
* `@warning` (optional) — rendered as "@warning".
* `@deprecated` (mandatory if deprecated) — rendered as "@deprecated".
* `@tparam` (mandatory if any template parameter) — describes a template parameter.
* `@param` (mandatory if any parameter) — describes a method parameter, including units of measure, expected range, invalid values, and the meaning of status/error codes.
  * When a method has more than one `@param` line, align every parameter's description in a single column using spaces: pad each line with spaces so its description starts 4 spaces past the longest parameter name, at the same column for every `@param` line.
* `@return` (mandatory if not `void`) — describes the return value.

```cpp
/**
 * Your function description.
 * @see Provides a link to another documented element. Use where possible for related enums/structs/classes.
 * @note Provides additional information.
 * @warning Provides an important note the caller must be aware of.
 * @deprecated Describes an outdated method.
 * @param paramName1           param descriptor.
 * @param paramNameVeryLong    param descriptor.
 * @return Describes the return value.
 */
float Foo(float paramName1, float paramNameVeryLong);
```

#### Virtual Methods

For inheritance, the original method must be documented on the base class. Overriding methods should have at least a brief description and a `@see` tag pointing to the parent method:

```cpp
/* Parent */
/**
 * Update function called every delta time.
 * @param displayTime      Current time.
 * @param trackingSpace    Current tracking space in use.
 */
virtual void Update(XrTime displayTime, XrSpace trackingSpace) = 0;

/* Child */
/**
 * Manages anchor loading and saving in an async thread.
 * @see UMyProjectFeature::Update
 */
virtual void Update(XrTime displayTime, XrSpace trackingSpace) override;
```

### Classes

Use multiline comments for class descriptions. They must include:

* A description of the problem the class solves.
* Why the class was created.

Use tags where relevant (`@see`, `@note`, `@warning`, `@deprecated`).

```cpp
/**
 * Feature for managing hand tracking usage.
 */
class HandTrackingFeature : Feature {};
```

### Variables

Use multiline comments for variable descriptions. Include, where relevant:

* Units of measure.
* Expected range.
* Invalid values.

```cpp
/**
 * Angle in degrees for the spherical composition layer. Range from 0 to 360.
 */
float VerticalAngle;
```

#### Enums

Enum classes should be documented with an overall description and usage. Do not comment individual options — use `UMeta(DisplayName, ToolTip)` for that purpose.

```cpp
/**
 * Result of saving anchor information.
 * Indicates a specific state or error that might occur during the operation.
 */
UENUM(BlueprintType)
enum class EMyProjectAnchorSavedInfoResult : uint8
{
    ESuccess UMETA(DisplayName="Success", ToolTip="Anchor saved with success."),
    EGenericFailure UMETA(DisplayName="Generic Failure", ToolTip="Anchor not saved due to an OpenXR failure."),
    EInsufficientQualityFailure UMETA(DisplayName="Insufficient Quality Failure", ToolTip="Anchor not saved due to failure of insufficient quality of scene."),
    EAnchorNotCreated UMETA(DisplayName="Anchor Not Created", ToolTip="Anchor not saved due to creation not yet completed."),
    EAnchorStoreFailure UMETA(DisplayName="Anchor Store Failure", ToolTip="Anchor not saved due to invalid anchor store."),
    EAnchorInvalid UMETA(DisplayName="Anchor Invalid", ToolTip="Anchor not saved due to invalid anchor value."),
    EAnchorDestroyed UMETA(DisplayName="Anchor Destroyed", ToolTip="Anchor not saved due to pending its destroy."),
};
```

#### Delegates

Document the delegate declaration with the type name and `@param` descriptions. For the variable declaration, document why/when to use it, with a `@see` pointing to the delegate.

```cpp
/* Outside the class... */
/**
 * FOnReferenceSpaceChangePending
 * @param bIsTransformValid           true when returning a valid value for the transform param, false otherwise.
 * @param TransformInPreviousSpace    transform when the reference space changes in the previous old space.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReferenceSpaceChangePending, bool, bIsTransformValid, FTransform, TransformInPreviousSpace);

/* Inside the class... */
/**
 * Event triggered when a change in the reference space is pending.
 * @see FOnReferenceSpaceChangePending
 */
UPROPERTY(BlueprintAssignable, Category="MyProject")
FOnReferenceSpaceChangePending OnReferenceSpaceChangePending;
```

## Language-Specific Features and Good Practices

### Includes & Header Files

Files must include only the headers they actually need, applying the [IWYU](https://docs.unrealengine.com/en-US/ProductionPipelines/BuildTools/UnrealBuildTool/IWYU/) pragma. Files should not rely on intermediate header files — include every header explicitly.

Use forward declarations whenever possible, placed after the include section, to reduce compilation time. Do not forward-declare types from the `std` namespace, as this is undefined behavior.

For readability, define classes in headers by ordering methods first, then properties.

### Namespaces

All plugin code should be part of a project-specific namespace (e.g. `UE::MyProject::`), except `UClass`, `UEnum`, and `UStruct` types, since Unreal's reflection system does not support namespaces for these.

### C++ Version

Unreal Engine requires a minimum language version of C++17, defined in each module's `Build.cs`.

### Types & Inheritance

Prefer `class` over `struct` when defining a new type. Structs should be used only for basic data types without functionality, with public data members.

In a class, everything must be `private` by default. Data members must never be public and must be accessed only through accessor methods.

Always mark overriding methods with `override`.

Do not use C-style casts. Use `Cast<>` for Unreal objects. For other types, prefer `static_cast<>`. `const_cast<>` and `reinterpret_cast<>` may only be used exceptionally in low-level code.

```cpp
/* DO */
UARTrackedImage* UpdatedImage = Cast<UARTrackedImage>(TrackedGeometry);
/* DON'T */
UARTrackedImage* UpdatedImage = (UARTrackedImage*)TrackedGeometry;
```

Use `__underlying_type` as a compiler intrinsic when converting from an enum type, so the cast remains valid even if the enum's underlying size changes:

```cpp
__underlying_type(EARSpatialMeshUsageFlags) SpatialMeshUsageFlags = static_cast<__underlying_type(EARSpatialMeshUsageFlags)>(Flag);
```

Enum size (`uint8`, `uint32`, `uint64`) must be specified in the declaration. Use `uint8` by default — it is the only integer size compatible with exposing enums to Blueprints.

```cpp
enum class EMyProjectExtension : uint8
{
    EPlaneDetection,
    EImageTracking,
    EHitTesting
};
```

Class members must be initialized in the constructor, following the order of declaration. The only exception is `struct`s without constructors.

```cpp
/* DO */
class FMyProjectCaptureExtension
{
    FMyProjectCaptureExtension();
private:
    bool _bARSessionPaused;
    UMyProjectSessionConfig* _SessionConfig;
};

FMyProjectCaptureExtension::FMyProjectCaptureExtension()
    : _bARSessionPaused(false)
    , _SessionConfig(nullptr)
{ ... }

/* DON'T */
class FMyProjectCaptureExtension
{
    FMyProjectCaptureExtension();
private:
    bool _bARSessionPaused = false;
    UMyProjectSessionConfig* _SessionConfig = nullptr;
};
```

### Pointers & References

When allocating on the heap, use Unreal smart pointers instead of `new`/`delete`, except in low-level memory managers. `TSharedPtr`/`TSharedRef` are the default choice; use `ESPMode::ThreadSafe` for multithreaded scenarios. `TWeakPtr` points to a reference-counted object without preventing its deletion. Use `TUniquePtr` for exclusive-ownership lifetimes.

```cpp
/* DO */
TSharedPtr<FMyProjectSpatialAnchor, ESPMode::ThreadSafe> Anchor =
    MakeShared<FMyProjectSpatialAnchor, ESPMode::ThreadSafe>(inInstance, inSession, spatialAnchor);
/* DON'T */
FMyProjectSpatialAnchor* Anchor = new FMyProjectSpatialAnchor(inInstance, inSession, spatialAnchor);
```

Allocate objects meant to be used within the engine using `NewObject<>()` for any `UObject` derivative that is not an `Actor` derivative. Use `SpawnActor<>()` only when the object is an `Actor` or its derivative.

```cpp
/* DO */
UARTrackedQRCode* NewImage = NewObject<UARTrackedQRCode>();
/* DON'T */
UARTrackedQRCode* NewImage = new UARTrackedQRCode;
```

Pointers must always be initialized to `nullptr` — never `NULL` or `0`.

```cpp
/* DO */
uint8* Data = nullptr;
/* DON'T */
uint8* Data;
```

### Auto

The `auto` keyword is allowed only in certain cases. Review the [Epic coding standard](https://docs.unrealengine.com/en-US/ProductionPipelines/DevelopmentSetup/CodingStandard/) for details.

### Const Correctness

Use `const` whenever possible; `constexpr` usage is also encouraged.

All variables, including parameters, should be `const` by default unless they need to be modified in the implementation. This signals to other developers that the value should remain unchanged and helps prevent unintended side effects.

### Inline Correctness

Use the `inline` keyword to optimize performance, especially for small, constant, frequently-called functions.

### FVector

The default constructor of [`FVector`](https://docs.unrealengine.com/en-US/API/Runtime/Core/Math/FVector/) does not initialize its members. Always initialize it explicitly to prevent undefined behavior.

```cpp
/* DO */
FVector Vector = FVector::ZeroVector;
/* DON'T */
FVector Vector;
```

## Other Resources

This guide cannot cover every aspect of writing C++ code. The following references are also provided. When there is a conflict between this guide and any of the following, this guide takes precedence:

* [General C++ Code Guidelines](cpp.md)
* [Unreal C++ Coding Standard](https://docs.unrealengine.com/en-US/ProductionPipelines/DevelopmentSetup/CodingStandard/)