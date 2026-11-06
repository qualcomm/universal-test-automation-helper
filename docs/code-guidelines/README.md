# Code Guidelines

This directory contains coding style and best-practice guidelines for the languages and engines supported by this project. They exist to keep the codebase consistent, readable, and easy to maintain across contributors and platforms.

These guides are **not exhaustive** and should evolve over time. When a question isn't answered here, prefer consistency with the surrounding code and the linked external references.

## Available guides

| Guide | Scope |
| --- | --- |
| [C++ Code Guidelines](cpp.md) | General-purpose C++ conventions applicable to any module in this project |
| [C Public API Guidelines](c-public-api.md) | Rules specific to writing a C-compatible public API header, extending the C++ guide |
| [Unreal C++ Code Guidelines](unreal-cpp.md) | C++ conventions specific to Unreal Engine plugins/modules, extending the general C++ guide |
| [Unreal Blueprints Guidelines](unreal-blueprints.md) | Naming and best practices for Unreal Blueprint assets and graphs |
| [Unity C# Code Guidelines](unity-csharp.md) | C# conventions for Unity plugins/modules |
| [Godot GDScript Code Guidelines](godot-gdscript.md) | GDScript conventions for Godot plugins/modules |
| [Kotlin Code Guidelines](kotlin.md) | Kotlin conventions for Android-native plugins/modules |
| [Java Code Guidelines](java.md) | Java conventions for Android-native bridge libraries |
| [Python Code Guidelines](python.md) | Python conventions for build/release tooling and test scripts |

## How to use these guides

* If you are writing plain C++ (e.g. shared/native libraries), follow [`cpp.md`](cpp.md).
* If you are writing a **C-compatible public API header** (e.g. a library header that must compile under a C compiler), follow [`c-public-api.md`](c-public-api.md), which extends the C++ guide with C-specific constraints.
* If you are writing Unreal Engine C++, follow [`unreal-cpp.md`](unreal-cpp.md), which extends the general C++ guide with Unreal-specific rules.
* If you are working with Unreal Blueprints, follow [`unreal-blueprints.md`](unreal-blueprints.md).
* If you are writing Unity C# code, follow [`unity-csharp.md`](unity-csharp.md).
* If you are writing Godot GDScript, follow [`godot-gdscript.md`](godot-gdscript.md).
* If you are writing Kotlin (e.g. Android-native plugins), follow [`kotlin.md`](kotlin.md).
* If you are writing Java (e.g. Android-native bridge libraries), follow [`java.md`](java.md).
* If you are writing Python (e.g. build/release tooling or test scripts), follow [`python.md`](python.md).

> **Note on naming examples:** Some examples use a generic `MyProject` / `MYPROJECT_` placeholder to illustrate project-specific prefixes (namespaces, macros, asset prefixes, etc.). Replace these placeholders with your own project's naming convention, and stay consistent with whatever choice is made across the codebase.

## Precedence

When there is a conflict between one of these guides and an external reference it links to, **this guide takes precedence**. When there is a conflict between these guides and existing code that hasn't been migrated yet, follow the existing convention of that file/module until it is updated.

## Contributing to These Guidelines

All guides in this directory follow a common template:

1. Title + short intro paragraph, following this exact sentence structure: *"This document is a guideline for best practices and common understanding when [writing/developing] `<Language/Engine>` code in this project (e.g. `<representative examples>`). It follows/extends [Official Standard](link) (and [Official Standard 2](link), if applicable), with a few project-specific clarifications below. When there is a conflict between this guide and any of the official references, this guide takes precedence."* If the guide extends multiple standards or none at all, adapt the middle sentence accordingly but keep the same overall shape and always end with the precedence sentence.
2. **Naming**
3. **Formatting**
4. **Comments** / **Documentation Comments**
5. Language/engine-specific features or good practices
6. **Linting Tools** (optional, only if applicable tooling exists)
7. **Other Resources** (external reference links, always last)

When adding a new guide or updating an existing one:

* Follow the template above for consistency across all guides.
* Review the project's existing real code first to capture conventions already in practice, then cross-check against the relevant official public style guide for anything not covered.
* Keep all content free of internal/confidential information and links — this repository is open source.
* Add the new guide to the table above and to the "How to use these guides" list.

To propose a change, open a pull request modifying the relevant file(s) in this directory.
