cmake_minimum_required(VERSION 3.18)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(LLVM_MOS_PLATFORM nes-mmc3)

find_package(llvm-mos-sdk REQUIRED)

project(nes_llvm_project C ASM)

set(CMAKE_C_STANDARD 23)

# ======================================================
# SOURCE FILES
# ======================================================

set(GAME_SOURCES
    src/main.c
    src/graphics/chr/chr_page_0.c
    src/graphics/chr/chr_page_1.c
    src/graphics/tile/metatile.c
    src/graphics/graphic.c
    src/mapper.s
    src/header.s
    src/mapper.c
    src/palette.c
    # biblioteki
    src/lib/math.c
    src/lib/stdnes.c
    src/lib/rng.c
)

# ======================================================
# COMMON FUNCTION
# ======================================================

function(configure_nes_target TARGET_NAME)
    target_include_directories(${TARGET_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/lib
    )

    target_compile_options(${TARGET_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-flto>
    )

    target_link_options(${TARGET_NAME} PRIVATE
        -flto
    )
endfunction()

# ======================================================
# ROM
# ======================================================

add_executable(rom.nes ${GAME_SOURCES})

configure_nes_target(rom.nes)

target_link_options(rom.nes PRIVATE
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/rom.map
)

# ======================================================
# ASSEMBLY
# ======================================================

