# C++ Code Guidelines

This document is a guideline for best practices and common understanding when writing C++ code in this project (e.g. shared/native libraries). Naming conventions follow the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) (see the table below). Other guidance — formatting, comments, and language-feature usage — does not extend a single official standard, but takes inspiration from the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines.html). When there is a conflict between this guide and any of the official references, this guide takes precedence.

## Naming

Names must describe the purpose of the object they represent and avoid abbreviations, with the exception of widely understood ones (e.g. `SDK`, `HTTP`, `TCP`).

Names should aim to strike a balance between brevity and clarity. Single-letter variables are to be avoided, even in `for` loops.

The table below summarizes the naming scheme; details and examples for each category follow. When a name could fall into more than one category (e.g. a `const` local variable), the **first matching row takes precedence**.

| Category | Convention | Example |
| --- | --- | --- |
| Files | `snake_case.hpp` / `snake_case.cpp` | `my_project_engine.hpp` |
| Namespaces | `snake_case` | `my_namespace::my_subnamespace` |
| Types (class/struct/enum/type alias) | `PascalCase` | `class ImageTracker` |
| Functions/methods | `PascalCase` verb phrases | `void StartEngine();` |
| Macros | `UPPER_SNAKE_CASE` + project prefix | `MYPROJECT_METRICS_SCOPE_FUNCTION` |
| Local variables | `snake_case`, no prefix/suffix | `float distance_to_target;` |
| Parameters | `snake_case`, no prefix/suffix | `void SetEnabled(bool new_enabled);` |
| Member variables (class) | `snake_case_` (trailing underscore) | `bool enabled_;` |
| Struct data members (plain data) | `snake_case`, no suffix | `float x;` |
| Constants (incl. `enum class` values) | `kPascalCase` | `constexpr int kMaxRetries = 3;` |
| Booleans (any category above) | Same casing as their category, named as a yes/no question | `bool enabled_;` / `bool IsRunning();` |

### Files

Header files use the `.hpp` or `.h` extension and source files use the `.cpp` extension, both in `snake_case` (all lowercase with underscores). It is strongly recommended that the file name match the name of the primary class it contains — a `PascalCase` class name maps to its `snake_case` equivalent (e.g. `class MyProjectEngine` lives in `my_project_engine.hpp`).

```cpp
/* DO */
my_project_engine.hpp
my_project_engine.h
my_project_engine.cpp

/* DON'T */
MyProjectEngine.hpp
myProjectEngine.cpp
```

### Namespaces

Namespaces use `snake_case`.

```cpp
namespace my_namespace::my_subnamespace { ... }
```

### Types

Types (classes, structs, enums, type aliases) are nouns and use PascalCase.

```cpp
class MyProjectEngine
{
    ...
};
```

### Functions

Functions are verbs (or verb phrases) and use PascalCase.

```cpp
void StartEngine();
```

Functions that return a boolean are named as a yes/no question.

```cpp
bool IsRunning();
```

### Macros

Macros use `UPPER_SNAKE_CASE` and are prefixed with a short project identifier (e.g. `MYPROJECT_`).

```cpp
/* DO */
#define MYPROJECT_METRICS_SCOPE_FUNCTION
/* DON'T */
#define ProfileCoreFPS
```

### Local Variables

Local variables use `snake_case`, without additional prefixes or suffixes. Do not use Hungarian notation.

```cpp
/* DO */
float distance_to_target;
/* DON'T */
float DistanceToTarget;
float distanceToTarget;
float fDistanceToTarget;
```

### Member Variables

Member variables of a `class` use `snake_case` with a trailing `_`.

```cpp
class Example
{
private:
    /* DO */
    bool enabled_;
    /* DON'T */
    bool Enabled;
    bool _Enabled;
    bool bEnabled;
};
```

The only exception are public members inside plain data structs, which use `snake_case` without any suffix.

```cpp
struct Vector
{
    float x;
    float y;
    float z;
};
```

### Parameters

Parameters use `snake_case`, without additional prefixes or suffixes.

```cpp
void SetEnabled(bool enabled);
```

### Constants

Compile-time constants — `constexpr`/`const` globals and namespace-scope values, `static const`/`static constexpr` class members, and `enum class` enumerator values — use `kPascalCase`. `const`/`constexpr` local variables are **not** constants for the purposes of this rule; they follow the local variable rule (`snake_case`, no prefix).

```cpp
/* DO */
constexpr int kMaxRetries = 3;

enum class LoggingLevel
{
    kDebug,
    kInfo,
    kWarning,
    kError
};

/* DON'T */
constexpr int MAX_RETRIES = 3;
constexpr int maxRetries = 3;

enum class LoggingLevel
{
    Debug,
    Info,
    Warning,
    Error
};
```

Ordinary (mutable) local variables, member variables, and parameters are **not** constants for the purposes of this rule, even if never reassigned in practice — only follow `kPascalCase` for values that are `const`/`constexpr` and effectively global in nature (namespace-scope, static class members, or enumerators). The same applies to `const`/`constexpr` local variables: they match the "Local variables" row in the table first, so they use `snake_case`.

### Booleans

Booleans (locals, members, parameters, or return values) do not use a `b`/Hungarian-notation prefix. Instead, apply the casing rule of whichever category they belong to (local, member, parameter), and name them so they read as a yes/no question or a clear state.

```cpp
/* DO */
bool enabled_;           /* member */
bool is_finished;        /* local */
void SetEnabled(bool enabled); /* parameter */
bool IsRunning();        /* function */

/* DON'T */
bool _bEnabled;
bool bIsFinished;
void SetEnabled(bool bEnabled);
bool bIsRunning();
```

## Formatting

Braces always start on their own line (Allman style) — for namespaces, classes, method declarations, and control statements.

```cpp
/* DO */
namespace my_project
{
    class Engine
    {
        void Start()
        {
            if (!started_)
            {
                /* Perform start sequence */
            }
            else
            {
                /* Nothing to do */
            }
        }
    };
}

/* DON'T */
namespace my_project {
class Engine {
    void Start() {
        if (!started_) {
            /* Perform start sequence */
        } else {
            /* Nothing to do */
        }
    }
};
}
```

The contents of a namespace are indented like any other block.

Use 4 spaces for indentation, never tabs.

Trailing whitespace must always be removed before committing.

`*` and `&` are placed next to the type, not the variable name.

```cpp
/* DO */
std::ostream& operator<<(std::ostream& os, const Error& error);
/* DON'T */
std::ostream& operator<<(std::ostream &os, const Error &error);
```

Member methods and variables inside a struct or class should be grouped logically, suggesting which members work closely together. The exception is tightly-packed structs where cache performance matters — there, order members to minimize padding/size.

Grouped member variables should have their names aligned at the same indentation level.

```cpp
/* DO */
class Error
{
private:
    int code_;
    std::string domain_;
    std::string message_;
};
```

## Comments

Comments should be used as a last resort, only when the code itself is unable to communicate its intention clearly. Prefer refactoring the code over commenting it, when possible. Comments should explain *why* something was done a certain way, not *how* it works — the code itself should make the "how" clear.

All comments use the `/* ... */` syntax.

```cpp
/* DO - correct syntax, explains why the truncation is necessary */
/* The public API demands an integer distance */
const int cast_distance = static_cast<int>(std::trunc(distance));

/* DON'T - incorrect syntax, doesn't add information */
// Convert to int
const int cast_distance = static_cast<int>(std::trunc(distance));
```

Commented-out code must be removed before committing. It is useful during local development but creates confusion over time in version control. The only exception is unused parameter names still required by an interface:

```cpp
/* OK */
void Update(float /* deltaTime */) { ... }
/* DON'T */
// void Update(float deltaTime);
```

Empty method bodies must include a note explaining why, to avoid the appearance of an accidentally-empty override:

```cpp
/* DO */
void MyService::OnInitialized()
{
    /* Intentionally Left Blank -> lifecycle hook not needed for this service */
}
/* DON'T */
void MyService::OnInitialized() {}

`TODO` comments should include enough context to be actionable.

```cpp
/* DO */
/* TODO: This test is temporarily disabled until better fixtures are available. */
/* DON'T */
// TODO fix later.
```

Public types and methods should be documented, including parameters and return values. Doc comment tags must appear in this order: `@see`, `@note`, `@warning`, `@deprecated`, `@tparam`, `@param` (one per parameter, in declaration order), `@return`. Omit any tag that doesn't apply.

`@param` and `@return` tags must each fit on a single line — never wrap a tag's description onto the next line.

Every `@param` description must be separated from the parameter name by at least 4 spaces. When a method has more than one `@param` line, align all descriptions to the same column (4 spaces past the longest parameter name in that block):

```cpp
/**
 * Represents an image target found by an image tracker.
 */
class MYPROJECT_EXPORT_API ImageTarget
{
public:
    ...
    /**
     * Gets the physical distance between two image targets.
     * @param other_target    The image target to measure the distance to.
     * @return The physical distance in millimeters between this target and other_target.
     */
    virtual int GetDistanceTo(const ImageTarget& other_target) const = 0;

    /**
     * Moves the target to a new position, optionally animating the transition.
     * @param new_position           The destination position, in millimeters.
     * @param animation_duration_ms  Duration of the transition, in milliseconds. 0 for an instant move.
     * @return True if the move was accepted, false if the target is locked.
     */
    virtual bool MoveTo(const Vector3& new_position, int animation_duration_ms) = 0;
    ...
};
```

## Language-Specific Features and Good Practices

### Includes & Header Files

Files must include only the headers they actually need. Files should not rely on transitively-included headers — include everything you use explicitly.

Every header file must start with `#pragma once` as its include guard.

```cpp
#pragma once
```

Use forward declarations whenever possible to reduce compile times. Do not forward-declare types from the `std` namespace — this is undefined behavior.

`using namespace ___` must never be used in a header file. It should also be avoided in source files, except for test files and `chrono` literals.

### Public API

Public types and functions intended for consumption outside their module should be clearly annotated with your project's export/visibility macro (e.g. a `MYPROJECT_EXPORT_API` macro defined in a shared compiler-attributes header), so visibility and calling convention are explicit across compilation units and shared-library boundaries.

```cpp
#include "compiler_attributes.hpp"

class MYPROJECT_EXPORT_API Matrix4
{
    ...
};
```

### Namespaces

Use a top-level namespace for your project, with nested namespaces to differentiate code, e.g.:

* `sdk` for public APIs, regardless of module.
* One namespace per internal library/module for non-public code.

Additional namespaces can be introduced as needed — be consistent with existing code and avoid introducing new namespaces without good reason.

Use C++17 nested namespace syntax to reduce indentation:

```cpp
/* DO */
namespace my_project::sdk
{
class ImageTarget
{
    ...
};
}

/* DON'T */
namespace my_project { namespace sdk {
namespace impl {
class ImageTarget {
    ...
};
}
using impl::ImageTarget;
}}
```

### Folder Structure

A common folder structure for C++ repositories/modules looks like this:

```
├── README.md
├── bin              -> intermediate binary outputs, separated per platform
├── build            -> intermediate build projects, separated per platform
├── include          -> public header files
│   └── {ModuleName}
├── products         -> final build products, separated per platform
├── projects         -> project/build files, separated per platform
│   └── cross-platform  -> CMake projects intended to work across all platforms
├── src              -> source files
└── test             -> test source files and any additional test assets
    ├── assets
    └── src
```

Adapt this structure as needed for your project, but stay consistent.

### C++ Version

Target C++17 as a baseline. If a module has not yet been upgraded and there is no strong reason to keep it at an older version, it should be upgraded. Use C++17 features whenever they improve readability or performance.

### Exceptions

C++ exceptions should be avoided as much as possible. While not entirely forbidden, prefer a `CallStatus`/result-object style pattern instead:

```cpp
CallStatus ChangeTrackingState()
{
    if (can_change_tracking_state_)
    {
        current_state_ = requested_state_;
        return CallStatus::Success();
    }
    else
    {
        return { false, { 1, "com.myproject.tracking", "Cannot change tracking state." } };
    }
}
```

Reserve exceptions for indicating fatal logic/programming errors that are not meant to be caught. Use assertions for that use case.

### Types & Inheritance

Prefer `class` over `struct` when defining a new type. Structs should only be used for plain data types without functionality — their data members should be public.

In a `class`, everything should be `private` by default. Data members must never be `public` and should be accessed only through accessor methods. Avoid `protected` data members as well, since they leak implementation details into derived types.

```cpp
class ImageTarget
{
public:
    const std::string& GetName() const;
private:
    std::string name_;
};

struct Vector3
{
    float x;
    float y;
    float z;
};
```

Multiple inheritance is discouraged, except for interface-only base classes with no data or implementation. Inheritance should always be `public`.

Always mark overriding methods with `override`. Use `final` where appropriate in complex hierarchies.

Avoid C-style casts. Prefer `static_cast`; `dynamic_cast` is allowed when required. Never use `const_cast`. Use `reinterpret_cast` only in low-level code.

```cpp
/* DO */
int image_height = static_cast<int>(float_height);
/* OK */
ImageTracker* tracker = dynamic_cast<ImageTracker*>(base_tracker);
/* DON'T */
int image_height = (int)float_height;
```

Initialize class members at their declaration whenever possible:

```cpp
class Entity
{
private:
    bool enabled_ = true;
};
```

Use strongly-typed (`enum class`) enums only, with `kPascalCase` enumerator values.

```cpp
enum class LoggingLevel
{
    kDebug,
    kInfo,
    kWarning,
    kError
};
```

### Pointers & References

When allocating on the heap, use smart pointers instead of `new`/`delete`, except in low-level memory managers. `unique_ptr` is the default choice; use `shared_ptr` only when shared ownership genuinely cannot be avoided.

```cpp
/* DO */
std::unique_ptr<ImageTracker> tracker = std::make_unique<ImageTracker>();
/* DON'T */
ImageTracker* tracker = new ImageTracker();
```

Only pass smart pointers around when a change of ownership is intended. Otherwise use regular pointers or references. Use a pointer only when the object might be null; otherwise pass a reference.

```cpp
/* PrintInfo should not extend the lifetime of the tracker; the caller
 * must ensure it stays alive for the duration of the call. */
/* DO */
void PrintInfo(const ImageTracker* image_tracker);
/* DON'T */
void PrintInfo(const std::shared_ptr<ImageTracker> image_tracker);
```

Always use `nullptr`, never `NULL` or `0`.

```cpp
/* DO */
void* pointer = nullptr;
/* DON'T */
void* pointer = NULL;
void* pointer = 0;
```

### Macros

Avoid macros whenever possible. When required, prefix them with your project's macro prefix (e.g. `MYPROJECT_`).

### Auto

Use `auto` only where it doesn't reduce readability. It's appropriate when:

* The type is clearly visible on the same line (e.g. construction or a cast).
* Declaring iterators, lambdas, or advanced templated code, where the type is verbose and provides little extra information.
* Using structured bindings.

```cpp
/* DO */
auto request = std::make_shared<NetworkRequest>();
auto response_body = std::static_pointer_cast<JsonResponseBody>(response.GetResponseBody());
auto iterator = std::find(data.begin(), data.end(), query);

/* DON'T */
auto data = data_source.GetData();
```

### Others

Use `const` wherever possible; `constexpr` is encouraged too.

Prefer range-based `for` loops over index-based loops.

```cpp
/* DO */
for (const Plugin& current_plugin : plugins) { ... }
/* DON'T */
for (int i = 0; i < plugins.size(); i++) { ... }
```

Avoid output parameters where possible. Prefer instead:

* A result/value type that encapsulates a return value with a potential error.
* A new type encapsulating multiple logically-related return values.
* `std::optional` when the return value previously indicated success/failure.
* A tuple with structured bindings for multiple independent values.

```cpp
/* DO */
sdk::CallValue<sdk::ImageTracker> CreateImageTracker();
std::optional<sdk::ImageTracker> CreateImageTracker();
std::pair<int, int> GetSize();
auto [x, y] = GetSize();

/* DON'T */
bool CreateImageTracker(int** imageTracker);
void GetSize(int* x, int* y);
```

## Linting Tools

Several public tools can help enforce this guide automatically:

* **[`clang-format`](https://clang.llvm.org/docs/ClangFormat.html)** — automatically applies consistent formatting to C++ header and source files. Configure your project's `.clang-format` file to match this guide and run it on save/commit.
* **[`clang-tidy`](https://clang.llvm.org/extra/clang-tidy/)** — static analysis to detect common classes of problems across the codebase, including naming-convention checks via `readability-identifier-naming`.
* **[`include-what-you-use` (IWYU)](https://include-what-you-use.org/)** — analyzes header includes and flags unnecessary includes or includes that could be replaced with forward declarations.

All code should be formatted before being committed.

By convention in this repository, per-module linter configuration files (e.g. `.clang-format`, `.clang-tidy`) live at the root of the module (e.g. `Libraries/AutomationCoreLibrary/`), kept independent of the build system configuration except where noted (e.g. `.clang-format` may be wired into a `clangFormatCheck` Gradle task). Keeping `.clang-format-ignore` at this level (rather than in a subdirectory) also ensures clang-format's native ignore-file discovery — which walks up ancestor directories from each formatted file — actually finds it. Run these tools by pointing them explicitly at the config file, e.g.:

```
clang-format -i --style=file:.clang-format <files...>
clang-tidy --config-file=.clang-tidy <files...> -- <compiler flags>
```

## Other Resources

This guide cannot cover every aspect of writing C++ code. The following references are recommended. When there is a conflict between this guide and any of the following, this guide takes precedence:

* [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) — naming conventions in this guide follow this style.
* [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines.html)
* [Unreal Engine C++ Coding Standard](https://docs.unrealengine.com/en-US/Programming/Development/CodingStandard/index.html)