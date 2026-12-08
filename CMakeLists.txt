cmake_minimum_required(VERSION 3.21)
project(Demo LANGUAGES CXX)

file(GLOB_RECURSE DEMO_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

set(CMAKE_CXX_FLAGS "")
set(CMAKE_CXX_FLAGS_MINSIZEREL "")
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
set(CMAKE_CXX_STANDARD_LIBRARIES "")

add_executable(Demo ${DEMO_SOURCES})

target_compile_options(Demo PRIVATE
    /nologo /std:c++latest /O1 /Oi /Gy /Gw /GS- /GR- /Zl /fp:fast
)

set(CRINKLER ${CMAKE_SOURCE_DIR}/ext/Crinkler.exe)
set(CMAKE_CXX_LINK_EXECUTABLE
    "${CRINKLER} <OBJECTS> kernel32.lib d3d11.lib user32.lib \
    /OUT:<TARGET> /ENTRY:main /SUBSYSTEM:WINDOWS /COMPMODE:SLOW \
    /TINYIMPORT /HASHSIZE:200 /ORDERTRIES:1000 /REPORT:${CMAKE_BINARY_DIR}/report.html")