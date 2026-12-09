cmake_minimum_required(VERSION 3.21)
project(smol LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "")
set(CMAKE_CXX_FLAGS_MINSIZEREL "")

file(GLOB_RECURSE SMOL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

file(GLOB_RECURSE SMOL_SHADERS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/shaders/*.hlsl
)

set_source_files_properties(${SMOL_SHADERS} PROPERTIES VS_TOOL_OVERRIDE "None")

find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_custom_target(smol_shaders
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/minify_shaders.py
    SOURCES ${SMOL_SHADERS}
    VERBATIM
)

add_executable(smol WIN32 ${SMOL_SOURCES})
add_dependencies(smol smol_shaders)

target_include_directories(smol PRIVATE ${CMAKE_SOURCE_DIR}/inc)

# compiler flags and stuff from https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/ and https://github.com/psycholns/TinyDX11

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

target_compile_options(smol PRIVATE
    /d2noftol3 /Zc:threadSafeInit- /nologo /std:c++latest /Os /Od /Oi /Gr /Gy /Gw /sdl- /GS- /GR- /Zl /fp:except- /EHs-c-
)

set(SMOL_CRT "${CMAKE_SOURCE_DIR}/ext/smol_crt.lib")
set(CRINKLER "${CMAKE_SOURCE_DIR}/ext/Crinkler.exe")

set(SMOL_LIBS kernel32.lib user32.lib d3d11.lib d3dcompiler.lib)

# TODO: add more libs that we need here later (just.. we need it for both paths of course!)
if(CMAKE_GENERATOR STREQUAL "Ninja")
    list(JOIN SMOL_LIBS " " SMOL_LIBS)
    set(CMAKE_CXX_LINK_EXECUTABLE
        "\"${CRINKLER}\" <OBJECTS> \"${SMOL_CRT}\" ${SMOL_LIBS} \
        /OUT:<TARGET> /ENTRY:WinMainCRTStartup /SUBSYSTEM:WINDOWS /NODEFAULTLIB /PRIORITY:NORMAL /UNSAFEIMPORT /COMPMODE:SLOW \
        /TINYIMPORT /TINYHEADER /OVERRIDEALIGNMENTS:8 /HASHSIZE:200 /ORDERTRIES:1000 /REPORT:${CMAKE_BINARY_DIR}/report.html")
else()
    target_link_libraries(smol PRIVATE ${SMOL_LIBS})
endif()