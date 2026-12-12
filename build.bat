@echo off
setlocal
cd /d "%~dp0"

where cl >nul 2>&1
if not errorlevel 1 goto build

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" set "VSWHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto novs

set "VSDIR="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR goto novc
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul

:build
echo Сборка приложения...
cl /nologo /std:c++17 /EHsc /utf-8 /O2 /MT /Fe:priemnaya.exe src\*.cpp
if errorlevel 1 goto fail

echo.
echo Сборка прошла успешно. Запускаю программу...
echo.
priemnaya.exe
goto end

:novs
echo.
echo Не найден Visual Studio. Установите Visual Studio с компонентом C++.
echo.
pause
exit /b 1

:novc
echo.
echo В Visual Studio не найден компилятор C++.
echo.
pause
exit /b 1

:fail
echo.
echo Сборка не удалась. Смотрите сообщения об ошибках выше.
echo.
pause
exit /b 1

:end
endlocal
