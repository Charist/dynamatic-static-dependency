# CMake Static vs Shared Library Link Timing Demo (Windows / MSVC)

This small project demonstrates the difference between building a static library
and building a DLL that calls another library.  
That means why generate B.dll not need link A.lib?

## Project layout

- `B`: static library that implements `B_Add()`.
- `A_STATIC`: static library that calls `B_Add()`, but does not link `B` when
  `A_STATIC.lib` is created.
- `A_SHARED`: DLL that calls `B_Add()` and links `B` while the DLL is created.
- `main_static.exe`: links `A_STATIC.lib` and `B.lib` at the final executable link.
- `main_shared.exe`: links the import library for `A_SHARED.dll`. In this demo,
  `B` is a static library and its object code is included in `A_SHARED.dll`.

## Build with Visual Studio 2022

Run from this directory in PowerShell or Developer PowerShell:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
```

Run both programs:

```powershell
.\build\main\Debug\main_static.exe
.\build\main\Debug\main_shared.exe
```

Expected output:

```text
A_Calculate(10, 20) = 30
```

The DLL is normally generated under `build\A\Debug\A_SHARED.dll`.
Visual Studio may place runtime DLLs in configuration-specific directories;
CMake's build-tree runtime path/copy behavior can vary by generator and settings.
If `main_shared.exe` cannot find `A_SHARED.dll`, copy it next to the EXE:

```powershell
Copy-Item .\build\A\Debug\A_SHARED.dll .\build\main\Debug\
```

## Observe the static-library link timing

First build only the static library:

```powershell
cmake --build build --config Debug --target A_STATIC
```

This succeeds even though `A_STATIC` does not link `B`. A static `.lib` is an archive
of object files; the unresolved external reference to `B_Add` remains for the final
link step.

Now build the static executable:

```powershell
cmake --build build --config Debug --target main_static
```

It succeeds because `main/CMakeLists.txt` links both `A_STATIC` and `B`.

To deliberately reproduce the unresolved-symbol error, configure a second build
with the option enabled:

```powershell
cmake -S . -B build_missing_b -G "Visual Studio 17 2022" -A x64 `
  -DDEMO_OMIT_B_FOR_STATIC=ON
cmake --build build_missing_b --config Debug --target main_static
```

This should fail at the final EXE link with an unresolved external symbol for
`B_Add` (typically LNK2019 / LNK1120).

## Observe the DLL link timing

Build the DLL:

```powershell
cmake --build build --config Debug --target A_SHARED
```

This target links `B` through:

```cmake
target_link_libraries(A_SHARED PRIVATE B)
```

So `B_Add` is resolved when `A_SHARED.dll` is linked. The final `main_shared.exe`
does not need to link `B` again in this particular demo.

## Important distinction

- Static library creation: compiles source files and archives `.obj` files into
  `.lib`; it does not perform the final resolution of external references.
- DLL creation: links object files and dependency libraries to produce the DLL;
  unresolved external references generally must be resolved at this stage.
- Runtime loading: Windows must still be able to locate every DLL dependency.
  This demo links `B` statically into `A_SHARED.dll`, so there is no `B.dll`
  runtime dependency.

The `.lib` associated with `A_SHARED.dll` is an **import library**, not the same
thing as a static library containing the full implementation.
