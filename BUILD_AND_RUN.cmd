@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
set "PUF_RUN=1"
if /i "%~1"=="--build-only" set "PUF_RUN="
if not "%~1"=="" if /i not "%~1"=="--build-only" goto :usage
if not exist "build\." mkdir "build"
if not exist "build\." goto :noout
:stage
set "PUF_JOB=build\job-%RANDOM%-%RANDOM%-%RANDOM%"
if exist "%PUF_JOB%" goto :stage
mkdir "%PUF_JOB%" 2>nul
if errorlevel 1 (
  if exist "%PUF_JOB%" goto :stage
  goto :noout
)
set "PUF_LOG=%PUF_JOB%\build.txt"
echo PickUrFont 0.2.6 - local x64 C build>"%PUF_LOG%"
echo [1/2] Looking for a C compiler...
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto :checkvc
set "PUF_WHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%PUF_WHERE%" set "PUF_WHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%PUF_WHERE%" goto :tiny
"%PUF_WHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath >"%PUF_JOB%\vs.txt" 2>nul
set "PUF_VS="
set /p "PUF_VS="<"%PUF_JOB%\vs.txt"
if not defined PUF_VS goto :tiny
if not exist "%PUF_VS%\VC\Auxiliary\Build\vcvars64.bat" goto :tiny
call "%PUF_VS%\VC\Auxiliary\Build\vcvars64.bat" >>"%PUF_LOG%" 2>&1
if errorlevel 1 goto :tiny
:checkvc
where cl.exe >nul 2>&1 || goto :tiny
where rc.exe >nul 2>&1 || goto :tiny
where link.exe >nul 2>&1 || goto :tiny
if /i not "%VSCMD_ARG_TGT_ARCH%"=="x64" goto :tiny
echo [2/2] Compiling C and the dialog resource with Microsoft C and the Windows SDK...
call :build_msvc >>"%PUF_LOG%" 2>&1
if errorlevel 1 goto :failed
goto :publish

:tiny
set "PUF_CC=%LOCALAPPDATA%\PickUrFont\Packages\0.2.2\toolchain\tcc.exe"
if exist "%PUF_CC%" goto :havecc
set "PUF_CC=%LOCALAPPDATA%\PickUrFont\Packages\0.2.1\toolchain\tcc.exe"
if exist "%PUF_CC%" goto :havecc
set "PUF_CC=%CD%\build\tools\tinycc-win64\tcc.exe"
if exist "%PUF_CC%" goto :havecc
echo Getting the portable x64 C compiler from GNU Savannah...
call :fetchcc >>"%PUF_LOG%" 2>&1
if errorlevel 1 goto :failed
:havecc
echo [2/2] Compiling the dialog resource and C source with TinyCC...
call :build_tiny >>"%PUF_LOG%" 2>&1
if errorlevel 1 goto :failed

:publish
if not exist "%PUF_JOB%\PickUrFont.exe" goto :failed
move /y "%PUF_JOB%\PickUrFont.exe" "PickUrFont.exe" >nul
if errorlevel 1 (
  echo Close the running PickUrFont window, then rebuild.
  goto :failed
)
echo Build succeeded.>>"%PUF_LOG%"
copy /y "%PUF_LOG%" "build\last-build.txt" >nul
rmdir /s /q "%PUF_JOB%"
echo Built "%CD%\PickUrFont.exe".
if not defined PUF_RUN goto :done
start "" ".\PickUrFont.exe"
if errorlevel 1 goto :launcherror
:done
popd
exit /b 0

:build_msvc
pushd "source" || exit /b 1
rc.exe /nologo /fo "..\%PUF_JOB%\PickUrFont.res" PickUrFont.rc
if errorlevel 1 goto :vcerr
cl.exe /nologo /TC /c /O2 /W4 /utf-8 /MT /DUNICODE /D_UNICODE /Fo"..\%PUF_JOB%\font_download.obj" font_download.c
if errorlevel 1 goto :vcerr
cl.exe /nologo /TC /c /O2 /W4 /utf-8 /MT /DUNICODE /D_UNICODE /Fo"..\%PUF_JOB%\PickUrFont.obj" PickUrFont.c
if errorlevel 1 goto :vcerr
link.exe /nologo /MACHINE:X64 /SUBSYSTEM:WINDOWS /MANIFEST:NO /INCREMENTAL:NO /OUT:"..\%PUF_JOB%\PickUrFont.exe" "..\%PUF_JOB%\PickUrFont.obj" "..\%PUF_JOB%\font_download.obj" "..\%PUF_JOB%\PickUrFont.res" user32.lib gdi32.lib kernel32.lib shell32.lib advapi32.lib ktmw32.lib wininet.lib bcrypt.lib uxtheme.lib
if errorlevel 1 goto :vcerr
popd
exit /b 0
:vcerr
popd
exit /b 1

:build_tiny
"%SystemRoot%\System32\cscript.exe" //nologo //E:JScript tools\compile-ui.js source "%PUF_JOB%\PickUrFont.resources.obj"
if not errorlevel 1 goto :tinycompile
where node.exe >nul 2>&1 || exit /b 1
node.exe tools\compile-ui.js source "%PUF_JOB%\PickUrFont.resources.obj" || exit /b 1
:tinycompile
"%PUF_CC%" -v
"%PUF_CC%" -nostdlib -nostdinc -Itools/tinycc/include -DPUF_PORTABLE_BUILD -o "%PUF_JOB%\PickUrFont.exe" "source\PickUrFont.c" "source\font_download.c" "%PUF_JOB%\PickUrFont.resources.obj" "tools\tinycc\imports\advapi32.def" "tools\tinycc\imports\gdi32.def" "tools\tinycc\imports\kernel32.def" "tools\tinycc\imports\ktmw32.def" "tools\tinycc\imports\msvcrt.def" "tools\tinycc\imports\shell32.def" "tools\tinycc\imports\user32.def" "tools\tinycc\imports\wininet.def" "tools\tinycc\imports\bcrypt.def" "tools\tinycc\imports\uxtheme.def"
exit /b %errorlevel%

:fetchcc
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -NonInteractive -Command ^
  "$ErrorActionPreference='Stop';" ^
  "[Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12;" ^
  "$tmp=(Resolve-Path -LiteralPath $env:PUF_JOB).Path; $zip=Join-Path $tmp 'tinycc.zip';" ^
  "$uri='https://download.savannah.gnu.org/releases/tinycc/tcc-0.9.27-win64-bin.zip';" ^
  "Invoke-WebRequest -UseBasicParsing -Uri $uri -OutFile $zip -TimeoutSec 90;" ^
  "$hash='34a721949a2583fdff725312da092fa0f5f1f284b702e6f811c6954714faabb2';" ^
  "if((Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash -ne $hash){throw 'Compiler archive SHA-256 mismatch'};" ^
  "Add-Type -AssemblyName System.IO.Compression.FileSystem; $out=Join-Path $tmp 'unpacked';" ^
  "[IO.Compression.ZipFile]::ExtractToDirectory($zip,$out); $cc=Join-Path $out 'tcc\tcc.exe';" ^
  "if(-not [IO.File]::Exists($cc)){throw 'Compiler archive layout is unexpected'};" ^
  "$dest=Split-Path -Parent $env:PUF_CC; [void][IO.Directory]::CreateDirectory((Split-Path -Parent $dest));" ^
  "try { [IO.Directory]::Move((Split-Path -Parent $cc),$dest) } catch { if(-not [IO.File]::Exists($env:PUF_CC)){throw} }"
exit /b %errorlevel%

:failed
type "%PUF_LOG%"
echo Build did not finish. Log: "%CD%\%PUF_LOG%".
goto :errorend
:launcherror
echo Windows could not start "%CD%\PickUrFont.exe".
goto :errorend
:noout
echo Unable to create a build folder. Extract the ZIP to a writable location.
goto :errorend
:usage
echo Usage: BUILD_AND_RUN.cmd [--build-only]
:errorend
if defined PUF_RUN pause
popd
exit /b 1
