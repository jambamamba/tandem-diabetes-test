# Embedded Buildchain Interview Codebase

Small embedded C firmware project with modular structure (comms, pump control, algorithm, logging/store) and two build targets:

- `host_runner` for a desktop simulation
- `firmware.elf` + `firmware.bin` for an embedded-style build

## Requirements

- CMake 3.20+
- C compiler (GCC/Clang on macOS, MSVC or MinGW/LLVM on Windows)
- `objcopy` or `llvm-objcopy` (for generating `firmware.bin`)
- Build tool: `make` or `ninja` (or Visual Studio generator on Windows)

## Build

```
cmake -S . -B build
cmake --build build
```

Artifacts:
- `build/host_runner`
- `build/firmware.elf`
- `build/firmware.bin` (if `objcopy` is available)

## Run the Host Simulation

```
./build/host_runner --steps 50
```

Optional command script:

```
./build/host_runner --script scripts/commands.txt
```

Script format (one per line):

```
SET_SPEED 50
STOP
```

The host simulation writes binary log entries to `host_logs.bin` in the current working directory.

## Windows Notes

- Recommended toolchain: Visual Studio 2022 Build Tools (MSVC).
- If you use a Visual Studio generator:

```
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
```

- `firmware.bin` is created only if `objcopy` or `llvm-objcopy` is available.

## Project Layout

- `include/` — public headers
- `src/` — common modules (comms, pump, algorithm, logging, app)
- `platforms/host/` — host simulation entry + platform bindings
- `platforms/embedded/` — embedded target entry + stubs
