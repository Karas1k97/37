@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1

set "RESULT=1"
set "BUILD_CREATED="
set "OUTPUT_DIR=%CD%\build_ninja\bin"

for %%T in (cmake.exe) do set "CMAKE_EXE=%%~$PATH:T"
for %%T in (ninja.exe) do set "NINJA_EXE=%%~$PATH:T"
for %%T in (g++.exe) do set "CXX_EXE=%%~$PATH:T"
if not defined CXX_EXE if exist "C:\msys64\ucrt64\bin\g++.exe" set "CXX_EXE=C:\msys64\ucrt64\bin\g++.exe"

rem Visual Studio can supply CMake and Ninja when they are not on PATH.
for %%R in ("%ProgramFiles%" "%ProgramFiles(x86)%") do (
    for /d %%V in ("%%~fR\Microsoft Visual Studio\*") do (
        for /d %%I in ("%%~fV\*") do (
            if not defined CMAKE_EXE if exist "%%~fI\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" set "CMAKE_EXE=%%~fI\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
            if not defined NINJA_EXE if exist "%%~fI\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe" set "NINJA_EXE=%%~fI\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
        )
    )
)

if not defined CMAKE_EXE (
    echo CMake was not found. 1>&2
    goto :finish
)
if not defined NINJA_EXE (
    echo Ninja was not found. 1>&2
    goto :finish
)
if not defined CXX_EXE (
    echo MinGW-w64 GCC was not found. 1>&2
    goto :finish
)

for %%T in ("%CXX_EXE%") do set "GCC_BIN=%%~dpT"
set "PATH=%GCC_BIN%;%PATH%"

rem Keep CMake's intermediate files separate from the finished binaries.
for %%T in ("%TEMP%\.") do set "TEMP_ROOT=%%~fT"
set "BUILD_NAME=sort-build-%RANDOM%-%RANDOM%"
set "BUILD_DIR=%TEMP_ROOT%\%BUILD_NAME%"
mkdir "%BUILD_DIR%" || goto :finish
set "BUILD_CREATED=1"

"%CMAKE_EXE%" -S src -B "%BUILD_DIR%" -G Ninja -DCMAKE_BUILD_TYPE=Release ^
    "-DCMAKE_MAKE_PROGRAM:FILEPATH=%NINJA_EXE%" ^
    "-DCMAKE_CXX_COMPILER:FILEPATH=%CXX_EXE%" || goto :finish

"%CMAKE_EXE%" --build "%BUILD_DIR%" --parallel || goto :finish

"%CMAKE_EXE%" -E copy ^
    "%BUILD_DIR%\sort\libsort.dll.a" ^
    "%GCC_BIN%libgcc_s_seh-1.dll" ^
    "%GCC_BIN%libstdc++-6.dll" ^
    "%GCC_BIN%libwinpthread-1.dll" ^
    "%BUILD_DIR%\bin" || goto :finish

if not exist "%OUTPUT_DIR%\." (
    mkdir "%OUTPUT_DIR%" || goto :finish
)
copy /Y "%BUILD_DIR%\bin\*" "%OUTPUT_DIR%\" >nul || goto :finish

echo Build complete: "%OUTPUT_DIR%"
set "RESULT=0"

:finish
if defined BUILD_CREATED (
    for %%T in ("%BUILD_DIR%") do (
        if /i "%%~dpT"=="%TEMP_ROOT%\" if /i "%%~nxT"=="%BUILD_NAME%" rmdir /s /q "%%~fT"
    )
)
popd
exit /b %RESULT%
