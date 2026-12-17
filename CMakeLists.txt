# SPDX-License-Identifier: GPL-3.0-or-later
# CCGoodNewsScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer

cmake_minimum_required(VERSION 3.16)
project(CCGoodNewsScreenSaver VERSION 1.0.0 LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CCGoodNewsScreenSaver WIN32
    src/main.cpp
    src/util.cpp
    src/lang.cpp
    src/settings.cpp
    src/feeds.cpp
    src/news.cpp
    src/news_view.cpp
    src/saver.cpp
    src/config_dialog.cpp
    third_party/qrcodegen/qrcodegen.cpp
    src/CCGoodNewsScreenSaver.rc
)

# The language files are embedded into the resources: rebuild them when they change.
file(GLOB LANG_FILES "${CMAKE_SOURCE_DIR}/lang/*.txt")
set_source_files_properties(src/CCGoodNewsScreenSaver.rc PROPERTIES
    OBJECT_DEPENDS "${LANG_FILES};${CMAKE_SOURCE_DIR}/src/CCGoodNewsScreenSaver.manifest")
target_include_directories(CCGoodNewsScreenSaver PRIVATE src)

target_compile_definitions(CCGoodNewsScreenSaver PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX
    _WIN32_WINNT=0x0A00 WINVER=0x0A00)
target_link_libraries(CCGoodNewsScreenSaver PRIVATE d2d1 dwrite winhttp xmllite shlwapi uxtheme comctl32 comdlg32 winmm
    ole32 shell32)

# A screen saver is an .exe with the extension .scr
set_target_properties(CCGoodNewsScreenSaver PROPERTIES SUFFIX ".scr")

if(MSVC)
    target_compile_options(CCGoodNewsScreenSaver PRIVATE /W4 /utf-8)
    target_link_options(CCGoodNewsScreenSaver PRIVATE /MANIFEST:NO)   # manifest comes from the .rc file
    set_property(TARGET CCGoodNewsScreenSaver PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
    target_compile_options(CCGoodNewsScreenSaver PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
    target_link_options(CCGoodNewsScreenSaver PRIVATE -municode -static -static-libgcc -static-libstdc++)
endif()
