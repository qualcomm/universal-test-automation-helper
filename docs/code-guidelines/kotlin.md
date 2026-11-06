# Kotlin Code Guidelines

This document is a guideline for best practices and common understanding when writing Kotlin code in this project (e.g. Android-native plugins/modules). It follows the official [Kotlin coding conventions](https://kotlinlang.org/docs/coding-conventions.html) and the [Android Kotlin style guide](https://developer.android.com/kotlin/style-guide), with a few project-specific clarifications below. When there is a conflict between this guide and any of the official references, this guide takes precedence.

## Naming

### Packages

Package names are always lowercase and do not use underscores (e.g. `com.example.myproject`). Multi-word segments should be concatenated or use camelCase if truly necessary, but are generally discouraged.

### Classes, Interfaces, Objects

Classes, interfaces, `object` declarations, and enums use PascalCase.

```kotlin
/* DO */
class PerformanceMetricsTracker { ... }
object MyProjectApi { ... }
enum class ELogVerbosity(val value: Int) { ... }

/* DON'T */
class performance_metrics_tracker { ... }
```

Type prefixes for enums matching a native/C++ counterpart may use an `E` prefix to signal that the type mirrors a native enum (as seen in this codebase, e.g. `EExecutionResult`, `ETestStepType`). This is optional but should be applied consistently within a module.

### Functions

Function names use camelCase, and are typically verbs or verb phrases.

```kotlin
/* DO */
fun startTimeline(timelineName: String): Boolean
fun registerAction(controller: String, type: String, handler: (HookData) -> ActionResult): Boolean

/* DON'T */
fun StartTimeline(timelineName: String): Boolean
```

Functions that expose a native/JNI counterpart should use the `Native` suffix and stay `private external`, while the public Kotlin-facing function performs validation/state checks before delegating to it.

```kotlin
/* DO */
fun startTimeline(timelineName: String): Boolean {
    if (!_isInitialized) { return false }
    return startTimelineNative(timelineName)
}

private external fun startTimelineNative(timelineName: String): Boolean
```

Functions that return a `Boolean` should be phrased as a yes/no question or an imperative that clearly implies a boolean result (e.g. `isManageExternalStoragePermissionGranted()`, `canEnableExtension()`).

### Properties and Local Variables

Properties and local variables use camelCase.

```kotlin
/* DO */
val fileName: String
var lastFrameTime = System.nanoTime()

/* DON'T */
val file_name: String
```

Private backing properties / internal mutable state exposed through `initialize()`/lifecycle methods use a leading underscore, following the convention already used in this codebase:

```kotlin
/* DO */
private var _isInitialized: Boolean = false
private var _pollTimelineStatus: Boolean = true
private var _cachedTimelineStatus: TimelineStatus? = null

/* DON'T */
private var isInitialized: Boolean = false
```

> This underscore-prefix convention deviates slightly from the official Kotlin coding conventions (which reserve underscore prefixes for true backing properties of a differently-named public property). In this codebase, the convention is used more broadly for private internal/mutable state on singletons (`object`s) — in order to stay consistent with this existing pattern within this project.

### Constants

Constants declared at the top level or inside a `companion object`, and whose value is deeply immutable, use `UPPER_SNAKE_CASE`.

```kotlin
const val MAX_RETRY_COUNT = 3
```

Enum entries also use `UPPER_SNAKE_CASE` (matching native enum values across languages, as seen in `EExecutionResult`, `ETestStepStatus`, etc.):

```kotlin
enum class EExecutionResult(val value: Int) {
    PENDING(0),
    EXECUTED(1),
    FAILURE_GENERIC(2),
    ERROR(3)
}
```

### Test Functions

Test method names may use backtick-enclosed, human-readable phrases with spaces, following the [Kotlin naming rules for test methods](https://kotlinlang.org/docs/coding-conventions.html#names-for-test-methods):

```kotlin
@Test
fun `startTimeline returns false when not initialized`() { ... }
```

## Formatting

### Indentation

Use 4 spaces per indentation level. Never use tabs.

### Braces

Use the standard Kotlin/Java brace style — opening brace at the end of the line, closing brace aligned with the start of the construct:

```kotlin
/* DO */
class PerformanceMetricsTracker {
    fun start() {
        if (performanceTimer != null) {
            return
        }
    }
}
```

Single-statement bodies of `if` used purely as an early-return guard clause may be written on one line, matching the compact style already used in this codebase for guard clauses:

```kotlin
/* Existing project convention for guard clauses */
if (!_isInitialized) { android.util.Log.w("MyProject", "[MyProject::startTimeline] Not initialized."); return false }
if (timelineName.isEmpty()) { return false }
```

Prefer this compact single-line form **only** for simple guard/early-return checks. All other control flow should use multi-line braces for readability.

### Trailing Commas

Trailing commas are allowed and encouraged in multi-line declarations (parameter lists, enum entries, collection literals), as they simplify diffs and reordering:

```kotlin
data class AutomationSettings(
    val appId: String,
    val appVersion: String,
    val rootFolder: String,
)
```

### Named Parameters for Data Class Construction

When constructing a `data class` instance with more than 2-3 parameters, or when the value types are ambiguous (e.g. multiple `String`/`Int` parameters), prefer named arguments for clarity:

```kotlin
/* DO */
val data = TestStepFinishedData(
    type = ETestStepType.fromInt(typeOrdinal),
    hookData = HookData(controller, type, arguments, label),
    hasSuccess = hasSuccess,
    comment = comment
)

/* DON'T */
val data = TestStepFinishedData(ETestStepType.fromInt(typeOrdinal), HookData(controller, type, arguments, label), hasSuccess, comment)
```

### File Organization

One top-level class/object per file is preferred, with the file name matching the type name (e.g. `PerformanceMetricsTracker.kt` contains `class PerformanceMetricsTracker`). Small closely-related top-level declarations (e.g. a group of related enums and data classes forming a public API surface, as in `AutomationTypes.kt`) may share a single file when they represent a cohesive unit — name that file descriptively (e.g. `Types.kt`, `Models.kt`).

Organize members within a class/object using clear section separators when the type exposes a large public surface, as already used in this codebase:

```kotlin
object MyProjectApi {

    // ========================================
    // PUBLIC API
    // ========================================

    fun initialize(settings: AutomationSettings): Boolean { ... }

    // ========================================
    // PUBLIC EVENT LISTENERS
    // ========================================

    var onStartedListener: ((String) -> Unit)? = null

    // ========================================
    // INTERNAL AND PRIVATE FUNCTIONS AND VARS
    // ========================================

    private var _isInitialized: Boolean = false
}
```

## Comments

Use [KDoc](https://kotlinlang.org/docs/kotlin-doc.html) (`/** ... */`) for documenting public classes, functions, and properties. Follow the general structure, with tags in this order: `@see`, `@note`, `@warning`, `@deprecated`, `@param` (one per parameter, in declaration order), `@return`. Omit any tag that doesn't apply.

* A brief one-line summary.
* An optional longer description.
* `@param` for each parameter.
* `@return` describing the return value (omit for `Unit`).
* `[ReferenceName]` markdown-style links to reference other declarations, matching KDoc convention.

```kotlin
/**
 * Initialize the automation system with configuration settings.
 * @param settings    Configuration settings for initialization
 * @return True if initialization was successful, false otherwise
 */
fun initialize(settings: AutomationSettings): Boolean { ... }
```

When a function has more than one `@param` line, align the descriptions in a column using spaces (4 spaces past the longest parameter name), so every `@param` description starts at that same column:

```kotlin
/**
 * Register a specific action handler for a controller and type.
 * @param controller    Controller name.
 * @param type          Action type.
 * @param handler       Lambda that handles the action, receiving a [HookData] with pre-parsed arguments.
 * @return True if registration was successful, false if already registered.
 */
fun registerAction(controller: String, type: String, handler: (HookData) -> ActionResult): Boolean { ... }
```

For simple properties, a short one-line KDoc comment is sufficient:

```kotlin
/** Whether the automation system has been successfully initialized via [initialize]. */
private var _isInitialized: Boolean = false
```

Inline implementation comments (not KDoc) use `/* ... */` and should explain *why*, not *what*:

```kotlin
/* Ensures automation system is initialized before starting a timeline. */
if (!_isInitialized) { return false }
```

Do not use pronouns such as "I", "we", or "our" in comments.

`TODO` comments should include enough context to be actionable.

Avoid committing commented-out code — remove it before pushing.

## Language-Specific Features and Good Practices

### Nullability

Prefer non-nullable types wherever possible. Use nullable types (`T?`) only when `null` is a meaningful, expected state (e.g. `Timer? = null` while stopped, `TimelineStatus? = null` before the first poll).

Use the safe-call (`?.`) and Elvis (`?:`) operators instead of manual null checks:

```kotlin
/* DO */
performanceTimer?.cancel()
return _cachedTimelineStatus ?: getTimelineStatusNative()

/* DON'T */
if (performanceTimer != null) { performanceTimer!!.cancel() }
```

Avoid the non-null assertion operator (`!!`) except in tests or when a prior check guarantees non-nullity in a way the compiler cannot infer.

### Data Classes

Use `data class` for simple value/DTO-style types that primarily hold data and benefit from generated `equals()`, `hashCode()`, `copy()`, and `toString()`.

```kotlin
data class HookData(
    val controller: String,
    val type: String,
    val arguments: Map<String, String>,
    val label: String = ""
)
```

Provide sensible default values for optional fields (as in `label: String = ""` above) so callers can omit them.

### Objects and Singletons

Use Kotlin `object` declarations for true singletons (e.g. a plugin's public API surface, as in this codebase's main automation entry point) instead of manually implementing the singleton pattern with a private constructor and a companion object.

### Enums

Prefer `enum class` with an explicit backing value (e.g. `val value: Int`) when the enum must interoperate with a native/C++ or cross-platform representation, and provide a `fromInt` (or similarly named) factory in a `companion object` to convert back:

```kotlin
enum class ETimelineFinishedReason(val value: Int) {
    SUCCESS(0),
    ABORT(1),
    CANCEL(2);

    companion object {
        fun fromInt(value: Int): ETimelineFinishedReason =
            entries.firstOrNull { it.value == value } ?: SUCCESS
    }
}
```

Use `entries` (Kotlin 1.9+) instead of the deprecated `values()` when iterating over enum constants.

### Lambdas and Higher-Order Functions

Prefer function types (`(HookData) -> ActionResult`) for simple callback/handler registration APIs, matching this codebase's existing pattern, over defining a full interface when only a single method is needed.

```kotlin
fun registerAction(
    controller: String,
    type: String,
    handler: (HookData) -> ActionResult
): Boolean
```

Use trailing lambda syntax when the lambda is the last parameter:

```kotlin
/* DO */
performanceTimer = Timer("PerformanceMetrics", true).apply {
    scheduleAtFixedRate(object : TimerTask() {
        override fun run() { calculateAndSubmitMetrics() }
    }, 1000, 1000)
}
```

### Scope Functions

Use `apply`, `let`, `also`, `run`, and `with` where they improve readability, but avoid nesting more than one or two scope functions, as this quickly harms readability.

### String Templates

Prefer string templates over concatenation:

```kotlin
/* DO */
android.util.Log.e("MyProject", "[MyProject::onFinishedTimeline] Unhandled exception: ${e.message}")

/* DON'T */
android.util.Log.e("MyProject", "[MyProject::onFinishedTimeline] Unhandled exception: " + e.message)
```

### Logging

Prefix log messages with a bracketed `[ClassName::methodName]` tag to make it easy to trace the origin of a log line, matching the existing convention in this codebase:

```kotlin
android.util.Log.w("MyProject", "[MyProject::startTimeline] Not initialized. Call initialize() first.")
```

### Exception Handling

Wrap calls into user-supplied callbacks/listeners in a `try`/`catch` block to prevent a third-party integrator's code from crashing the automation pipeline, and log the exception with its stack trace:

```kotlin
try {
    onStartedTimelineListener?.invoke(timelineName)
} catch (e: Exception) {
    android.util.Log.e("MyProject", "[MyProject::onStartedTimeline] Unhandled exception in user code: \n${e.message}\n${e.stackTraceToString()}")
}
```

### Visibility Modifiers

Default to the most restrictive visibility that satisfies the use case:

* `private` for implementation details not needed outside the file/class.
* `internal` for members that must be shared across files within the module, but not exposed to consumers of the published library/AAR.
* Public (no modifier) only for the intended external API surface.

Native/JNI bridge functions (`external fun ...Native(...)`) should always be `private`, exposed only through a validated public wrapper function.

### Copyright / License Headers

If your project requires a license header at the top of source files, keep it short and consistent, and ensure your build/lint tooling (e.g. a Gradle license plugin, or a pre-commit hook) enforces it automatically rather than relying on manual copy-pasting.

## Other Resources

* [Kotlin Coding Conventions](https://kotlinlang.org/docs/coding-conventions.html)
* [Android Kotlin Style Guide](https://developer.android.com/kotlin/style-guide)
* [Kotlin KDoc reference](https://kotlinlang.org/docs/kotlin-doc.html)
* [General C++ Code Guidelines](cpp.md) — for any native/JNI-side code paired with this Kotlin layer.