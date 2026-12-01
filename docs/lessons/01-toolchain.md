# Lesson 1: Toolchain & repo

**Goal:** a project that builds an engine library and a small app that uses it, on any machine, with one command.

## 1. What actually happens when you "build"

A C++ build has two big steps:

1. **Compile.** Each `.cpp` file is compiled on its own into an **object file** (`.obj` on Windows). The compiler
   only sees that one file plus whatever it `#include`s. When `main.cpp` calls `Quanta::SayHello()`, the compiler
   only needs the *declaration* from `Engine.h`. It trusts that the body exists somewhere.
2. **Link.** The linker gathers all object files and libraries and wires every call to the actual code.
   If a body is missing you get the classic `unresolved external symbol` (MSVC) or `undefined reference` (GCC) error.

Try it: comment out the body of `SayHello` in `Engine.cpp` and build. Compiling still works; linking fails.

## 2. Libraries: static vs dynamic

| | Static library (`.lib`) | Dynamic library (`.dll` + import `.lib`) |
| --- | --- | --- |
| When code is joined | At link time, copied into the `.exe` | At run time, the `.exe` loads the DLL |
| Shipping | One `.exe` | `.exe` plus the DLLs next to it |
| Pros | Simple, faster calls, whole-program optimization | Swap the DLL without relinking, enables code hot-reload |
| Cons | Bigger exe, relink on every change | Must mark exported functions (`__declspec(dllexport)`), more moving parts |

**Quanta is static for now.** It keeps things simple. We can switch to a DLL later if we want to hot-reload game code.

## 3. Why CMake

Visual Studio projects (`.sln`/`.vcxproj`) only work in Visual Studio. **CMake** describes the project once and
*generates* the build for whatever tool you use: Visual Studio, Ninja, VS Code, CLion, Linux makefiles.

Key ideas in our `CMakeLists.txt` files:

- `add_library(Quanta STATIC ...)` and `add_executable(Sandbox ...)` declare **targets**.
- `target_link_libraries(Sandbox PRIVATE Quanta)` says Sandbox uses Quanta.
- `target_include_directories(Quanta PUBLIC include)`: **PUBLIC** passes the include folder on to anyone who links
  Quanta. **PRIVATE** would keep it to Quanta only. That's how Sandbox can write `#include <Quanta/Engine.h>`.
- `quanta_warnings` is an *interface* target: no code, just compiler flags (`/W4` = lots of warnings) that our
  targets opt into.
- `CMakePresets.json` stores the Debug and Release setups so Visual Studio and the command line agree.

**Debug vs Release:** Debug has no optimization and full debug info (step through code, slow). Release is optimized
(fast, hard to debug). We'll mostly live in Debug.

## 4. Project layout

```
quanta/
  CMakeLists.txt          top-level build: C++20, warnings, subfolders
  CMakePresets.json       Debug / Release presets
  engine/
    include/Quanta/       public headers, what games see
    src/                  engine implementation, private
  sandbox/
    src/main.cpp          our test app
  docs/lessons/           these notes
```

Public headers live under `include/Quanta/` so includes read `#include <Quanta/Engine.h>`. That prefix avoids
clashes with other libraries' `Engine.h`.

## 5. Build it on your PC

1. Install **Visual Studio 2022 Community** with the *Desktop development with C++* workload (it includes the MSVC
   compiler, CMake and Ninja), and **Git for Windows**.
2. `git clone https://github.com/Malinovent/Quanta.git`
3. Visual Studio: **File > Open > Folder...**, pick `Quanta`. Wait for "CMake generation finished".
4. Pick the **Debug** preset, set **Sandbox.exe** as startup item, press **F5**.
5. You should see: `Quanta engine v0.1.0 says hello!`

## Challenges

- [ ] Break the link on purpose (step 1) and read the error.
- [ ] Add a function `Quanta::Shutdown()` that prints a goodbye, and call it from `main`.
- [ ] Bump the version in the top `CMakeLists.txt` to `0.1.1` and watch the greeting change.
- [ ] Build the Release preset and compare the `.exe` size with Debug.

**Next lesson:** a window. First with raw Win32, to see what the OS gives us, then with GLFW.
