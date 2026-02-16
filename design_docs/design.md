# System Design Details

> This document is optional reference material. It is not required for interview tasks.

## System Behavior (Mental Model)

Each control-loop tick:
1. Parse incoming command bytes (`comms`)
2. Decide target speed (manual override or `algo`)
3. Move current speed by 1 toward target (`pump`)
4. Buffer telemetry and flush in batches (`logstore`)
5. Emit platform logs

## Command Protocol

Byte protocol consumed by `comms_poll`:
- `CMD_SET_SPEED (1)` followed by one byte `[0..100]`
- `CMD_STOP (2)` with no payload

Human-readable host scripts (example: `scripts/commands.txt`) are converted into those bytes by the host platform adapter.

## Common Code-Change Entry Points

- Control logic changes: `src/algo.c` and/or `src/pump.c`
- New command support: `include/comms.h`, `src/comms.c`, `platforms/host/host_platform.c`
- Additional telemetry: `include/logstore.h`, `src/app.c`, `src/logstore.c`
- Platform behavior differences: files in `platforms/host/` or `platforms/embedded/`