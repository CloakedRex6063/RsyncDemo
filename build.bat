@echo off
setlocal

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" arm64_x86 >nul
if errorlevel 1 exit /b 1

if not exist build mkdir build

cl /nologo /c /std:c++latest /O1 /Oi /Gy /Gw /GS- /GR- /Zl /fp:fast ^
   /Fo:build\main.obj src\main.cpp
if errorlevel 1 exit /b 1

ext\Crinkler.exe build\main.obj kernel32.lib d3d11.lib user32.lib ^
   /OUT:build\Demo.exe /ENTRY:main /SUBSYSTEM:WINDOWS ^
   /COMPMODE:SLOW /TINYIMPORT /HASHSIZE:200 /ORDERTRIES:1000 /REPORT:build\report.html
if errorlevel 1 exit /b 1

dir build\Demo.exe | find "Demo.exe"