cmake_minimum_required(VERSION 3.21)
project(smol LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "")
set(CMAKE_CXX_FLAGS_MINSIZEREL "")

file(GLOB_RECURSE SMOL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

set(SMOL_RELEASE_SOURCES ${CMAKE_SOURCE_DIR}/src/crt.cpp)
set(SMOL_ICON ${CMAKE_SOURCE_DIR}/src/smol.rc)

list(REMOVE_ITEM SMOL_SOURCES ${SMOL_RELEASE_SOURCES})

file(GLOB_RECURSE SMOL_SHADERS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/shaders/*.hlsl
)

set_source_files_properties(${SMOL_SHADERS} PROPERTIES VS_TOOL_OVERRIDE "None")

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(SMOL_SHADER_HEADERS)
foreach(shader ${SMOL_SHADERS})
    get_filename_component(stem ${shader} NAME_WE)
    list(APPEND SMOL_SHADER_HEADERS ${CMAKE_SOURCE_DIR}/inc/shaders/${stem}_shader.h)
endforeach()

add_custom_command(
    OUTPUT ${SMOL_SHADER_HEADERS}
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/minify_shaders.py
    DEPENDS ${SMOL_SHADERS} ${CMAKE_SOURCE_DIR}/scripts/minify_shaders.py
    VERBATIM
)
add_custom_target(smol_shaders
    DEPENDS ${SMOL_SHADER_HEADERS}
    SOURCES ${SMOL_SHADERS}
)

set(SMOL_MAIN ${CMAKE_SOURCE_DIR}/src/main.cpp)
set(SMOL_FINAL_MAIN ${CMAKE_SOURCE_DIR}/src/final_main.cpp)
list(REMOVE_ITEM SMOL_SOURCES ${SMOL_FINAL_MAIN})
file(GLOB SMOL_HEADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/inc/*.h)
set_source_files_properties(${SMOL_MAIN} PROPERTIES HEADER_FILE_ONLY ON)

add_custom_command(
    OUTPUT ${SMOL_FINAL_MAIN}
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/final_output.py
    DEPENDS ${SMOL_MAIN} ${SMOL_HEADERS} ${SMOL_SHADER_HEADERS} ${CMAKE_SOURCE_DIR}/scripts/final_output.py
    VERBATIM
)

add_executable(smol WIN32 
    ${SMOL_SOURCES}
    ${SMOL_FINAL_MAIN}
    $<$<NOT:$<CONFIG:Debug>>:${SMOL_RELEASE_SOURCES}>
    ${SMOL_ICON}
)
add_dependencies(smol smol_shaders)

target_include_directories(smol PRIVATE ${CMAKE_SOURCE_DIR}/inc)

# compiler flags and stuff from https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/ and https://github.com/psycholns/TinyDX11

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

target_compile_options(smol PRIVATE 
    /nologo
    /std:c++latest
    /Od
)

target_compile_options(smol PRIVATE
    $<$<OR:$<CONFIG:Release>,$<CONFIG:MinSizeRel>>:
        /d2noftol3 
        /Zc:threadSafeInit- 
        /Os 
        /Oi 
        /Gr 
        /Gy 
        /Gw 
        /sdl- 
        /GS- 
        /GR- 
        /Zl 
        /fp:except- 
        /EHs-c- 
        /d2FH4-
    >
)

target_compile_options(smol PRIVATE
    $<$<CONFIG:Debug>:
        /Zi
        /RTC1
    >
)
# we need /DEBUG also in release because rekkrunchy this way outputs a .pdb which then gets turned into a .kkp file (used with https://github.com/ConspiracyHu/kkpView-public)
target_link_options(smol PRIVATE /MACHINE:x86 /SUBSYSTEM:WINDOWS /BASE:0x600000 /DYNAMICBASE:NO /DEBUG)

target_link_options(smol PRIVATE
    $<$<OR:$<CONFIG:Release>,$<CONFIG:MinSizeRel>>:
        /ENTRY:WinMainCRTStartup 
        /NODEFAULTLIB 
        /MANIFEST:NO 
        /INCREMENTAL:NO 
        /EMITPOGOPHASEINFO
        /OPT:REF
        /OPT:ICF
    >
)

target_link_options(smol PRIVATE
    $<$<CONFIG:Debug>:
        /OPT:NOREF
        /OPT:NOICF
    >
)

set(SMOL_CRT "${CMAKE_SOURCE_DIR}/ext/smol_crt.lib")
set(REKKRUNCHY "${CMAKE_SOURCE_DIR}/ext/rekkrunchy-0.30.3.exe")
set(CRINKLER "${CMAKE_SOURCE_DIR}/ext/Crinkler.exe")

set(SMOL_LIBS ole32.lib uuid.lib kernel32.lib user32.lib gdi32.lib d3d11.lib d3dcompiler.lib)

option(SMOL_CRINKLER "Link with Crinkler instead of link.exe + rekkrunchy" OFF)

if(SMOL_CRINKLER AND CMAKE_GENERATOR STREQUAL "Ninja")
    list(JOIN SMOL_LIBS " " SMOL_LIBS)
    set(CMAKE_CXX_LINK_EXECUTABLE
        "\"${CRINKLER}\" <OBJECTS> \"${SMOL_CRT}\" ${SMOL_LIBS} \
        /OUT:<TARGET> /ENTRY:WinMainCRTStartup /SUBSYSTEM:WINDOWS /NODEFAULTLIB /PRIORITY:NORMAL /UNSAFEIMPORT /COMPMODE:SLOW \
        /TINYIMPORT /TRANSFORM:CALLS /REPLACEDLL:ole32=combase /OVERRIDEALIGNMENTS:8 /HASHSIZE:200 /ORDERTRIES:1000 /REPORT:${CMAKE_BINARY_DIR}/report.html")
else()
    target_link_libraries(smol PRIVATE $<$<NOT:$<CONFIG:Debug>>:${SMOL_CRT}> ${SMOL_LIBS})
    add_custom_command(TARGET smol POST_BUILD COMMAND ${REKKRUNCHY} --best --out "$<TARGET_FILE_DIR:smol>/$<TARGET_FILE_BASE_NAME:smol>-compressed$<TARGET_FILE_SUFFIX:smol>" "$<TARGET_FILE:smol>")
endif()

add_custom_command(
        TARGET smol POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
                ${CMAKE_SOURCE_DIR}/file_id.diz
                "$<TARGET_FILE_DIR:smol>/file_id.diz")
