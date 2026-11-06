# C Public API Guidelines

This document covers the rules specific to writing a **C-compatible public API header** in this project (e.g. `automation_core_library.h`). It only documents the rules that **differ from or extend** the general C++ guidelines. For everything not mentioned here — naming, formatting, comments, language features — follow [`cpp.md`](cpp.md).

---

## Why a separate guide?

The public library header must compile cleanly under a **C compiler** (C99 or later), not just a C++ compiler. C lacks several C++ features that are commonly used in headers, so additional constraints apply.

---

## Include guards

Use the traditional `#ifndef`/`#define`/`#endif` pattern instead of `#pragma once`.

`#pragma once` is a compiler extension — it is not part of the C standard. Although every major compiler supports it, a header that claims full C compliance should use the standard mechanism.

```c
/* DO */
#ifndef ACL_MY_HEADER_H
#define ACL_MY_HEADER_H

/* ... content ... */

#endif /* ACL_MY_HEADER_H */

/* DON'T */
#pragma once
```

The guard name must be `UPPER_SNAKE_CASE` and unique across the project. Use the pattern `<PROJECT_PREFIX>_<FILENAME>_H`.

---

## `bool` type

C does not have a built-in `bool` keyword. Include `<stdbool.h>` inside a `#ifndef __cplusplus` guard so it is only active for C compilers:

```c
#ifndef __cplusplus
#include <stdbool.h>
#endif
```

C++ compilers skip this include because `bool` is already a built-in keyword.

---

## Struct declarations

Always use the `typedef struct` pattern so the type name can be used without the `struct` keyword in C:

```c
/* DO */
typedef struct ACL_Foo
{
    int value;
} ACL_Foo;

/* DON'T — requires "struct ACL_Foo" everywhere in C */
struct ACL_Foo
{
    int value;
};
```

---

## Enum declarations

Always use the `typedef enum` pattern for the same reason:

```c
/* DO */
typedef enum ACL_State
{
    ACL_STATE_IDLE = 0,
    ACL_STATE_RUNNING = 1
} ACL_State;

/* DON'T */
enum ACL_State
{
    ACL_STATE_IDLE = 0,
    ACL_STATE_RUNNING = 1
};
```

Do **not** use `enum class` — it is C++ only.

---

## No default member initializers

C does not support `= value` on struct member declarations. Remove all default initializers; callers must zero-initialize structs themselves:

```c
/* DO */
typedef struct ACL_Settings
{
    bool enable_reporting;
    int  timeout_ms;
} ACL_Settings;

/* Caller zero-initializes: */
ACL_Settings s = {0};
s.enable_reporting = true;

/* DON'T */
typedef struct ACL_Settings
{
    bool enable_reporting = true;   /* C++ only */
    int  timeout_ms = 5000;         /* C++ only */
} ACL_Settings;
```

---

## No-argument functions must use `(void)`

In C, a function declared with empty parentheses `f()` means "function with unspecified parameters" — not "function with no parameters". This is deprecated in all versions of C and triggers `-Wstrict-prototypes`. Use `(void)` explicitly to declare a function that takes no arguments:

```c
/* DO */
ACL_DLLEXPORT bool ACL_PauseTimeline(void);
ACL_DLLEXPORT ACL_TimelineStatus ACL_GetTimelineStatus(void);

/* DON'T — "unspecified parameters" in C, deprecated */
ACL_DLLEXPORT bool ACL_PauseTimeline();
ACL_DLLEXPORT ACL_TimelineStatus ACL_GetTimelineStatus();
```

In C++, `f()` and `f(void)` are equivalent, so this change is backward-compatible with C++ consumers.

---

## No reference parameters

C has no references. Use `const T*` instead of `const T&` for input pointer parameters:

```c
/* DO */
bool ACL_Initialize(const ACL_TestAutomationSettings* settings);

/* DON'T */
bool ACL_Initialize(const ACL_TestAutomationSettings& settings);  /* C++ only */
```

---

## Enum value naming

C enums are **not scoped** — their values are injected directly into the global namespace. To avoid collisions with other libraries, every enum value must carry the project prefix:

```c
/* DO */
typedef enum ACL_TimelineState
{
    ACL_TIMELINE_IDLE    = 0,
    ACL_TIMELINE_RUNNING = 1,
    ACL_TIMELINE_PAUSED  = 2
} ACL_TimelineState;

/* DON'T — TIMELINE_IDLE pollutes the global namespace */
typedef enum ACL_TimelineState
{
    TIMELINE_IDLE    = 0,
    TIMELINE_RUNNING = 1,
    TIMELINE_PAUSED  = 2
} ACL_TimelineState;
```

---

## Export macro

```c
#ifdef _WIN32
#ifdef ACL_COMPILING_DLL
#define ACL_DLLEXPORT __declspec(dllexport)
#else
#define ACL_DLLEXPORT __declspec(dllimport)
#endif
#endif
#ifndef ACL_DLLEXPORT
#define ACL_DLLEXPORT
#endif
```

---

## `extern "C"` wrapper

Wrap all declarations in an `extern "C"` block so C++ compilers use C linkage (no name mangling):

```c
#ifdef __cplusplus
extern "C"
{
#endif

/* ... all type definitions and function declarations ... */

#ifdef __cplusplus
}
#endif
```

---

## Header structure

Recommended order within the file:

1. Copyright / license comment
2. Include guard (`#ifndef`)
3. `ACL_DLLEXPORT` macro
4. `#ifndef __cplusplus` / `#include <stdbool.h>` / `#endif`
5. `#ifdef __cplusplus` / `extern "C"` / `{`
6. `#define` constants
7. Type definitions (structs and enums), in dependency order
8. Exported function declarations
9. Delegate typedef + registration function pairs
10. `#ifdef __cplusplus` / `}` / `#endif`
11. `#endif /* guard */`
