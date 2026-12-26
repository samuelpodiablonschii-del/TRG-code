# TRG Game Engine native foundation

This directory adds a C++17 engine library that can be embedded by the TRG interpreter, TRGVM host, desktop applications, or Android JNI. It is separate from the legacy 2D physics and primitive 3D editor so existing TRG programs keep their current behavior.

## Backends

- **Jolt Physics 5.3.0** is an optional native rigid-body backend. Bodies advance only through a fixed-step accumulator (60 Hz by default), with a configurable substep cap and frame-delta clamp.
- **raylib 5.5** is an optional GPU renderer. It provides a depth-tested 3D camera and model loading for .gltf and .glb assets.
- The math and fixed-clock layer has no third-party dependency and can be built and tested independently.

Dependencies are fetched by CMake when the corresponding backend option is enabled. No Qt, Python, Electron, or Visual Studio project is required.

## Build

From the repository root, run `build-game-engine.bat` on Windows or `bash build-game-engine.sh` on Linux/SteamOS to fetch and build both native backends and run the math/API tests.

Math/runtime tests only:

```sh
cmake -S trg-game-engine -B build/trg-game-engine
cmake --build build/trg-game-engine --config Release
ctest --test-dir build/trg-game-engine --output-on-failure
```

Enable both native backends:

```sh
cmake -S trg-game-engine -B build/trg-game-engine-full \
  -DTRG_GAME_ENGINE_WITH_JOLT=ON \
  -DTRG_GAME_ENGINE_WITH_RAYLIB=ON
cmake --build build/trg-game-engine-full --config Release
ctest --test-dir build/trg-game-engine-full --output-on-failure
```

For offline/system-package builds, set TRG_GAME_ENGINE_FETCH_DEPS=OFF and provide Jolt and raylib CMake packages.

## Public API

The C-compatible include/trg_game_engine.h exposes vec2/vec3/vec4, quaternions, column-major matrices, vector/quaternion/matrix operations (including translation, scale, quaternion rotation, perspective and look-at matrices), a bounded fixed-step clock with interpolation alpha, opaque engine creation, Jolt box/sphere bodies, velocity and position access, and raylib window/camera/model drawing functions. raylib 5.x handles glTF/GLB model loading.

Backend-disabled builds return 0 for unavailable backend operations. They never pretend that a physics body or rendered model was created.

## Integration boundary

This initial native layer does not replace the interpreter's existing 2D physics or lightweight primitive 3D scene/editor. It provides a stable C ABI for the next host integration step. TRG source commands, Studio autocomplete, and the bytecode VM host-library dispatcher are not connected yet. The bytecode VM's actual language coverage and remaining host-library work are documented in ../TRG-VM.md; this native library does not claim that every interpreter library has migrated into bytecode.
