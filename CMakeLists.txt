cmake_minimum_required(VERSION 3.21)
project(smol LANGUAGES CXX)

file(GLOB_RECURSE SMOL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

file(GLOB_RECURSE SMOL_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/inc/*.h
    ${CMAKE_SOURCE_DIR}/inc/*.hpp
)

add_executable(smol WIN32 ${SMOL_SOURCES} ${SMOL_HEADERS})

target_include_directories(smol PRIVATE ${CMAKE_SOURCE_DIR}/inc)

# compiler flags and stuff from https://conspiracy.hu/articles/11-creating-a-tiny-windows-executable/ and https://github.com/psycholns/TinyDX11

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

target_compile_options(smol PRIVATE
    /d2noftol3 /Zc:threadSafeInit- /nologo /std:c++latest /Os /Od /Oi /Gr /Gy /Gw /sdl- /GS- /GR- /Zl /fp:except- /EHs-c-
)

set(SMOL_CRT "${CMAKE_SOURCE_DIR}/ext/smol_crt.lib")
set(CRINKLER "${CMAKE_SOURCE_DIR}/ext/Crinkler.exe")

# TODO: add more libs that we need here later (just.. we need it for both paths of course!)
if(CMAKE_GENERATOR STREQUAL "Ninja")
    set(CMAKE_CXX_LINK_EXECUTABLE
        "\"${CRINKLER}\" <OBJECTS> \"${SMOL_CRT}\" kernel32.lib user32.lib d3d11.lib \
        /OUT:<TARGET> /MANIFEST:NO /DYNAMICBASE:NO /MACHINE:X86 /ENTRY:WinMainCRTStartup /SUBSYSTEM:WINDOWS /NODEFAULTLIB /OPT:REF /INCREMENTAL:NO /NOLOGO /SAFESEH /PRIORITY:NORMAL /UNSAFEIMPORT /COMPMODE:SLOW \
        /TINYIMPORT /TINYHEADER /OVERRIDEALIGNMENTS:8 /HASHSIZE:200 /ORDERTRIES:1000 /REPORT:${CMAKE_BINARY_DIR}/report.html")
else()
    target_link_libraries(smol PRIVATE kernel32 user32 d3d11)
endif()