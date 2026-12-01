cmake_minimum_required(VERSION 3.20)

project(SAMD21G18A LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(MCU_FLAGS
    -mcpu=cortex-m0plus
    -mthumb
    -mfloat-abi=soft
)

add_executable(firmware.elf
    startup/startup.S
    src/system.c
    src/main.c
)

target_include_directories(firmware.elf PRIVATE
    ${PROJECT_SOURCE_DIR}/CMSIS/Core/Include
    ${PROJECT_SOURCE_DIR}/CMSIS/Device/samd21a/include
)

target_compile_definitions(firmware.elf PRIVATE
    __SAMD21G18A__
)

target_compile_options(firmware.elf PRIVATE
    ${MCU_FLAGS}
    -ffunction-sections
    -fdata-sections
    -fno-common
    -Wall
    -Wextra
    -Os
    -g3
)

target_link_options(firmware.elf PRIVATE
    ${MCU_FLAGS}
    -T${PROJECT_SOURCE_DIR}/linker/samd21g18a.ld
    -nostdlib
    -Wl,--gc-sections
    -Wl,--build-id=none
    -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
)

# Link compiler support routines where required.
target_link_libraries(firmware.elf PRIVATE gcc)

set_target_properties(firmware.elf PROPERTIES
    SUFFIX ".elf"
)

# Convert ELF to raw binary.
add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY}
        -O binary
        $<TARGET_FILE:firmware.elf>
        ${CMAKE_BINARY_DIR}/firmware.bin

    COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:firmware.elf>

    COMMENT "Creating firmware.bin"
)