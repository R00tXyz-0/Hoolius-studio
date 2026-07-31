# Hoolius Doctor Architecture

## 1. High-Level Overview

### What is `doctor.c`?

`doctor.c` is the **orchestrator** of the `hoolius doctor` command. It does not perform detection or checking itself — instead, it coordinates three phases in sequence:

1. **Detect** what technologies exist in the project
2. **Check** the environment for each detected technology
3. **Report** the results

Think of it as a **conductor** leading an orchestra: the conductor doesn't play any instrument, but decides when each section plays and ensures everything comes together harmoniously.

### Why does this file exist?

Before the refactor, `doctor.c` was tightly coupled to a single `ProjectLanguages` struct and called language checkers directly via a flat `check_environment()` function. This meant:

- Adding a new language required editing `doctor.c`
- Detection and checking were interleaved
- The output formatting was mixed with business logic

Separating these concerns into an orchestrator makes the system **modular**, **extensible**, and **testable**. You can add a new technology without touching `doctor.c` at all — just register a new detector and checker.

### How it fits into the Hoolius architecture

```
main.c
  │
  ├── hoolius help      → help.c
  ├── hoolius version   → version.c
  ├── hoolius init      → init.c
  └── hoolius doctor    → doctor.c     ← YOU ARE HERE
                                │
                    ┌───────────┼───────────┐
                    │           │           │
              detector/    checkers/     report/
              (detect)     (validate)    (output)
```

The user runs `hoolius doctor` → `main.c` parses `argv` and calls `doctor_show()` → `doctor.c` orchestrates detect → check → report.

### Architecture diagram (ASCII)

```
┌─────────────────────────────────────────────────────────────────┐
│                        doctor_show()                             │
│                                                                  │
│   ┌──────────────────────┐                                       │
│   │  1. REGISTER         │  ← register_lang_detectors()         │
│   │     all detectors    │  ← register_web_detectors()          │
│   │     and checkers     │  ← register_lang_checkers()          │
│   └──────────┬───────────┘  ← register_web_checkers()          │
│              │              ← register_extra_checkers()         │
│              ▼                                                   │
│   ┌──────────────────────┐                                       │
│   │  2. DETECT           │  → detect_all()                      │
│   │     scan filesystem  │     │                                 │
│   │     for technologies │     ├─ detector #1 (lang_c)          │
│   └──────────┬───────────┘     ├─ detector #2 (lang_python)      │
│              │                 ├─ detector #3 (detect_node)      │
│              ▼                 ├─ detector #4 (detect_react)     │
│   ┌──────────────────────┐     └─ ... up to 64 detectors        │
│   │  3. REPORT           │                                       │
│   │     print detected   │  → print_detection_report()          │
│   │     technologies     │                                       │
│   └──────────┬───────────┘                                       │
│              │                                                   │
│              ▼                                                   │
│   ┌──────────────────────┐                                       │
│   │  4. CHECK            │  → run_checkers(stack)               │
│   │     for each tech,   │     │                                 │
│   │     validate env     │     ├─ checker_c_env()  (if C found) │
│   └──────────┬───────────┘     ├─ checker_python_env() (if Py)  │
│              │                 └─ ...                            │
│              ▼                                                   │
│   ┌──────────────────────┐                                       │
│   │  5. SUMMARY          │  → print_summary()                   │
│   │     Ready or not     │                                       │
│   └──────────────────────┘                                       │
└─────────────────────────────────────────────────────────────────┘
```

---

## 2. Execution Flow

Here is exactly what happens, step by step, from the moment you type:

```bash
hoolius doctor
```

### Step 0: `main.c` dispatches the command

```c
// main.c (line 36-40)
if (strcmp(argv[1], "doctor") == 0)
{
    doctor_show();
    return 0;
}
```

`main.c` checks `argv[1]`, sees `"doctor"`, and calls `doctor_show()`. No arguments are parsed — the doctor command is self-contained.

### Step 1: `doctor_show()` begins

```c
void doctor_show(void)
{
```

We enter the orchestrator. At this point, nothing has been detected or checked. The function will build the system from scratch.

### Step 2: Register all detectors and checkers

```c
    register_lang_detectors();
    register_web_detectors();
    register_lang_checkers();
    register_web_checkers();
    register_extra_checkers();
```

Each `register_*()` function populates a **static array** in its respective module:

- `detector.c` maintains a `static DetectorEntry detectors[64]` array
- `checkers.c` maintains a `static CheckerEntry checkers[64]` array

**What gets registered?**

| Call | Number | Examples |
|---|---|---|
| `register_lang_detectors()` | 11 | C, C++, Python, Java, Go, Rust, C#, Dart, Swift, Ruby, PHP |
| `register_web_detectors()` | 8 | Node.js, JavaScript, TypeScript, React, Vite, Next.js, Express, NestJS |
| `register_lang_checkers()` | 11 | C env, C++ env, Python env, Java env, ... |
| `register_web_checkers()` | 8 | Node.js env, TypeScript env, React env, ... |
| `register_extra_checkers()` | 3 | Flutter env, Zig env, Lua env |

Each entry is a struct pairing a **name** (string like `"C"` or `"React"`) with a **function pointer** to its detect or check function.

**Why register at runtime instead of compile time?** Because C doesn't have constructors like C++. The registration pattern gives us the same **open/closed benefit** — new technologies can be added by writing a new `.c` file with its own `register_*()` call, without modifying any existing file.

### Step 3: Detect all technologies

```c
    TechStack stack = detect_all();
```

`detect_all()` iterates over the registered detector array:

```c
TechStack detect_all(void)
{
    TechStack stack;
    memset(&stack, 0, sizeof(stack));

    for (int i = 0; i < detector_count; i++)
        detectors[i].detect(&stack);

    return stack;
}
```

Each detector function checks for specific **signals** on the filesystem:

| Detector | Signals checked |
|---|---|
| `detect_c()` | `CMakeLists.txt`, `Makefile`, `*.c` files |
| `detect_node()` | `package.json`, `.nvmrc`, `node_modules/` |
| `detect_react()` | `"react"` in `package.json` dependencies |
| `detect_typescript()` | `tsconfig.json`, `*.ts`/`*.tsx` files, `"typescript"` in devDependencies |
| `detect_vite()` | `vite.config.*`, `"vite"` in devDependencies |
| ... | ... |

When a detector finds a match, it calls `add_tech(&stack, "Name")` which appends to the `TechStack` array.

**Multiple technologies can be detected** — a project with `main.c`, `package.json`, and `"react"` as a dependency will detect C, Node.js, JavaScript, and React simultaneously.

The result is a `TechStack` — a simple array of `Technology` structs:

```c
typedef struct {
    char name[48];   // e.g. "C", "React", "Node.js"
    int  detected;   // 1 if present
} Technology;

typedef struct {
    Technology items[64];
    int        count;
} TechStack;
```

### Step 4: Print the detection report

```c
    print_detection_report(&stack);
```

`print_detection_report()` in `report.c` iterates the stack and prints:

```
----------------------------------------
Detected Technologies
----------------------------------------

[OK] C
[OK] Node.js
```

If nothing was found, it prints `[X] No supported technologies detected.` and the function returns early — no checking or summary for empty projects.

### Step 5: Run environment checkers

```c
    if (stack.count > 0)
    {
        checker_reset_count();
        run_checkers(&stack);
```

`run_checkers()` iterates the registered checker array and **only runs checkers for detected technologies**:

```c
void run_checkers(const TechStack *stack)
{
    for (int i = 0; i < checker_count; i++)
        if (tech_detected(stack, checkers[i].tech_name))
            checkers[i].check();
}
```

The `tech_detected()` helper scans the stack for a matching name. This means if only C and Node.js are detected, only `check_c_env()` and `check_node_env()` run — no wasted checks for C++, Python, or React.

Each checker function:

1. Prints a section header: `"C Environment"` inside a boxed separator
2. Checks each required tool using `command_exists()` (runs `where` on Windows, `which` on Linux/macOS)
3. Prints `[OK]` + version for found tools, `[X]` for missing required tools, `[!]` for optional tools
4. Increments a global `missing_count` for each `[X]` item

### Step 6: Print the summary

```c
        print_summary(stack.count, missing_count);
    }
}
```

The summary shows:

```
----------------------------------------
Summary
----------------------------------------

Technologies : 2
Status       : Not Ready

Missing components: 1
```

If `missing_count` is zero, status becomes `Ready`.

### Summary of the full call chain

```
User runs: hoolius doctor
  │
  main.c → doctor_show()
  │
  ├── register_lang_detectors()          Populate detector registry
  ├── register_web_detectors()           Populate detector registry
  ├── register_lang_checkers()           Populate checker registry
  ├── register_web_checkers()            Populate checker registry
  ├── register_extra_checkers()          Populate checker registry
  │
  ├── detect_all()                       Scan filesystem
  │     ├── detector[0]  → C detection
  │     ├── detector[1]  → C++ detection
  │     ├── detector[2]  → Python detection
  │     ├── ...
  │     └── detector[18] → Lua detection
  │
  ├── print_detection_report(stack)      Print what was found
  │
  ├── run_checkers(stack)                Validate environment
  │     ├── if C found      → check_c_env()
  │     ├── if Python found → check_python_env()
  │     └── ...
  │
  └── print_summary()                    Ready or not
```

---

## 3. Registration System in Detail

The registration pattern is the architectural backbone. Here is how it works:

### Detector registration

```c
// detector.h
typedef int (*DetectFn)(TechStack *stack);

typedef struct {
    char     name[48];
    DetectFn detect;
} DetectorEntry;

void register_detector(const DetectorEntry *entry);
```

```c
// detector.c
static DetectorEntry detectors[64];
static int detector_count = 0;

void register_detector(const DetectorEntry *entry)
{
    if (detector_count >= 64) return;
    detectors[detector_count++] = *entry;  // shallow copy
}
```

Each detector file calls `register_detector()` from its `register_*()` function:

```c
// detector_web.c
void register_web_detectors(void)
{
    static DetectorEntry entries[] = {
        {"Node.js",     detect_node},
        {"JavaScript",  detect_javascript},
        {"TypeScript",  detect_typescript},
        {"React",       detect_react},
        // ...
    };
    for (size_t i = 0; i < count; i++)
        register_detector(&entries[i]);
}
```

### Why this design?

1. **Open for extension, closed for modification** — Adding Vue detection? Create `detector_vue.c` with `register_vue_detector()`. No existing file changes.

2. **No dynamic memory** — The fixed array (64 entries) avoids `malloc()`, keeping the code simple and leak-free.

3. **Deterministic order** — Detectors run in registration order. Language detectors registered first, framework detectors second. This means base technologies (C, Node.js) are detected before frameworks (React, Next.js) — though order doesn't currently matter since detectors are independent.

4. **Single responsibility** — Each detector function checks exactly one technology. They are tiny, focused, and testable in isolation.

### Checker registration

The checker registry works identically:

```c
typedef void (*CheckFn)(void);

typedef struct {
    char    tech_name[48];  // must match detector name exactly
    CheckFn check;
} CheckerEntry;
```

The **name matching** is the link between detection and checking. If `detect_node()` adds `"Node.js"` to the stack, then the checker registered as `{"Node.js", check_node_env}` will be called. The names are the foreign key.

---

## 4. Key Design Decisions

### Decision 1: Separate detection from checking

**Why not combine them?** The original `detector.c` returned a struct that was both a detection result and a checklist for env checks. This coupling meant:

- You couldn't know what was detected without also triggering checks
- Adding a new tech meant editing the struct AND the check function AND the dispatch function

**Now**: Detection produces a `TechStack`. Checkers read the stack. They communicate through data, not code. You can replace either side independently.

### Decision 2: Registration over compile-time lists

**Why not a central `detect_all()` switch statement?** A switch case in `detect_all()` would need modification for every new technology. The registration pattern inverts this — new technologies add themselves.

### Decision 3: Fixed-size arrays over dynamic allocation

**Why not use `malloc()`?** Embedded/CLI tools benefit from predictable memory. A 64-entry limit gives room for 40+ more technologies without the complexity (and potential bugs) of dynamic allocation. If 64 is ever exceeded, the constant is trivially changed.

### Decision 4: Static registry per compilation unit

**Why not a single global registry?** Each module (`detector.c`, `checkers.c`) owns its own registry. This prevents cross-contamination — detectors can't accidentally register as checkers. The separation is enforced at the type level (`DetectFn` vs `CheckFn` are incompatible function pointer types).

### Decision 5: `missing_count` as a global counter

**Why not return structured results?** For a CLI tool, the summary only needs a single number (how many things are missing). A global counter avoids the complexity of collecting structured results from 20+ checker functions. If richer reporting is needed later (e.g., JSON output, `--fix` suggestions), the checkers can be refactored to return `CheckResult` structs.

### Decision 6: JSON parser for config files

**Why not use string matching?** Detecting frameworks like React, Vite, or NestJS requires reading `package.json` and checking nested key paths (`dependencies.react`). String matching on raw JSON is fragile (whitespace changes, key order, nested values). A real parser (even a minimal one) gives reliable access to the JSON structure. The parser in `json.c` is ~150 lines and handles the full JSON subset needed for config files.

---

## 5. Adding a New Technology

Here is the exact process to add a new technology (e.g., Svelte):

### Step 1: Create a detector

In `detector_web.c` (or a new `detector_svelte.c`):

```c
static int detect_svelte(TechStack *stack)
{
    // Read package.json
    char *pkg = read_file("package.json");
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        // Check dependencies and devDependencies
        if (dep_exists(json, "svelte"))
        {
            add_tech(stack, "Svelte");
            found = 1;
        }
        json_free(json);
    }
    free(pkg);
    return found;
}
```

### Step 2: Register the detector

Add to the `entries[]` array in `register_web_detectors()`:

```c
{"Svelte", detect_svelte},
```

### Step 3: Create a checker

In `checkers_web.c` (or a new `checker_svelte.c`):

```c
void check_svelte_env(void)
{
    check_section_header("Svelte Environment");
    if (command_exists("node")) check_print_ok("node");
    else check_print_missing("Node.js");
    // Check svelte-specific tools...
}
```

### Step 4: Register the checker

Add to the `entries[]` array in `register_web_checkers()`:

```c
{"Svelte", check_svelte_env},
```

That's it. No changes to `doctor.c`, `detector.c`, `checkers.c`, or any other file. The registration pattern ensures your new technology is automatically detected and checked the next time someone runs `hoolius doctor`.

---

## 6. File Reference

| File | Role | Key Functions |
|---|---|---|
| `doctor.c` | Orchestrator | `doctor_show()` |
| `detector.h` | Types & API | `TechStack`, `DetectorEntry`, `detect_all()`, `register_detector()` |
| `detector.c` | Registration + lang detectors | `register_lang_detectors()`, `detect_c()`, `detect_python()`, ... |
| `detector_web.c` | Web tech detectors | `register_web_detectors()`, `detect_node()`, `detect_react()`, ... |
| `checkers.h` | Checker API | `CheckerEntry`, `run_checkers()`, `check_print_ok()`, `missing_count` |
| `checkers.c` | Language checkers | `register_lang_checkers()`, `check_c_env()`, `check_python_env()`, ... |
| `checkers_web.c` | Web tech checkers | `register_web_checkers()`, `check_node_env()`, `check_react_env()`, ... |
| `helpers.h/c` | Utilities | `file_exists()`, `command_exists()`, `has_extension()`, `read_file()`, `tool_version()` |
| `json.h/c` | JSON parsing | `json_parse()`, `json_get()`, `json_free()` |
| `report.h/c` | Output | `print_detection_report()`, `print_summary()` |
