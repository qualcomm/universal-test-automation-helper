# Java Code Guidelines

This document is a guideline for best practices and common understanding when writing Java code in this project (e.g. Android-native native-bridge libraries). It follows the [Google Java Style Guide](https://google.github.io/styleguide/javaguide.html), with a few project-specific clarifications below. When there is a conflict between this guide and the official reference, this guide takes precedence.

## Naming

### Packages

Package names are all lowercase, with consecutive words simply concatenated (no underscores), e.g. `com.example.myproject.util`.

### Files

The source file name is the case-sensitive name of the top-level class it contains, plus the `.java` extension. Exactly one top-level class is declared per file.

```java
/* DO */
CoreAPI.java   // contains: public final class CoreAPI { ... }
/* DON'T */
core_api.java
```

### Classes and Interfaces

Class, interface, and enum names use UpperCamelCase (PascalCase). Class names are typically nouns or noun phrases.

```java
/* DO */
public final class CoreAPI { ... }
public class ActionIntentReceiver extends BroadcastReceiver { ... }

/* DON'T */
public class actionIntentReceiver { ... }
```

Implementation classes for a given interface/role often reuse the role name with a descriptive suffix, matching the pattern already used in this codebase (e.g. `ActionIntentReceiverInitializer implements Initializer<ActionIntentReceiver>`).

### Methods

Method names use lowerCamelCase and are typically verbs or verb phrases.

```java
/* DO */
public static boolean isManageExternalStoragePermissionGranted() { ... }
public static boolean launchIntentManageExternalStoragePermission(Context context) { ... }
```

Native (JNI) methods bound to a shared library may use UpperCamelCase to visually distinguish them from regular Java methods, matching the existing convention in this codebase:

```java
public static native void EnqueuePriorityAction(String name, String args, int timeout, boolean abortOnFail);
public static native void EnqueuePriorityAssertion(String name, String args, int duration, int timeout, boolean abortOnFail);
public static native void AutoStartTimeline(String name);
```

> This deviates from the Google Java Style Guide's method-naming rule (which mandates lowerCamelCase for all methods). Keep this UpperCamelCase convention scoped strictly to `native` method declarations that bridge to C++, so the distinction from regular Java API surface stays visually obvious. All other methods must use lowerCamelCase per the official guide.

### Constants

Constant fields (`static final` with a deeply immutable type and no observable side effects) use `CONSTANT_CASE` — all uppercase words separated by underscores.

```java
/* DO */
static final String TAG = "BroadcastReceiver";
/* DON'T */
static final String tag = "BroadcastReceiver";
```

### Non-Constant Fields and Local Variables

Non-constant field names and local variable names use lowerCamelCase.

```java
/* DO */
String bundlePackageName;
int timeout;
/* DON'T */
String bundle_package_name;
```

### Parameters

Parameter names use lowerCamelCase and should be descriptive, avoiding single-letter names except for very short-lived loop variables.

```java
public boolean hasExtra(Activity activity, String key) { ... }
```

## Formatting

### Braces

Braces are used with `if`, `else`, `for`, `do`, and `while` statements, even when the body is empty or contains only a single statement (K&R style: opening brace at the end of the line, `else`/`catch`/`finally` on the same line as the preceding closing brace).

```java
/* DO */
if (!intent.hasExtra("name")) {
    Log.w(TAG, "Missing 'name' extra.");
    return;
}

/* DON'T */
if (!intent.hasExtra("name"))
    return;
```

### Indentation

Use 4 spaces for indentation, never tabs. Each time a new block or block-like construct is opened, the indent increases by 4 spaces; it returns to the previous level when the block ends.

### One Statement Per Line

Each statement is followed by a line break — do not chain multiple statements on a single line.

### Import Statements

Do not use wildcard imports (`import package.*;`). Imports are grouped and typically ordered: static imports first, then normal imports, alphabetized within each group.

```java
/* DO */
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;

import androidx.core.content.ContextCompat;

import com.example.myproject.CoreAPI;

/* DON'T */
import android.content.*;
```

## Comments

Use Javadoc (`/** ... */`) for documenting public classes, methods, and fields intended to be part of the public API surface. Javadoc precedes the element it documents.

```java
/**
 * Manually enqueue a new high priority action.
 * This queue will run immediately after the current step ends.
 * @param name          Action to play.
 * @param args          Action arguments.
 * @param timeout       Action timeout.
 * @param abortOnFail   Indicates if the action should abort on failure.
 */
public static native void enqueuePriorityAction(String name, String args, int timeout, boolean abortOnFail);
```

Align multi-parameter Javadoc `@param` descriptions for readability, as shown above, when a method has several parameters.

Regular (non-Javadoc) comments use `//` for single-line explanations and should explain *why*, not *what* — the code itself should make the "what" clear.

```java
/* DO */
// Search for config_reader.py in parent directories
...

/* DON'T */
// loop
for (...) { ... }
```

`TODO` comments should include enough context to be actionable:

```java
// TODO: Replace with a proper permission-request flow once minSdk allows it.
```

## Language-Specific Features and Good Practices

### `@Override`

Always annotate an overriding method or implementation of an interface method with `@Override`.

```java
@Override
public void onReceive(Context context, Intent intent) { ... }
```

### Utility Classes

A class that exists purely to hold `static` members (no instance state) should be declared `final` and typically has no public constructor, matching the pattern already used in this codebase:

```java
public final class CoreAPI {
    public static boolean isManageExternalStoragePermissionGranted() { ... }
    ...
}
```

### Exceptions

Do not silently ignore a caught exception (an empty `catch` block). At minimum, log it or add a comment explaining why it is safe to ignore.

### Static Members

Access static members through the class name, not through an instance reference.

```java
/* DO */
CoreAPI.EnqueuePriorityAction(name, args, timeout, abortOnFail);
/* DON'T */
coreApiInstance.EnqueuePriorityAction(name, args, timeout, abortOnFail);
```

### Null Handling

Guard against `null` explicitly when a value may legitimately be absent (e.g. an optional `Intent` extra), rather than relying on exceptions for control flow:

```java
String name = intent.getStringExtra("name");
if (name == null) { name = ""; }
```

### Android-Specific Patterns

`BroadcastReceiver` subclasses that need construction-time setup (e.g. registering the receiver) should accept a `Context` in their constructor and perform registration there, keeping `onReceive` focused purely on handling the incoming `Intent`.

Pair each `BroadcastReceiver` (or similar component needing early registration) with a small `androidx.startup.Initializer` implementation whose `create()` method constructs it, and whose `dependencies()` declares any startup ordering requirements — this keeps app-startup wiring declarative and testable.

## Linting Tools

* **[Checkstyle](https://checkstyle.org/)** — enforces naming, formatting, and structural conventions (e.g. brace style, import ordering) automatically. Configure a `checkstyle.xml` for your module based on Google's checks, adjusted for the deviations documented above (e.g. `native` JNI bridge method naming).

By convention in this repository, per-module linter configuration files (e.g. `checkstyle.xml`) live at the root of the module (e.g. `Libraries/AutomationCoreLibrary/`), kept independent of the build system configuration.

## Other Resources

* [Google Java Style Guide](https://google.github.io/styleguide/javaguide.html)
* [General C++ Code Guidelines](cpp.md) — for any native/JNI-side code paired with this Java layer.
* [Kotlin Code Guidelines](kotlin.md) — for Kotlin modules in this project that interoperate with Java code.
