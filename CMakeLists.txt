cmake_minimum_required(VERSION 3.20)

project(SAMD21G18A LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(MCU_FLAGS
    -mcpu=cortex-m0plus
    -mthumb
    -mfloat-abi=soft
)

add_executable(firmware
    startup/startup.S
    src/system.c
    src/main.cpp
    src/spi/spi.c
    src/gpio/gpio.c
    src/utils/delay.c
    src/display/nokia5110/nokia5110.cpp
)

target_include_directories(firmware PRIVATE
    ${PROJECT_SOURCE_DIR}/CMSIS/Core/Include
    ${PROJECT_SOURCE_DIR}/CMSIS/Device/samd21a/include
    ${PROJECT_SOURCE_DIR}/src/gpio
    ${PROJECT_SOURCE_DIR}/src/spi
    ${PROJECT_SOURCE_DIR}/src/utils
    ${PROJECT_SOURCE_DIR}/src/display/Fonts
    ${PROJECT_SOURCE_DIR}/src/display/nokia5110
)

target_compile_definitions(firmware PRIVATE
    __SAMD21G18A__
)

target_compile_options(firmware PRIVATE
    ${MCU_FLAGS}
    -ffunction-sections
    -fdata-sections
    -fno-common
    -Wall
    -Wextra
    -Os
    -g3
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
)

target_link_options(firmware PRIVATE
    ${MCU_FLAGS}
    -T${PROJECT_SOURCE_DIR}/linker/samd21g18a.ld
    # --nostdlib
    -nostartfiles
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,--build-id=none
    -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
)

# Link compiler support routines where required.
# target_link_libraries(firmware PRIVATE gcc)

set_target_properties(firmware PROPERTIES
    SUFFIX ".elf"
)

# Convert ELF to raw binary.
add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY}
        -O binary
        $<TARGET_FILE:firmware>
        ${CMAKE_BINARY_DIR}/firmware.bin

    COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:firmware>

    COMMENT "Creating firmware.bin"
)
