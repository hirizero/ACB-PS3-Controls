@echo off
setlocal enabledelayedexpansion

echo ========================================================
echo Building AC-PS3-Controls Plugins (x86 Release)
echo ========================================================

:: Check if cl.exe is already in PATH
where cl.exe >nul 2>&1
if %ERRORLEVEL% equ 0 goto COMPILE

:: Try locating VS2022 / BuildTools using vswhere
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VS_PATH=%%i"
    )
)

if defined VS_PATH (
    if exist "%VS_PATH%\VC\Auxiliary\Build\vcvars32.bat" (
        call "%VS_PATH%\VC\Auxiliary\Build\vcvars32.bat" >nul
        goto COMPILE
    )
)

:: Fallback standard paths
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat" (
    call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
    goto COMPILE
)
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" (
    call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
    goto COMPILE
)

echo [ERROR] Could not locate MSVC x86 build environment.
echo Please run this script inside 'x86 Native Tools Command Prompt for VS 2022'.
exit /b 1

:COMPILE
if not exist "bin" mkdir "bin"

echo.
echo [1/2] Compiling Assassin's Creed Brotherhood Plugin (ACB_PS3Controls.asi)...
cl /nologo /LD /O2 /std:c++17 /W3 /Gy /I"include" "src\ACB_PS3Controls_Plugin.cpp" /Fe:"bin\ACB_PS3Controls.asi" /link /DLL /OPT:REF /OPT:ICF user32.lib
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Failed to compile ACB_PS3Controls.asi
    exit /b 1
)

echo.
echo [2/2] Compiling Assassin's Creed Revelations Plugin (ACR_PS3Controls.asi)...
cl /nologo /LD /O2 /std:c++17 /W3 /Gy /I"include" "src\ACR_PS3Controls_Plugin.cpp" /Fe:"bin\ACR_PS3Controls.asi" /link /DLL /OPT:REF /OPT:ICF user32.lib
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Failed to compile ACR_PS3Controls.asi
    exit /b 1
)

:: Clean temporary build artifacts from current directory
del /q *.obj *.exp *.lib 2>nul

echo.
echo ========================================================
echo Build Successful! Output binaries saved in 'bin/':
echo   - bin\ACB_PS3Controls.asi
echo   - bin\ACR_PS3Controls.asi
echo ========================================================
exit /b 0
