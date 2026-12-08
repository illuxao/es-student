cmake_minimum_required(VERSION 3.15)

# Course target is Pico; select -DPICO_BOARD=pico_w for the physical Pico W.
if(NOT DEFINED PICO_BOARD)
    set(PICO_BOARD pico)
endif()
set(PICO_PLATFORM rp2040)
include(pico_sdk_import.cmake)

project(112_blink C CXX ASM)
pico_sdk_init()

add_executable(112_blink ${CMAKE_CURRENT_SOURCE_DIR}/main.c)
target_link_libraries(112_blink pico_stdlib)
if(PICO_CYW43_SUPPORTED)
    target_link_libraries(112_blink pico_cyw43_arch_none)
endif()
pico_set_linker_script(112_blink ${CMAKE_CURRENT_SOURCE_DIR}/memmap_rp2040.ld)
pico_add_extra_outputs(112_blink)
