set(CMAKE_SYSTEM_PROCESSOR "arm" CACHE STRING "")
set(CMAKE_SYSTEM_NAME "Generic" CACHE STRING "")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(TOOLCHAIN_PREFIX "arm-none-eabi-")

# Optional manual override -> ST VS Code bundle -> System PATH
set(ARM_TOOLCHAIN_PATH "" CACHE PATH "ARM GNU toolchain bin directory (optional)")
if(ARM_TOOLCHAIN_PATH)
    list(PREPEND CMAKE_PROGRAM_PATH "${ARM_TOOLCHAIN_PATH}")
else()
    file(TO_CMAKE_PATH "$ENV{LOCALAPPDATA}" _local_appdata)
    file(GLOB _st_bundle_bins
        "${_local_appdata}/stm32cube/bundles/gnu-tools-for-stm32/*/bin"
        "C:/ST/STM32CubeCLT_*/GNU-tools-for-STM32/bin"
    )
    if(_st_bundle_bins)
        list(SORT _st_bundle_bins ORDER DESCENDING)
        list(PREPEND CMAKE_PROGRAM_PATH ${_st_bundle_bins})
    endif()
endif()

find_program(ARM_GCC_EXE NAMES arm-none-eabi-gcc REQUIRED)
get_filename_component(_ARM_BIN "${ARM_GCC_EXE}" DIRECTORY)
get_filename_component(_TOOL_EXT "${ARM_GCC_EXE}" EXT)

set(CMAKE_C_COMPILER   "${ARM_GCC_EXE}" CACHE FILEPATH "" FORCE)
set(CMAKE_ASM_COMPILER "${ARM_GCC_EXE}" CACHE FILEPATH "" FORCE)
set(CMAKE_CXX_COMPILER "${_ARM_BIN}/${TOOLCHAIN_PREFIX}g++${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_AR           "${_ARM_BIN}/${TOOLCHAIN_PREFIX}ar${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_LINKER       "${_ARM_BIN}/${TOOLCHAIN_PREFIX}ld${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_OBJCOPY      "${_ARM_BIN}/${TOOLCHAIN_PREFIX}objcopy${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB       "${_ARM_BIN}/${TOOLCHAIN_PREFIX}ranlib${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_SIZE         "${_ARM_BIN}/${TOOLCHAIN_PREFIX}size${_TOOL_EXT}" CACHE FILEPATH "" FORCE)
set(CMAKE_STRIP        "${_ARM_BIN}/${TOOLCHAIN_PREFIX}strip${_TOOL_EXT}" CACHE FILEPATH "" FORCE)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
