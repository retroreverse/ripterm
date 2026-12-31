@echo off
rem RIPterm 1.54
rem Run on the work disk with Borland C++ 3.1 on T:
if "%1"=="ALL" goto dialconv
if "%1"=="DIALCONV" goto dialconv
if "%1"=="RIPTERM" goto ripterm
if "%1"=="RIPLINK" goto riplink
echo BUILD ALL, DIALCONV, RIPTERM or RIPLINK
goto end

:dialconv
T:\BIN\BCC -c -ml -d -K -O -IT:\INCLUDE DIALCONV.C
if errorlevel 1 goto failed
T:\BIN\TLINK /c /m /s T:\LIB\C0L DIALCONV,DIALCONV,DIALCONV,T:\LIB\CL
if errorlevel 1 goto failed
if "%1"=="DIALCONV" goto done

:ripterm
rem dosbuild.py generates RIPCC.BAT and FILES.TXT from MODULES.TXT.
rem BCC compiles 1343 C files and TASM assembles 29 ASM files.
if not exist RIP\FILES.TXT goto failed
if not exist RIP\RIPCC.BAT goto failed
cd RIP
if exist RIPCC.OK del RIPCC.OK
call RIPCC.BAT
cd ..
if not exist RIP\RIPCC.OK goto failed
echo Join the RIPterm objects on the host, then run BUILD RIPLINK.
goto end

:riplink
rem Borland overlays, TLINK 5.1
if not exist RIPLINK\RIP.RSP goto failed
cd RIPLINK
if exist RIPLIB.LIB del RIPLIB.LIB
BGIOBJ /F EGAVGA EGAVGA.OBJ _EGAVGA_driver_far
if errorlevel 1 goto linkerr
T:\BIN\TLIB @LIB.RSP
if errorlevel 1 goto linkerr
T:\BIN\TLINK @RIP.RSP
if errorlevel 1 goto linkerr
cd ..
copy /b RIPLINK\RIPTERM.EXE RIPTERM.EXE
if errorlevel 1 goto failed
goto done

:linkerr
cd ..
:failed
echo Build stopped. Check the work disk and compiler messages.
goto end
:done
echo Build complete.
:end
