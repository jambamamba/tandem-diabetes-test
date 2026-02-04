cmake_minimum_required(VERSION 3.20)

project(embedded_buildchain C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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

set(HOST_PLATFORM_SRC platforms/host/host_platform.c)

add_executable(host_runner
  ${SRC_COMMON}
  platforms/host/host_main.c
  ${HOST_PLATFORM_SRC}
)

target_include_directories(host_runner PRIVATE ${INC_COMMON} platforms/host)

target_compile_definitions(host_runner PRIVATE PLATFORM_HOST=1)

if(MSVC)
  target_compile_options(host_runner PRIVATE /W4 /WX)
  target_compile_definitions(host_runner PRIVATE _CRT_SECURE_NO_WARNINGS=1)
else()
  target_compile_options(host_runner PRIVATE
    -Wall
    -Wextra
    -Werror
    -O0
    -g
  )
endif()

add_executable(firmware.elf
  ${SRC_COMMON}
  platforms/embedded/embedded_main.c
  platforms/embedded/embedded_platform.c
)

target_include_directories(firmware.elf PRIVATE ${INC_COMMON} platforms/embedded)

target_compile_definitions(firmware.elf PRIVATE PLATFORM_EMBEDDED=1)

if(MSVC)
  target_compile_options(firmware.elf PRIVATE /W4 /WX /O1)
  target_compile_definitions(firmware.elf PRIVATE _CRT_SECURE_NO_WARNINGS=1)
else()
  target_compile_options(firmware.elf PRIVATE
    -Wall
    -Wextra
    -Werror
    -Os
    -ffunction-sections
    -fdata-sections
  )
endif()

if(APPLE)
  target_link_options(firmware.elf PRIVATE -Wl,-dead_strip)
elseif(MSVC)
  target_link_options(firmware.elf PRIVATE /OPT:REF)
else()
  target_link_options(firmware.elf PRIVATE -Wl,--gc-sections)
endif()

set_target_properties(firmware.elf PROPERTIES OUTPUT_NAME firmware)
set_target_properties(firmware.elf PROPERTIES SUFFIX ".elf")

if(NOT CMAKE_OBJCOPY)
  find_program(CMAKE_OBJCOPY objcopy)
endif()
if(NOT CMAKE_OBJCOPY)
  find_program(CMAKE_OBJCOPY llvm-objcopy)
endif()

if(CMAKE_OBJCOPY)
  add_custom_command(
    TARGET firmware.elf
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware.elf> $<TARGET_FILE_DIR:firmware.elf>/firmware.bin
    BYPRODUCTS $<TARGET_FILE_DIR:firmware.elf>/firmware.bin
    COMMENT "Generating firmware.bin"
  )
else()
  message(WARNING "objcopy not found; firmware.bin will not be produced")
endif()
