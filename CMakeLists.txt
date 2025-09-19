# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 1.5.1)
set(toolchainVersion 13_2_Rel1)
set(picotoolVersion 2.0.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

cmake_minimum_required(VERSION 3.12)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(aht10_example)

pico_sdk_init()

add_executable(aht10_example
    main.c
    aht10.c
)

target_include_directories(aht10_example PRIVATE .)

pico_enable_stdio_usb(aht10_example 1)
pico_enable_stdio_uart(aht10_example 0)

target_link_libraries(aht10_example
    pico_stdlib
    hardware_i2c
    m  # para math.h
)

pico_add_extra_outputs(aht10_example)