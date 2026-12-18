# The Castle Builder

A 2D isometric city-builder prototype written in C++17. 
Players buy workshops and decorations from a shop, place them on an isometric grid, delete them, and the map persists between sessions.

## Build requirements

- Windows 10/11, x64
- Visual Studio 2022 or newer with the **Desktop development with C++** workload,
  including **C++ CMake tools for Windows** and the **vcpkg package manager** component
- Internet access on the first build (vcpkg downloads and compiles the dependencies)

Dependencies (installed automatically by vcpkg, see `vcpkg.json`): SDL2, SDL2_image, SDL2_ttf and pugixml.

## Build and run (Visual Studio)

1. Open Visual Studio and choose **File ? Open ? Folder**, then select the project folder
   (there is no `.sln`, because this is a CMake project).
2. Wait for the CMake configure step to finish. On the first run vcpkg builds the
   dependencies, which can take a few minutes. Progress is shown in the Output window.
3. In the toolbar, select the **x64-debug** (or **x64-release**) configuration and
   **CastleBuilder.exe** as the startup item.
4. Press **F5** to run.

The executable and its DLLs are placed in `build/`, next to a copy of `assets/`.
Run the game from there, since it loads its assets relative to the executable.

## Build from the command line (alternative)

Open a **Developer PowerShell for VS** and make sure `VCPKG_ROOT` is set, then:

```powershell
cmake --preset x64-release
cmake --build out/cmake/x64-release
build\CastleBuilder.exe
```

## Troubleshooting

- **"Could not find toolchain file ... vcpkg.cmake"**: `VCPKG_ROOT` is not set. Open the
  project from Visual Studio, or run `vcpkg integrate install` in a Developer PowerShell.
- **vcpkg baseline error**: `vcpkg.json` contains a `builtin-baseline`; do not remove it.
- **The game starts and closes immediately**: run it from `build/` in a console and read the
  error message. Typical causes are a missing font or a missing XML config in `assets/`.