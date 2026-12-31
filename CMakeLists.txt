cmake_minimum_required(VERSION 3.31)
project(WhyReset C CXX)

set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(linker_script ${CMAKE_CURRENT_SOURCE_DIR}/firmware/mps2_an385.ld)

# Every source goes directly into the executable. From a static library, the
# linker would not pull in a handler that replaces a weak alias of the vector
# table.
add_executable(whyreset
    firmware/vector_table.cpp
    firmware/reset_handler.c
    firmware/main.cpp
    firmware/cmsdk_uart.cpp
)

target_compile_options(whyreset PRIVATE
    -Wall
    -Wextra
    -ffunction-sections
    -fdata-sections
    --specs=nano.specs
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
)

target_link_options(whyreset PRIVATE
    --specs=nano.specs
    -nostartfiles  # Reset_Handler replaces the startup code of newlib
    -T${linker_script}
    LINKER:--gc-sections
    LINKER:-Map=whyreset.map
    LINKER:--print-memory-usage
)

set_target_properties(whyreset PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    SUFFIX .elf
    LINK_DEPENDS ${linker_script}  # link again when the script changes
)