cmake_minimum_required(VERSION 3.22)

# ─────────────────────────────────────────────────────────────────────────────
# Toolchain – set via -DCMAKE_TOOLCHAIN_FILE=cubeide-gcc.cmake
# The variables below are fallbacks when the toolchain file is not used.
# ─────────────────────────────────────────────────────────────────────────────
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_SYSTEM_NAME      Generic)
    set(CMAKE_SYSTEM_PROCESSOR arm)
    set(CMAKE_C_COMPILER       arm-none-eabi-gcc)
    set(CMAKE_CXX_COMPILER     arm-none-eabi-g++)
    set(CMAKE_ASM_COMPILER     arm-none-eabi-gcc)
    set(CMAKE_OBJCOPY          arm-none-eabi-objcopy)
    set(CMAKE_SIZE             arm-none-eabi-size)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif()



# ─────────────────────────────────────────────────────────────────────────────
# Project
# ─────────────────────────────────────────────────────────────────────────────
project(STM32H7-MC33816 C CXX ASM)

set(CMAKE_C_STANDARD    11)
set(CMAKE_CXX_STANDARD  17)

# Emit compile_commands.json (build/<config>/compile_commands.json) so
# IntelliSense can read the exact flags from .vscode/c_cpp_properties.json.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ─────────────────────────────────────────────────────────────────────────────
# MCU flags (STM32H753ZI – Cortex-M7, FPv5-D16, hard-float)
# ─────────────────────────────────────────────────────────────────────────────
set(MCU_FLAGS
    -mcpu=cortex-m7
    -mthumb
    -mfpu=fpv5-d16
    -mfloat-abi=hard
)

# ─────────────────────────────────────────────────────────────────────────────
# Output directories – reuse the existing Debug/ and Release/ folders
# Default to Debug when CMAKE_BUILD_TYPE is not set
# ─────────────────────────────────────────────────────────────────────────────
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(BUILD_OUT_DIR ${CMAKE_SOURCE_DIR}/${CMAKE_BUILD_TYPE})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})

# ─────────────────────────────────────────────────────────────────────────────
# Linker script
# ─────────────────────────────────────────────────────────────────────────────
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32H753ZITX_FLASH.ld)

# ─────────────────────────────────────────────────────────────────────────────
# Common compiler defines (both configurations)
# ─────────────────────────────────────────────────────────────────────────────
set(COMMON_DEFINES
    USE_PWR_LDO_SUPPLY
    USE_HAL_DRIVER
    STM32H753xx
    "MBEDTLS_CONFIG_FILE=<mbedtls_config.h>"
)

# ─────────────────────────────────────────────────────────────────────────────
# Include directories (matches STM32CubeIDE .cproject C compiler paths)
# ─────────────────────────────────────────────────────────────────────────────
set(INCLUDE_DIRS
    Core/Inc
    Drivers/STM32H7xx_HAL_Driver/Inc
    Drivers/STM32H7xx_HAL_Driver/Inc/Legacy
    Drivers/BSP/STM32H7xx_Nucleo
    Drivers/BSP/Components/lan8742
    Drivers/CMSIS/Device/ST/STM32H7xx/Include
    Drivers/CMSIS/Include
    Drivers/CMSIS/RTOS2/Include
    LWIP/App
    LWIP/Target
    LWIP/perf
    LWIP/shell
    MBEDTLS/App
    USB_DEVICE/App
    USB_DEVICE/Target
    Middlewares/Third_Party/LwIP/src/include
    Middlewares/Third_Party/LwIP/src/include/lwip
    Middlewares/Third_Party/LwIP/src/include/lwip/apps
    Middlewares/Third_Party/LwIP/src/include/lwip/priv
    Middlewares/Third_Party/LwIP/src/include/lwip/prot
    Middlewares/Third_Party/LwIP/src/include/netif
    Middlewares/Third_Party/LwIP/src/include/netif/ppp
    Middlewares/Third_Party/LwIP/src/include/compat/posix
    Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa
    Middlewares/Third_Party/LwIP/src/include/compat/posix/net
    Middlewares/Third_Party/LwIP/src/include/compat/posix/sys
    Middlewares/Third_Party/LwIP/src/include/compat/stdc
    Middlewares/Third_Party/LwIP/system
    Middlewares/Third_Party/LwIP/system/arch
    Middlewares/Third_Party/FreeRTOS/Source/include
    Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
    Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F
    Middlewares/Third_Party/mbedTLS/include
    Middlewares/Third_Party/mbedTLS/include/mbedtls
    Middlewares/Third_Party/mc33816
    Middlewares/Third_Party/zlib
    Middlewares/Third_Party/TinyJSON
    Middlewares/ST/STM32_USB_Device_Library/Core/Inc
    Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
)

# ─────────────────────────────────────────────────────────────────────────────
# Source files
# Gather every translation unit under the source folders with recursive globs
# (CONFIGURE_DEPENDS keeps the build in sync when files are added/removed).
# ─────────────────────────────────────────────────────────────────────────────

# Core (application + startup)
file(GLOB_RECURSE CORE_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Core/Src/*.c
    ${CMAKE_SOURCE_DIR}/Core/Startup/*.s
)

# HAL driver
file(GLOB_RECURSE HAL_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Drivers/STM32H7xx_HAL_Driver/Src/*.c
)

# Board support (Ethernet PHY components)
file(GLOB_RECURSE BSP_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Drivers/BSP/*.c
)

# FreeRTOS
file(GLOB_RECURSE FREERTOS_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/FreeRTOS/Source/*.c
)

# LwIP core
file(GLOB_RECURSE LWIP_CORE_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/LwIP/src/*.c
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/LwIP/system/*.c
)

# LwIP application layer (project-specific)
file(GLOB_RECURSE LWIP_APP_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/LWIP/*.c
)

# mbedTLS library
file(GLOB MBEDTLS_CORE_SRCS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/mbedTLS/library/*.c
)

# mbedTLS application layer (project-specific)
file(GLOB_RECURSE MBEDTLS_APP_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/MBEDTLS/*.c
)

# USB Device stack + application
file(GLOB_RECURSE USB_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Middlewares/ST/STM32_USB_Device_Library/*.c
    ${CMAKE_SOURCE_DIR}/USB_DEVICE/*.c
)

# MC33816 driver
file(GLOB_RECURSE MC33816_SRCS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/mc33816/*.c
)

# zlib
file(GLOB ZLIB_SRCS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/zlib/*.c
)

# TinyJSON
file(GLOB TINYJSON_SRCS
    ${CMAKE_SOURCE_DIR}/Middlewares/Third_Party/TinyJSON/*.c
)

# All sources combined
set(ALL_SRCS
    ${CORE_SRCS}
    ${HAL_SRCS}
    ${BSP_SRCS}
    ${FREERTOS_SRCS}
    ${LWIP_CORE_SRCS}
    ${LWIP_APP_SRCS}
    ${MBEDTLS_CORE_SRCS}
    ${MBEDTLS_APP_SRCS}
    ${USB_SRCS}
    ${MC33816_SRCS}
    ${ZLIB_SRCS}
    ${TINYJSON_SRCS}
)

# ─────────────────────────────────────────────────────────────────────────────
# Executable target
# ─────────────────────────────────────────────────────────────────────────────
add_executable(${PROJECT_NAME} ${ALL_SRCS})
set_target_properties(${PROJECT_NAME} PROPERTIES 
    SUFFIX ".elf"
    LINK_DEPENDS "${LINKER_SCRIPT}"
)

# ─────────────────────────────────────────────────────────────────────────────
# Include paths
# ─────────────────────────────────────────────────────────────────────────────
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIRS})

# ─────────────────────────────────────────────────────────────────────────────
# Compile definitions  (common + per-configuration)
# Debug adds -DDEBUG; Release has no extra define
# ─────────────────────────────────────────────────────────────────────────────
target_compile_definitions(${PROJECT_NAME} PRIVATE
    ${COMMON_DEFINES}
    "$<$<CONFIG:Debug>:DEBUG>"
)

# ─────────────────────────────────────────────────────────────────────────────
# Compile options
# Debug:   -Og -g3
# Release: -Os -g0
# ─────────────────────────────────────────────────────────────────────────────
target_compile_options(${PROJECT_NAME} PRIVATE
    ${MCU_FLAGS}
    "$<$<COMPILE_LANGUAGE:C>:-std=gnu11>"
    -ffunction-sections
    -fdata-sections
    -Wall
    -fstack-usage
    "$<$<CONFIG:Debug>:-Og>"
    "$<$<CONFIG:Debug>:-g3>"
    "$<$<CONFIG:Release>:-Os>"
    "$<$<CONFIG:Release>:-g0>"
    "$<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C>>:-Wstack-usage=255>"
)

# ASM-specific flags (startup file) – pass MCU flags and treat as assembler
list(JOIN MCU_FLAGS " " MCU_FLAGS_STR)
set_source_files_properties(${CMAKE_SOURCE_DIR}/Core/Startup/startup_stm32h753zitx.s
    PROPERTIES
    COMPILE_FLAGS "${MCU_FLAGS_STR} -x assembler-with-cpp"
)

# ─────────────────────────────────────────────────────────────────────────────
# Linker flags
# ─────────────────────────────────────────────────────────────────────────────
target_link_options(${PROJECT_NAME} PRIVATE
    ${MCU_FLAGS}
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${PROJECT_NAME}.map
    -Wl,--gc-sections
    -static
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--start-group
    -lc
    -lm
    -Wl,--end-group
)

# ─────────────────────────────────────────────────────────────────────────────
# Post-build: print size, generate .hex and .bin into Debug/ or Release/
# ─────────────────────────────────────────────────────────────────────────────
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}> ${BUILD_OUT_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${BUILD_OUT_DIR}/${PROJECT_NAME}.bin
    COMMENT "Output: ${BUILD_OUT_DIR}/${PROJECT_NAME}.{elf,hex,bin,map}"
)