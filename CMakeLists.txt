cmake_minimum_required(VERSION 3.20)

project(embedded_buildchain C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # Generates compile_commands.json for IDE tooling

# ---------------------------------------------------------------------------
# Shared sources
# ---------------------------------------------------------------------------
# Platform-agnostic application modules. Both the host and firmware targets
# link these same files — platform-specific behavior is injected through the
# platform API defined in include/platform.h.
set(SRC_COMMON
  src/app.c
  src/comms.c
  src/pump.c
  src/algo.c
  src/logstore.c
)

set(INC_COMMON
  include
)

# ---------------------------------------------------------------------------
# Host target — desktop simulation for fast local iteration
# ---------------------------------------------------------------------------
set(HOST_PLATFORM_SRC platforms/host/host_platform.c)

add_executable(host_runner
  ${SRC_COMMON}
  platforms/host/host_main.c
  ${HOST_PLATFORM_SRC}
)

target_include_directories(host_runner PRIVATE ${INC_COMMON} platforms/host)

# PLATFORM_HOST lets shared code branch on target at compile time (e.g. logging detail).
target_compile_definitions(host_runner PRIVATE PLATFORM_HOST=1)

# Debug-friendly: no optimization, full debug symbols.
target_compile_options(host_runner PRIVATE
  -Wall
  -Wextra
  -Werror
  -O0
  -g
)

# ---------------------------------------------------------------------------
# Firmware target — embedded-style binary with size-oriented flags
# ---------------------------------------------------------------------------
add_executable(firmware
  ${SRC_COMMON}
  platforms/embedded/embedded_main.c
  platforms/embedded/embedded_platform.c
)

target_include_directories(firmware PRIVATE ${INC_COMMON} platforms/embedded)

target_compile_definitions(firmware PRIVATE PLATFORM_EMBEDDED=1)

# -Os: optimize for size. -ffunction-sections / -fdata-sections: place each
# symbol in its own section so the linker can strip unreferenced code.
target_compile_options(firmware PRIVATE
  -Wall
  -Wextra
  -Werror
  -Os
  -ffunction-sections
  -fdata-sections
)

# Dead-code elimination: macOS linker uses -dead_strip; GNU ld uses --gc-sections.
if(APPLE)
  target_link_options(firmware PRIVATE -Wl,-dead_strip)
else()
  target_link_options(firmware PRIVATE -Wl,--gc-sections)
endif()

set_target_properties(firmware PROPERTIES OUTPUT_NAME firmware SUFFIX ".elf")

# ---------------------------------------------------------------------------
# Optional: raw binary image for flashing
# ---------------------------------------------------------------------------
# objcopy converts the ELF to a flat binary. Not all toolchains install it,
# so this step is skipped gracefully if the tool isn't found.
find_program(OBJCOPY_TOOL NAMES objcopy llvm-objcopy)

if(OBJCOPY_TOOL)
  set(FIRMWARE_BIN_PATH "${CMAKE_CURRENT_BINARY_DIR}/firmware.bin")
  add_custom_command(
    TARGET firmware
    POST_BUILD
    COMMAND ${OBJCOPY_TOOL} -O binary $<TARGET_FILE:firmware> "${FIRMWARE_BIN_PATH}"
    BYPRODUCTS "${FIRMWARE_BIN_PATH}"
    COMMENT "Generating firmware.bin"
  )
else()
  message(WARNING "objcopy not found; firmware.bin will not be produced")
endif()
