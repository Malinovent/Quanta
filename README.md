# Quanta

A game engine built from scratch in C++ to learn how engines work, one lesson at a time.

Quanta starts as a 2D falling-sand pixel simulation engine, where every pixel is a material
following rules that designers write in an editor. It then grows into a general 3D engine and
ends with a fully simulated voxel world. Physics and lighting run through every step.

## Building (Windows)

You need Visual Studio 2022 with the **Desktop development with C++** workload, and Git.

1. Clone the repo.
2. In Visual Studio: **File > Open > Folder...** and pick the `quanta` folder.
3. Visual Studio reads `CMakePresets.json`. Choose the **Debug** preset in the toolbar.
4. Pick **Sandbox.exe** as the startup item and press **F5**.

From a "Developer PowerShell for VS 2022" you can also run:

```
cmake --preset debug
cmake --build --preset debug
.\build\debug\bin\Sandbox.exe
```

## Layout

| Folder | What lives there |
| --- | --- |
| `engine/` | The Quanta engine, built as a static library |
| `sandbox/` | A small app that uses the engine; our test bed |
| `docs/lessons/` | Notes for each lesson |

## Lessons

1. [Toolchain & repo](docs/lessons/01-toolchain.md)
