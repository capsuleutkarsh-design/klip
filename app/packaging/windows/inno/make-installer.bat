@echo off
rem Builds the KLIP Video Editor installer.
rem   1. Stages build\app\klip.exe with Qt (windeployqt), the deps DLLs and translations into dist\klip
rem   2. Compiles klip.iss with Inno Setup into dist\KLIP-Video-Editor-Setup-<version>.exe
rem Run build.bat first. Layout assumed: <root>\olive (this repo), <root>\build, <root>\deps\install.
rem Optional: make-installer.bat <version>   (default 0.2.0)
setlocal
set HERE=%~dp0
for %%I in ("%HERE%..\..\..\..\..") do set ROOT=%%~fI
set DEPS=%ROOT%\deps\install
set STAGE=%ROOT%\dist\klip
set VERSION=%~1
if "%VERSION%"=="" set VERSION=0.2.0

set ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe
if not exist "%ISCC%" set ISCC=%ProgramFiles%\Inno Setup 6\ISCC.exe
if not exist "%ISCC%" (echo Inno Setup 6 not found. Install it from https://jrsoftware.org/isinfo.php & exit /b 1)
if not exist "%ROOT%\build\app\klip.exe" (echo build\app\klip.exe not found - run build.bat first & exit /b 1)

echo Staging into %STAGE% ...
if exist "%STAGE%" rmdir /s /q "%STAGE%"
mkdir "%STAGE%" || exit /b 1
copy /y "%ROOT%\build\app\klip.exe" "%STAGE%\" >nul || exit /b 1
copy /y "%ROOT%\build\app\*.qm" "%STAGE%\" >nul
copy /y "%ROOT%\olive\LICENSE" "%STAGE%\LICENSE.txt" >nul

rem Qt DLLs and plugins (platforms, styles, imageformats...) next to the exe; no qt.conf needed
"%DEPS%\bin\windeployqt.exe" --no-angle --no-translations --no-compiler-runtime --no-opengl-sw "%STAGE%\klip.exe" >nul || exit /b 1

rem Everything else KLIP links against (FFmpeg, OpenColorIO, OpenImageIO, OpenEXR, OTIO, Boost, VC++ runtime)
robocopy "%DEPS%\bin" "%STAGE%" *.dll /XF cyg*.dll /NFL /NDL /NJH /NJS /NP >nul
if %ERRORLEVEL% GEQ 8 exit /b 1

echo Compiling installer ...
"%ISCC%" /Q /DAppVersion=%VERSION% "/DStageDir=%STAGE%" "/DOutDir=%ROOT%\dist" "%HERE%klip.iss" || exit /b 1
echo.
echo Done: %ROOT%\dist\KLIP-Video-Editor-Setup-%VERSION%.exe
exit /b 0
