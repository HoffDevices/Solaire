# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.1.1)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.1.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

# Setup project name and version
project(Solaire VERSION 1.1 LANGUAGES C CXX ASM)

# Export this as a #define
add_compile_definitions(
    SYSTEM_VERSION="${PROJECT_NAME} ${PROJECT_VERSION}"
)
# Build the UF2 filename with underscores
string(REPLACE "." "_" PROJECT_VERSION_UNDERSCORE "${PROJECT_VERSION}")
set(UF2_OUTPUT_NAME "${PROJECT_NAME}_${PROJECT_VERSION_UNDERSCORE}.uf2")

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Config files for tusb and btstack are expected to be in an included folder
include_directories(./cfg)

add_executable(Solaire)

#generate header files
file(MAKE_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/build/generated)
pico_generate_pio_header(Solaire ${CMAKE_CURRENT_LIST_DIR}/gen/ws2812.pio OUTPUT_DIR ${CMAKE_CURRENT_LIST_DIR}/build/generated/Solaire_ws2812_header)
pico_btstack_make_gatt_header(Solaire PRIVATE ${CMAKE_CURRENT_LIST_DIR}/gen/midi_ble.gatt)

target_sources(Solaire PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        )

target_link_libraries(Solaire PRIVATE
        pico_stdlib
        pico_btstack_ble
        pico_btstack_cyw43
        pico_cyw43_arch_threadsafe_background
        tinyusb_device
        tinyusb_board
        hardware_spi
        hardware_flash
        hardware_pio
        hardware_adc
        pico_multicore
        )

target_include_directories(Solaire PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${PICO_SDK_PATH}/lib/btstack/src
        )

target_compile_definitions(Solaire PRIVATE
        PICO_STDIO_USB_CONNECT_WAIT_TIMEOUT_MS=3000
        CYW43_LWIP=0
        )

pico_add_extra_outputs(Solaire)

add_custom_command(TARGET Solaire POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            "${PROJECT_NAME}.uf2"
            "${UF2_OUTPUT_NAME}"
    COMMENT "Creating ${UF2_OUTPUT_NAME}"
)
