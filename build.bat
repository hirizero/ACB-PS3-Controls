@echo off
setlocal enabledelayedexpansion

echo ========================================================
echo Building AC-PS3-Controls Plugins
echo ========================================================

:: Try locating VS2022 / BuildTools using vswhere
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VS_PATH=%%i"
    )
)

if defined VS_PATH (
    if exist "%VS_PATH%\VC\Auxiliary\Build\vcvars32.bat" (
        set "VCVARS32=%VS_PATH%\VC\Auxiliary\Build\vcvars32.bat"
        set "VCVARS64=%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat"
        goto FOUND_VC
    )
)

if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat" (
    set "VCVARS32=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"
    set "VCVARS64=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
    goto FOUND_VC
)
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" (
    set "VCVARS32=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat"
    set "VCVARS64=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    goto FOUND_VC
)

echo [ERROR] Could not locate MSVC build environment.
exit /b 1

:FOUND_VC
if not exist "bin" mkdir "bin"

echo.
echo [1/3] Compiling Assassin's Creed Brotherhood Plugin (x86: ACB_PS3Controls.asi)...
cmd.exe /c call "%VCVARS32%" ^>nul ^&^& cl /nologo /LD /O2 /std:c++17 /W3 /Gy /Iinclude src\ACB_PS3Controls_Plugin.cpp /Fe:bin\ACB_PS3Controls.asi /link /DLL /OPT:REF /OPT:ICF user32.lib
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Failed to compile ACB_PS3Controls.asi
    exit /b 1
)

echo.
echo [2/3] Compiling Assassin's Creed Revelations Plugin (x86: ACR_PS3Controls.asi)...
cmd.exe /c call "%VCVARS32%" ^>nul ^&^& cl /nologo /LD /O2 /std:c++17 /W3 /Gy /Iinclude src\ACR_PS3Controls_Plugin.cpp /Fe:bin\ACR_PS3Controls.asi /link /DLL /OPT:REF /OPT:ICF user32.lib
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Failed to compile ACR_PS3Controls.asi
    exit /b 1
)

echo.
echo [3/3] Compiling Assassin's Creed III Remastered Plugin (x64: AC3R_PS3Controls.asi)...
cmd.exe /c call "%VCVARS64%" ^>nul ^&^& cl /nologo /LD /O2 /std:c++17 /W3 /Gy /Iinclude src\AC3R_PS3Controls_Plugin.cpp /Fe:bin\AC3R_PS3Controls.asi /link /DLL /OPT:REF /OPT:ICF user32.lib
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Failed to compile AC3R_PS3Controls.asi
    exit /b 1
)

:: Clean temporary build artifacts from current directory
del /q *.obj *.exp *.lib 2>nul

echo.
echo ========================================================
echo Build Successful! Output binaries saved in 'bin/':
echo   - bin\ACB_PS3Controls.asi  (32-bit x86)
echo   - bin\ACR_PS3Controls.asi  (32-bit x86)
echo   - bin\AC3R_PS3Controls.asi (64-bit x64)
echo ========================================================
exit /b 0
