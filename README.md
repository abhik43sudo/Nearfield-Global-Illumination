# Near-Field Global Illumination Using Texture Atlas

An OpenGL implementation of Near-Field Global Illumination using per-model texture atlases, binary voxelization, ray marching and reflective shadow maps.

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
6. **Lighting:** Used point light and spot light.
7. **Lighting Accumulation:** The resulting indirect illumination is accumulated into a lighting buffer.

## Development Environment

| Component | Configuration |
|---|---|
| Operating System | Windows 10 Home |
| Compiler | Microsoft C/C++ Optimizing Compiler |
| Compiler Version | 19.36.32534 |
| Target Architecture | x86 (32-bit / Win32) |
| Graphics API | OpenGL |
| GPU | NVIDIA GeForce GTX 1650 |

## Dependencies

The project uses the following external libraries:

- **GLEW (OpenGL Extension Wrangler Library):** OpenGL extension loading.
- **GLM (OpenGL Mathematics):** Mathematical operations and vector/matrix functionality.
- **AntTweakBar:** GUI and application parameter controls.

These dependencies must be configured for the Win32 build environment.

Refer to the respective project websites and licence notices:

- GLEW: https://glew.sourceforge.net/
- GLM: https://github.com/g-truc/glm
- AntTweakBar: https://anttweakbar.sourceforge.net/

## Build Instructions

### Requirements

- Windows operating system.
- Microsoft Visual C++ compiler with x86 build environment.
- OpenGL-compatible graphics hardware and drivers.
- GLEW configured for Win32.
- GLM headers.
- AntTweakBar headers and Win32 library.

### Configuration

The supplied `command.bat` contains dependency paths for the original development environment.

The current configuration references:

- GLEW headers: `C:\glew\include`
- GLEW Win32 libraries: `C:\glew\lib\Release\Win32`
- AntTweakBar headers and library: `..\..\INCLUDE`

Update these paths in `command.bat` according to your local dependency installation.

### Compilation

1. Install and configure the required dependencies.
2. Open an x86 Native Tools / Visual Studio Developer Command Prompt.
3. Navigate to the project directory.
4. Execute:

   ```bat
   command.bat
   ```

The build script compiles `vgi.cpp` and `camera.cpp` and links the required libraries.

## Acknowledgements and References

This project was developed after studying the Near-Field Global Illumination
technique presented in:

Thiedemann, S., Henrich, N., Grosch, T., and Müller, S. (2012).
"Real-Time Near-Field Global Illumination Based on a Voxel Model."
In *GPU Pro 3: Advanced Rendering Techniques*, edited by Wolfgang Engel.

The accompanying source code was studied as a technical reference.
The implementation in this repository is independently developed in OpenGL,
with modifications and extensions based on my understanding of the technique
and project requirements.

Other References

1. Book -Game Graphics Programming - Allen Sherrod
   
2. Book -OpenGL - Red Book
   
3. Book -OpenGL - Superbible
 
4. Astromedicomp (https://www.astromedicomp.org/)- OpenGL Assignements - (Assignements On Windows)
 
5. Book - Focus On 3D Model

6. Book - Omnidirectional Shadow Maps - Gpu Pro 4

## License

This project is licensed under the MIT License.

See the `LICENSE` file for the complete licence text.

## Third-Party Notices

This project uses third-party libraries, including GLEW, GLM and AntTweakBar.

Refer to `THIRD_PARTY_NOTICES.md` for third-party acknowledgements and licensing information.
