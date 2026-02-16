# Embedded Buildchain Interview Exercise

This repo models a pump controller with separate modules and two build targets.

## Candidate Onboarding (Start Here)

### Repo Map

**You'll work in these:**
- `src/` — Application logic (platform-agnostic C modules)
- `include/` — Header files defining each module's API
- `.github/` — CI workflow definitions (CI will run on push)
- `CMakeLists.txt` — Build configuration for both targets

**Context / reference only:**
- `platforms/host/` — Desktop simulation of the platform API (how the host target wires time, UART, storage)
- `platforms/embedded/` — Embedded-target stubs of the same platform API
- `scripts/` — Sample input data for host runs (no need to read or modify)

### 1) Build & Run (2 Minutes)

```bash
cmake -S . -B build && cmake --build build
./build/host_runner --steps 25 --script scripts/commands.txt
```

You'll see pump telemetry scrolling in the terminal.That means it worked.

**The build produces two targets:**. 
1. `host_runner` (desktop, what you just ran). 
2. `firmware.elf` (embedded-style). Both are defined in `CMakeLists.txt`.

  
### 2) Read These to Orient (10 Minutes)

1. `src/app.c` — Start here. Shows the full control-loop: how modules connect each tick.
2. `include/platform.h` — The API boundary between shared logic and platform-specific code. This is *why* there are two build targets.
3. `src/pump.c`, `src/algo.c`, `src/comms.c`, `src/logstore.c` — One module per concern. Skim the function signatures to see what each does.

**Skip for now:** `platforms/host/` and `platforms/embedded/` implement `platform.h` per target — read only if a task takes you there.  

**Do not modify:** `build/` and `build_ci_check/` are generated output.  

**Optional deep-dive:** [design_docs/design.md](design_docs/design.md) covers the control loop, command protocol, and code-change entry points. Not required.

## Local Build (if Codespaces is unavailable)

> The Codespace has all dependencies pre-installed. This section is only needed if you're running locally.

- CMake 3.20+, GCC or Clang, `make` or `ninja`
- CI runs on Linux — local builds on macOS/Linux match closest
- Windows: use GCC/Clang (MSVC is not supported)
