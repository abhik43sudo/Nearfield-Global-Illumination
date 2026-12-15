# Near-Field Global Illumination Using Texture Atlas

An OpenGL implementation of Near-Field Global Illumination using per-model texture atlases, binary voxelization, ray tracing and Reflective Shadow Maps.

## Overview

This project implements a Near-Field Global Illumination technique using texture-atlas-based voxelization and ray-traced hit-point determination.

The implementation uses Reflective Shadow Maps (RSMs) to obtain indirect illumination information, which is accumulated into a lighting buffer.

## Screenshots

### Near-Field Global Illumination — View 1

![Nearfield GI - 1](SCREENSHOT/NearfieldGI-1.jpg)

### Near-Field Global Illumination — View 2

![Nearfield GI - 2](SCREENSHOT/NearfieldGI-2.jpg)

## Implementation Approach

The implementation combines texture-atlas-based voxelization, binary voxelization using ray tracing and Reflective Shadow Maps.

The process consists of the following stages:

1. **Per-Model Texture Atlas:** Each `.obj` model has its own texture atlas, which is used for voxelization.
2. **Binary Voxelization:** Binary voxelization is performed using ray tracing to determine the hit point.
3. **Reflective Shadow Map Lookup:** The resulting hit point is looked up in the pre-calculated Reflective Shadow Maps (RSMs) to obtain indirect illumination information.
4. **Reflective Shadow Map Recalculation:** Reflective Shadow Maps are recalculated whenever relevant scene or lighting changes occur.
5. **Lighting Accumulation:** The resulting indirect illumination is accumulated into a lighting buffer.

## Development Environment

| Component | Configuration |
|---|---|
| Operating System | Windows 10 Home |
| Compiler | Microsoft C/C++ Optimizing Compiler (`cl.exe`) |
| Compiler Version | 19.36.32534 |
| Target Architecture | x86 (32-bit / Win32) |
| Graphics API | OpenGL |
| GPU | NVIDIA GeForce GTX 1650 |

## Dependencies

The project uses the following external libraries:

- **GLEW (OpenGL Extension Wrangler Library):** OpenGL extension loading.
- **GLM (OpenGL Mathematics):** Mathematical operations and vector/matrix functionality.
- **AntTweakBar:** GUI and application parameter controls.

The supplied build script expects these dependencies at the paths described in the [Build Instructions](#build-instructions). Adjust the GLEW paths if your installation is in a different location.

Refer to the respective project websites and licence notices:

- GLEW: https://glew.sourceforge.net/
- GLM: https://github.com/g-truc/glm
- AntTweakBar: https://anttweakbar.sourceforge.net/

## Build Instructions

### Requirements

- Windows operating system.
- Microsoft Visual C++ compiler (`cl.exe`) with the x86/Win32 build environment.
- OpenGL-compatible graphics hardware and drivers.
- GLEW headers and Win32 library.
- GLM headers.
- AntTweakBar header and Win32 library.

### Build Configuration

The `command.bat` file builds the application from the project directory with the following command:

```bat
cl.exe /EHsc /I C:\glew\include /I .\INCLUDE vgi.cpp camera.cpp /link user32.lib gdi32.lib kernel32.lib /LIBPATH:C:\glew\lib\Release\Win32 glew32.lib /LIBPATH:.\INCLUDE AntTweakBar.lib /SUBSYSTEM:WINDOWS
```

The command uses these paths and libraries:

| Item | Path / Setting |
|---|---|
| GLEW headers | `C:\glew\include` |
| Project include directory (including GLM) | `.\INCLUDE` |
| GLEW Win32 library directory | `C:\glew\lib\Release\Win32` |
| GLEW library | `glew32.lib` |
| AntTweakBar library directory | `.\INCLUDE` |
| AntTweakBar library | `AntTweakBar.lib` |
| Source files | `vgi.cpp`, `camera.cpp` |
| Subsystem | Windows GUI (`/SUBSYSTEM:WINDOWS`) |

The project contains `AntTweakBar.h` in its root directory and `AntTweakBar.lib` in the `INCLUDE` directory. The command uses the current project directory and relative paths, so run it from the directory containing `command.bat`.

If GLEW is installed elsewhere, update both GLEW paths in `command.bat`:

- The `/I` include path for the GLEW headers.
- The `/LIBPATH` path for the GLEW Win32 library.

### Compilation

1. Install and configure the required dependencies.
2. Open an **x86 Native Tools Command Prompt** or **Visual Studio Developer Command Prompt** configured for the Win32 toolchain.
3. Navigate to the project directory containing `command.bat`.
4. Execute:

   ```bat
   command.bat
   ```

The batch file invokes `cl.exe` to compile `vgi.cpp` and `camera.cpp`, then links the required Windows, GLEW and AntTweakBar libraries. The `/SUBSYSTEM:WINDOWS` option builds a Windows GUI application.

## References

1. Thiedemann, S., Henrich, N., Grosch, T., and Müller, S. (2012). "Real-Time Near-Field Global Illumination Based on a Voxel Model." In *GPU Pro 3: Advanced Rendering Techniques*, edited by Wolfgang Engel.

   This work served as a technical reference for the Near-Field Global Illumination implementation.

## License

This project is licensed under the MIT License.

See the `LICENSE` file for the complete licence text.

## Third-Party Notices

This project uses third-party libraries, including GLEW, GLM and AntTweakBar.

Refer to `THIRD_PARTY_NOTICES.md` for third-party acknowledgements and licensing information.
