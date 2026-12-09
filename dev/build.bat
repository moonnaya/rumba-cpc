@echo off
rem build.bat - Builds the game (Windows). MTE MK1 v5 (La Churrera)
rem Copyleft 2010-2014, 2020-2023, 2026 The Mojon Twins
rem
rem   build.bat [game name] [zx^|zx128^|cpc]
rem
rem The same as build.sh (Linux): see it for what each step takes and makes.
rem Finds the Churrera tools (z88dk 1.10, splib2_mk2, cpcrslib_mk1v5 and the
rem converters) in %CHURRERA_HOME%, or in the folder written in
rem ..\.churrera_home, or in a parent folder that has env\z88dk.
rem
rem   zx (the default): ..\bin\game.tap, from gfx\speccy
rem   zx128: ..\bin\game.tap, with MODE_128K: the extra RAM (screens,
rem     charsets, levels, scripts) and the WYZ songs of mus\zx128
rem   cpc: ..\bin\game.sna and ..\bin\game.cdt, from gfx\cpc and mus\cpc
rem
rem A game with levels has levels\levels.txt (the folders, in order) and
rem levels\NAME\ (map.apor, work.png, sprites.png, cpc\work.png,
rem cpc\sprites.png, level.json: one "key": value a line).

setlocal
cd /d "%~dp0"
set GAME=%~1
if "%GAME%"=="" set GAME=game
set MACHINE=%~2
if "%MACHINE%"=="" set MACHINE=speccy
if "%MACHINE%"=="zx" set MACHINE=speccy
if "%MACHINE%"=="zx48" set MACHINE=speccy
if not "%MACHINE%"=="speccy" if not "%MACHINE%"=="zx128" if not "%MACHINE%"=="cpc" (
	echo ERROR: %MACHINE%: the platforms are zx, zx128 and cpc
	exit /b 1
)
set CONFIG=my\config.h

rem --- The tools ---------------------------------------------------------------

if "%CHURRERA_HOME%"=="" if exist ..\.churrera_home set /p CHURRERA_HOME=<..\.churrera_home
if "%CHURRERA_HOME%"=="" call :findhome "%CD%"
if not exist "%CHURRERA_HOME%\env\z88dk\bin\zcc.exe" (
	echo ERROR: can't find the Churrera tools. Set CHURRERA_HOME to the Churrera folder.
	exit /b 1
)
rem zcc 1.10 can't cope with spaces in paths: the short (8.3) names
for %%I in ("%CHURRERA_HOME%") do set CHURRERA_HOME=%%~sI
set Z88=%CHURRERA_HOME%\env\z88dk
set PATH=%Z88%\bin;%CHURRERA_HOME%\env\bin\windows;%PATH%
set Z80_OZFILES=%Z88%\lib\

if not exist assets mkdir assets
if not exist ..\bin mkdir ..\bin

rem zcc 1.10 reads its paths from zx.cfg (cpc.cfg), and they have to be
rem absolute: they are written here, for this build, with the real place of
rem z88dk.
for %%I in ("%CD%\assets") do set ZCCCFG=%%~sI\
call :zcccfg spec_crt0 mzx "-v -O2 -I. -lzx_clib -DZ80 -DSMALL_C -DSPECTRUM -D__SPECTRUM__ -M -DSCCZ80 -Cz+zx" > assets\zx.cfg
call :zcccfg cpc_crt0 cpc_math "-v -O2 -I. -DZ80 -DSMALL_C -DCPC -D__CPC__ -M -DSCCZ80 -Cz+cpc" > assets\cpc.cfg

call :defined USE_ZX0
if errorlevel 1 (
	echo ERROR: the Churrera compresses with ZX0: #define USE_ZX0 in my\config.h
	exit /b 1
)

rem The locks are tile 15; 99, no locks (no keys, or a map whose tile 15 is a
rem normal tile)
set LOCK_TILE=15
call :defined DEACTIVATE_KEYS
if not errorlevel 1 set LOCK_TILE=99
call :defined NO_LOCKS
if not errorlevel 1 set LOCK_TILE=99

rem --- The levels, or the map --------------------------------------------------

set LEVELS=
set OPT_LEVELS=
set LEVEL_NAMES=
set NLEVELS=0
set MAP_W=0
set MAP_H=1
set SCREENS=1
set WIDE=
set TALL=
if not exist ..\levels\levels.txt goto nolevels

echo ### Levels
set LEVELS=1
call :defined COMPRESSED_LEVELS
if errorlevel 1 set OPT_LEVELS=-DCOMPRESSED_LEVELS
rem With levels, the engine uses MAP_W and MAP_H for two things: MAP_W *
rem MAP_H, the buffers (as big as the biggest level), and MAP_W > 1 / MAP_H >
rem 1, whether the player can go left and right / up and down (some level is
rem wider / taller than a screen). So: the screens of the biggest level,
rem split so that each is more than 1 if some level goes that way.
for /f "usebackq eol=# tokens=1" %%L in ("..\levels\levels.txt") do call :levelsize %%L || goto error
if %NLEVELS%==0 (
	echo ERROR: levels\levels.txt lists no levels
	exit /b 1
)
set MAP_W=%SCREENS%
set MAP_H=1
if defined TALL (
	set MAP_W=1
	set MAP_H=%SCREENS%
)
if defined WIDE if defined TALL (
	set /a "MAP_W=(SCREENS + 1) / 2"
	set MAP_H=2
)
call :defined MAP_W
if errorlevel 1 goto mapsize
call :value MAP_W
set CW=%VAL%
call :value MAP_H
set CH=%VAL%
set /a CS=CW * CH
if %CS% LSS %SCREENS% (
	echo ERROR: MAP_W * MAP_H in my\config.h is smaller than the biggest level ^(%SCREENS% screens^)
	exit /b 1
)
set MAP_W=%CW%
set MAP_H=%CH%
goto mapsize

:nolevels
call :defined COMPRESSED_LEVELS
if not errorlevel 1 (
	echo ERROR: COMPRESSED_LEVELS, but there is no levels\levels.txt
	exit /b 1
)
if not exist ..\map\mapa.apor goto mapconfig
call :aporsize ..\map\mapa.apor || goto error
set MAP_W=%LMAP_W%
set MAP_H=%LMAP_H%
goto mapsize
:mapconfig
call :value MAP_W
set MAP_W=%VAL%
call :value MAP_H
set MAP_H=%VAL%

:mapsize
> assets\mapsize.h echo // The map's size (build.bat, from the map)
>> assets\mapsize.h echo #ifndef MAP_W
>> assets\mapsize.h echo 	#define MAP_W %MAP_W%
>> assets\mapsize.h echo 	#define MAP_H %MAP_H%
>> assets\mapsize.h echo #endif

rem --- The script ----------------------------------------------------------------

set SCRIPT_OFFS=
call :defined ACTIVATE_SCRIPTING
if errorlevel 1 goto noscript

echo ### Script
if not exist ..\script\script.spt (
	echo ERROR: ACTIVATE_SCRIPTING, but there is no script\script.spt
	exit /b 1
)
set /a ROOMS=MAP_W * MAP_H
if exist assets\msc rmdir /s /q assets\msc
mkdir assets\msc
copy /y ..\script\script.spt assets\msc\script.spt > nul
rem msc4 v=5.X: msc3_mk1's language, the interpreter in assembly (msc.h)
set RAMPAGE=
if "%MACHINE%"=="zx128" set RAMPAGE=rampage=1
cd assets\msc
msc4 in=script.spt v=5.X rooms=%ROOMS% %RAMPAGE% > msc.log 2>&1
if errorlevel 1 goto scripterror
findstr /C:"ERROR" msc.log > nul
if not errorlevel 1 goto scripterror
cd ..\..
copy /y assets\msc\msc.h my\ > nul
copy /y assets\msc\msc-config.h my\ > nul
copy /y assets\msc\scripts.bin . > nul
rmdir /s /q assets\msc
rem Where each level's scripts start (script.spt: one END_OF_LEVEL each)
set NOFFS=0
for /f "tokens=3" %%V in ('findstr /R /C:"^#define [A-Za-z0-9_]* 0x" my\msc-config.h') do call :addoff %%V
if not defined LEVELS goto noscript
if %NOFFS% LSS %NLEVELS% (
	echo ERROR: script\script.spt has the scripts of %NOFFS% levels, levels\levels.txt has %NLEVELS% ^(END_OF_LEVEL ends each level^)
	exit /b 1
)
goto noscript

:scripterror
type msc.log
cd ..\..
echo ERROR: the script has errors
exit /b 1

:noscript

rem --- The map, without levels ---------------------------------------------------

if defined LEVELS goto mapdone
echo ### Map, enemies and hotspots
set PACKED=packed
call :defined UNPACKED_MAP
if not errorlevel 1 set PACKED=
if not exist ..\map\mapa.apor goto mapmk1
rem The map, the enemies and hotspots, and the behaviours of the tiles
apor2mk1 ..\map\mapa.apor --map assets\mapa.map --ene assets\enems.ene --behs assets\behs.txt || goto error
set MAPF=assets\mapa.map
set ENEF=assets\enems.ene
set /p BEHSALL=<assets\behs.txt
rem (the first 48: the tiles)
set BEHS=
set NB=0
for %%V in (%BEHSALL%) do call :beh %%V
> assets\behs.h echo // The behaviours of the tiles (build.bat, from map/mapa.apor)
>> assets\behs.h echo unsigned char behs [] = {
>> assets\behs.h echo 	%BEHS%
>> assets\behs.h echo };
goto mapconv
:mapmk1
set MAPF=..\map\mapa.MAP
set ENEF=..\enems\enems.ene
> assets\behs.h echo // (the behaviours are in my/config.h)
:mapconv
mk1_mapcnv %MAPF% assets\mapa.h %MAP_W% %MAP_H% 15 10 %LOCK_TILE% %PACKED% > assets\mapcnv.log || goto error
findstr /I /C:"warning" assets\mapcnv.log
rem Hotspots of 2 or 3 bytes: what is left after the enemies
for %%F in (%ENEF%) do set ESIZE=%%~zF
set /a HS=(ESIZE - 261 - MAP_W * MAP_H * 24) / (MAP_W * MAP_H)
set TWOB=
if %HS%==2 set TWOB=2bytes
mk1_ene2h %ENEF% assets\enems.h %TWOB% > nul || goto error
if exist assets\mapa.map del assets\mapa.map
if exist assets\enems.ene del assets\enems.ene
if exist assets\behs.txt del assets\behs.txt
:mapdone

if "%MACHINE%"=="cpc" goto cpc

rem --- The ZX Spectrum (48K and 128K) --------------------------------------------

set GFX=..\gfx\speccy
if not exist %GFX%\nul set GFX=..\gfx
set INK=%TS2BIN_INK%
if "%INK%"=="" set INK=7
set OPT=
if "%MACHINE%"=="zx128" set OPT=-DMODE_128K

echo ### Tileset and sprites
if defined LEVELS (
	rem The tiles and the sprites come in each level
	ts2bin %GFX%\font.png notiles font.bin %INK% > nul || goto error
) else (
	ts2bin %GFX%\font.png %GFX%\work.png tileset.bin %INK% > nul || goto error
	mk1_sprcnv %GFX%\sprites.png assets\sprites.h > nul || goto error
)
mk1_sprcnvbin %GFX%\sprites_extra.png sprites_extra.bin 1 > nul || goto error
mk1_sprcnvbin8 %GFX%\sprites_bullet.png sprites_bullet.bin 1 > nul || goto error

echo ### Screens
rem (what goes to the extra RAM, in order: assets\list.txt)
type nul > assets\list.txt
for %%S in (title marco ending) do call :zxscreen %%S || goto error
png2scr %GFX%\loading.png assets\loading.scr > nul || goto error

if not "%MACHINE%"=="zx128" goto zxlevels

echo ### The extra RAM
for %%F in (%GFX%\screens\*.png) do call :extrascreen %%F || goto error
for %%F in (%GFX%\charsets\*.png) do call :charset %%F || goto error
if not defined LEVELS goto librarian

echo ### Levels
if exist assets\levels rmdir /s /q assets\levels
mkdir assets\levels
type nul > assets\levels\table.txt
set K=0
if exist ..\bin\lv_*.bin del /q ..\bin\lv_*.bin
for %%L in (%LEVEL_NAMES%) do call :bundle %%L || goto error
> assets\levelset.h echo // The levels (build.bat, from levels/levels.txt): bundles in the extra RAM
>> assets\levelset.h echo LEVEL levels [] = {
type assets\levels\table.txt >> assets\levelset.h
>> assets\levelset.h echo };
>> assets\levelset.h echo.
>> assets\levelset.h echo #ifndef MAX_LEVELS
>> assets\levelset.h echo 	#define MAX_LEVELS %K%
>> assets\levelset.h echo #endif

:librarian
rem The scripts, first in their RAM page
if exist ..\bin\preload?.bin del ..\bin\preload?.bin
call :defined ACTIVATE_SCRIPTING
if errorlevel 1 goto noprelo
call :value SCRIPT_PAGE
copy /y scripts.bin ..\bin\preload%VAL%.bin > nul
:noprelo
if exist ..\bin\ram?.bin del ..\bin\ram?.bin
mk1_librarian list=assets\list.txt index=assets\librarian.h bins_prefix=..\bin\ rams_prefix=..\bin\ > assets\librarian.log 2>&1
if errorlevel 1 (
	type assets\librarian.log
	echo ERROR: the extra RAM is full
	exit /b 1
)
if exist ..\bin\preload?.bin del ..\bin\preload?.bin

echo ### Music (RAM 1)
set MUS=..\mus\zx128
if exist assets\wyz rmdir /s /q assets\wyz
mkdir assets\wyz
copy /y speccy\wyz\WYZproPlay47aZXc.ASM assets\wyz\ > nul
copy /y %MUS%\instrumentos.asm assets\wyz\ > nul || goto error
copy /y %MUS%\efectos.asm assets\wyz\ > nul || goto error
type nul > assets\wyz\songs.asm
call :songlist %MUS% assets\songs.txt
set K=0
set TABLE=
set BIGGEST=0
for /f "usebackq delims=" %%M in ("assets\songs.txt") do call :zx128song %%M || goto error
if %K%==0 (
	echo ERROR: there are no songs in mus\zx128
	exit /b 1
)
>> assets\wyz\songs.asm echo.
>> assets\wyz\songs.asm echo TABLA_SONG:	DW	%TABLE%
cd assets\wyz
pasmo WYZproPlay47aZXc.ASM ..\..\..\bin\ram1.bin symbols.txt > nul 2>&1
cd ..\..
rem The engine calls the player at these addresses (speccy/sound/wyzplayer.h)
call :wyzsymbol INICIO 0C000H || goto error
call :wyzsymbol INIT_BUFFERS 0C018H || goto error
call :wyzsymbol CARGA_CANCION 0C087H || goto error
call :wyzsymbol PLAYER_OFF 0C062H || goto error
call :wyzsymbol INICIA_EFECTO 0C47EH || goto error
rem Each song is unpacked after the player: the biggest has to fit
for %%F in (..\bin\ram1.bin) do set R1=%%~zF
set /a R1B=R1 + BIGGEST
if %R1B% GTR 16384 (
	echo ERROR: RAM 1: the player and the songs ^(%R1% bytes^) and the biggest song unpacked ^(%BIGGEST%^) take more than 16384 bytes
	exit /b 1
)
rmdir /s /q assets\wyz

:zxlevels
if not defined LEVELS goto zxcompile
if not "%MACHINE%"=="speccy" goto zxcompile
echo ### Levels
call :levelpieces speccy || goto error

:zxcompile
echo ### Compiling
if exist ..\bin\%GAME%.bin del ..\bin\%GAME%.bin
if exist zcc_opt.def del zcc_opt.def
zcc +zx -vn -m mk1.c -O3 %OPT% %OPT_LEVELS% -o ..\bin\%GAME%.bin -lsplib2_mk2 -zorg=24000 || goto error
if not exist ..\bin\%GAME%.bin goto error
printsize ..\bin\%GAME%.bin

echo ### Tape
if "%MACHINE%"=="zx128" goto tape128
mktap -o ..\bin\%GAME%.tap -n %GAME% -c ..\bin\%GAME%.bin -a 24000 -s assets\loading.scr > nul || goto error
goto zxdone

:tape128
for %%F in (..\bin\%GAME%.bin) do set SIZE=%%~zF
set /a END=24000 + SIZE
rem Up to the interrupt vectors (0xF000)
if %END% GTR 61440 (
	echo ERROR: the game is too big: it ends at %END%, over the interrupt table ^(61440^)
	exit /b 1
)
rem The code that pages RAM in at 0xC000 can't be up there
for %%S in (SETRAMBANK _ISR _WYZ_INIT _WYZ_PLAY_SOUND _WYZ_PLAY_MUSIC _WYZ_STOP_SOUND _GET_RESOURCE MSC_READ_BYTE) do call :below48k %%S || goto error

rem The loader (it is a BASIC program, with OVER USR 7 in it) loads the
rem screen, each RAM page and the game
> assets\loader.asm echo 	org $5ccb
>> assets\loader.asm echo 	ld  sp, 23999
>> assets\loader.asm echo 	di
>> assets\loader.asm echo 	db $de, $c0, $37, $0e, $8f, $39, $96 ; OVER USR 7 ($5ccb)
>> assets\loader.asm echo.
>> assets\loader.asm echo 	call blackout
>> assets\loader.asm echo.
>> assets\loader.asm echo 	scf
>> assets\loader.asm echo 	ld  a, $ff
>> assets\loader.asm echo 	ld  ix, $4000
>> assets\loader.asm echo 	ld  de, 6912
>> assets\loader.asm echo 	call $0556
>> assets\loader.asm echo 	di
>> assets\loader.asm echo.
set BLOCKS=-d assets\loading.scr
for %%N in (1 3 4 6 7) do call :loaderpage %%N
>> assets\loader.asm echo 	ld  a, $10
>> assets\loader.asm echo 	ld  bc, $7ffd
>> assets\loader.asm echo 	out (c), a
>> assets\loader.asm echo 	scf
>> assets\loader.asm echo 	ld  a, $ff
>> assets\loader.asm echo 	ld  ix, 24000
>> assets\loader.asm echo 	ld  de, %SIZE%
>> assets\loader.asm echo 	call $0556
>> assets\loader.asm echo 	di
>> assets\loader.asm echo 	jp  24000
>> assets\loader.asm echo.
>> assets\loader.asm echo blackout:
>> assets\loader.asm echo 	ld  bc, 767
>> assets\loader.asm echo 	ld  hl, $5800
>> assets\loader.asm echo 	ld  de, $5801
>> assets\loader.asm echo 	ld  (hl), l
>> assets\loader.asm echo 	ldir
>> assets\loader.asm echo 	ret
pasmo assets\loader.asm assets\loader.bin > nul || goto error
mktap -o ..\bin\%GAME%.tap -n %GAME% -b assets\loader.bin %BLOCKS% -d ..\bin\%GAME%.bin > nul || goto error

:zxdone
for %%F in (tileset.bin font.bin sprites_extra.bin sprites_bullet.bin zcc_opt.def assets\loading.scr assets\zx.cfg assets\cpc.cfg) do if exist %%F del %%F
echo Done: bin\%GAME%.tap
exit /b 0

rem --- The Amstrad CPC -----------------------------------------------------------

:cpc
set GFX=..\gfx\cpc
set MUS=..\mus\cpc
call :value CPC_GFX_MODE
set M=%VAL%
if "%M%"=="" set M=0
set PAL=pal=%GFX%\pal.png
set PP=
call :defined PIXELPERFECT
if not errorlevel 1 set PP=pixelperfectm%M%
set NEED=pal font work sprites sprites_extra sprites_bullet title ending loading
if defined LEVELS set NEED=pal font sprites_extra sprites_bullet title ending loading
for %%F in (%NEED%) do if not exist %GFX%\%%F.png (
	echo ERROR: gfx\cpc\%%F.png is missing
	exit /b 1
)

echo ### Palette, tileset and sprites
mkts_om platform=cpc mode=pals in=%GFX%\pal.png prefix=my_inks out=assets\pal.h silent > nul || goto error
mkts_om platform=cpc cpcmode=%M% %PAL% mode=chars greyordered in=%GFX%\font.png out=assets\font.bin silent > nul || goto error
if defined LEVELS goto cpcextra
mkts_om platform=cpc cpcmode=%M% %PAL% mode=strait2x2 greyordered in=%GFX%\work.png out=assets\work.bin silent > nul || goto error
rem (funcs2b: the sprite routines of cpcrslib_mk1v5 are the 2b ones)
mkts_om platform=cpc cpcmode=%M% %PAL% mode=sprites in=%GFX%\sprites.png out=assets\sprites.bin mappings=assets\spriteset_mappings.h %PP% funcs2b silent > nul || goto error
:cpcextra
mkts_om platform=cpc cpcmode=%M% %PAL% mode=sprites in=%GFX%\sprites_extra.png out=assets\sprites_extra.bin silent > nul || goto error
mkts_om platform=cpc cpcmode=%M% %PAL% mode=sprites in=%GFX%\sprites_bullet.png out=assets\sprites_bullet.bin metasize=1,1 silent > nul || goto error

echo ### Screens
for %%S in (title marco ending) do call :cpcscreen %%S || goto error
rem The loading screen: the whole screen, with its own palette
rem (pal_loading.png, or pal.png)
set LPAL=%GFX%\pal_loading.png
if not exist %LPAL% set LPAL=%GFX%\pal.png
mkts_om platform=cpc cpcmode=%M% pal=%LPAL% mode=scr in=%GFX%\loading.png out=assets\loading.bin silent > nul || goto error

echo ### The LUT for the transparent pixels
pasmo cpc\assets\cpc_TrPixLutM%M%.asm assets\trpixlut.bin > nul || goto error
zx0 -f assets\trpixlut.bin assets\trpixlutc.bin > nul || goto error

rem The songs are unpacked, one at a time, in the song buffer: up to the
rem superbuffer (0x9000 = 36864), so it starts 36864 minus the biggest song
set SONG_BUFFER=36864
call :defined SOUND_NONE
if not errorlevel 1 goto cpclevels
echo ### Music
rem WYZ: the instruments of mus\cpc\instrumentos.asm, and each song
rem (mus\cpc: songs.txt, or the .mus by name) compressed, in assets\songs.h
wyzTrackerParser %MUS%\instrumentos.asm assets\instrumentos.h > nul || goto error
call :songlist %MUS% assets\songs.txt
set K=0
set TABLE=
> assets\songs.h echo // The songs (build.bat, from mus/cpc): song n is wyz_songs [n]
>> assets\songs.h echo extern unsigned char *wyz_songs [0];
>> assets\songs.h echo #asm
for /f "usebackq delims=" %%M in ("assets\songs.txt") do call :cpcsong %%M || goto error
if "%TABLE%"=="" set TABLE=0
>> assets\songs.h echo 	._wyz_songs
>> assets\songs.h echo 		defw %TABLE%
>> assets\songs.h echo #endasm
if %K%==0 (
	echo ERROR: there are no songs in mus\cpc
	exit /b 1
)

:cpclevels
if not defined LEVELS goto cpccompile
echo ### Levels
call :levelpieces cpc || goto error

:cpccompile
echo ### Compiling
if exist ..\bin\%GAME%.bin del ..\bin\%GAME%.bin
if exist zcc_opt.def del zcc_opt.def
zcc +cpc -vn -m -O3 -DCPC -DWYZ_SONG_BUFFER=%SONG_BUFFER% %OPT_LEVELS% -zorg=1024 -lcpcrslib_mk1v5 cpc\tilemap_conf.asm mk1.c -o ..\bin\%GAME%.bin || goto error
if not exist ..\bin\%GAME%.bin goto error
if exist zcc_opt.def del zcc_opt.def
for %%F in (..\bin\%GAME%.bin) do set SIZE=%%~zF
set /a END=1024 + SIZE
rem Up to the song buffer
set /a FREE=SONG_BUFFER - END
echo %GAME%.bin: %SIZE% bytes, 1024 to %END% (%FREE% bytes free; the song buffer: %SONG_BUFFER%)
if %FREE% LSS 0 (
	echo ERROR: the game is too big: it runs over the song buffer ^(%SONG_BUFFER%: 36864 minus the biggest song^).
	exit /b 1
)

echo ### Snapshot
if exist ..\bin\%GAME%.sna del ..\bin\%GAME%.sna
cpctbin2sna ..\bin\%GAME%.bin 0x400 -pc 0x400 -o ..\bin\%GAME%.sna > nul || goto error

echo ### Tape
rem A loader (in BASIC format, from the firmware) loads the real loader,
rem which loads the loading screen and the game (zx7, fast blocks)
if exist assets\loading.zx7 del assets\loading.zx7
if exist assets\game.zx7 del assets\game.zx7
zx7 assets\loading.bin assets\loading.zx7 > nul || goto error
zx7 ..\bin\%GAME%.bin assets\game.zx7 > nul || goto error
imanol in=cpc\loader\loader.asm-orig out=assets\loader.asm ^
	scrc_size=?assets\loading.zx7 ^
	mainbin_size=?assets\game.zx7 ^
	loading_palette=!%LPAL% ^
	loader_mode=0 > nul || goto error
pasmo assets\loader.asm assets\loader.bin > nul || goto error
imanol in=cpc\loader\preloader.asm-orig out=assets\preloader.asm ^
	loader_size=?assets\loader.bin ^
	loader_mode=0 > nul || goto error
pasmo assets\preloader.asm assets\preloader.bin > nul || goto error
if exist ..\bin\%GAME%.cdt del ..\bin\%GAME%.cdt
cpc2cdt -r %GAME% -m cpc -l 1024 -x 1024 -p 2000 assets\preloader.bin ..\bin\%GAME%.cdt > nul || goto error
cpc2cdt -r LOADER -m raw1full -rl 740 -p 2000 assets\loader.bin ..\bin\%GAME%.cdt > nul || goto error
cpc2cdt -r SCR -m raw1full -rl 740 -p 2000 assets\loading.zx7 ..\bin\%GAME%.cdt > nul || goto error
cpc2cdt -r MAIN -m raw1full -rl 740 -p 2000 assets\game.zx7 ..\bin\%GAME%.cdt > nul || goto error
if exist assets\zx.cfg del assets\zx.cfg
if exist assets\cpc.cfg del assets\cpc.cfg
echo Done: bin\%GAME%.sna, bin\%GAME%.cdt
exit /b 0

:error
echo ERROR: the build failed.
exit /b 1

rem =============================================================================
rem The steps (call :name)
rem =============================================================================

rem Is %1 defined (on) in my\config.h? errorlevel 0: yes
:defined
findstr /R /C:"^[ 	]*#define[ 	][ 	]*%1\>" %CONFIG% > nul
exit /b

rem The value of %1 in my\config.h, in VAL
:value
set VAL=
for /f "tokens=3" %%V in ('findstr /R /C:"^[ 	]*#define[ 	][ 	]*%1\>" %CONFIG%') do if not defined VAL set VAL=%%V
exit /b 0

rem zx.cfg / cpc.cfg: %1 crt0, %2 math library, %3 options
:zcccfg
echo Z80EXE		z80asm
echo CPP		zcpp
echo LINKER		z80asm
echo COMPILER	sccz80
echo COPTEXE		copt
echo COPYCMD		copy
echo APPMAKER	appmake
echo Z88MATHFLG	-D__NATIVE_MATH__
echo STYLECPP	2
echo INCPATH		-I%Z88%\include
echo ASMOPTS		-Mo -I%Z88%\lib
echo COPTRULES1	%Z88%\lib\z80rules.1
echo COPTRULES2	%Z88%\lib\z80rules.2
echo COPTRULES3	%Z88%\lib\z80rules.0
echo CRT0		%Z88%\lib\%1
echo LINKOPTS	-a -m -Mo -L%Z88%\lib\clibs -I%Z88%\lib
echo Z88MATHLIB	%2
echo STARTUPLIB	z80_crt0
echo GENMATHLIB	gen_math
echo OPTIONS		%~3
exit /b 0

rem The size of a map (Aportador): %1 the .apor, in LMAP_W, LMAP_H
:aporsize
set LMAP_W=
set LMAP_H=
for /f "tokens=1,2 delims==" %%A in ('apor2mk1 %1 --info') do (
	if "%%A"=="MAP_W" set LMAP_W=%%B
	if "%%A"=="MAP_H" set LMAP_H=%%B
)
if "%LMAP_W%"=="" exit /b 1
exit /b 0

rem A level of levels.txt: %1 its folder. SCREENS: the biggest map; WIDE,
rem TALL: some map is wider, taller than a screen
:levelsize
call :levelfile %1 apor map.apor || exit /b 1
call :aporsize %LF% || exit /b 1
set /a LS=LMAP_W * LMAP_H
if %LS% GTR %SCREENS% set SCREENS=%LS%
if %LMAP_W% GTR 1 set WIDE=1
if %LMAP_H% GTR 1 set TALL=1
set LEVEL_NAMES=%LEVEL_NAMES% %1
set /a NLEVELS+=1
exit /b 0

rem A level's files: its own, or those of the level its level.json names
rem ("apor": map.apor, "tiles": work.png and cpc\work.png, "sprites":
rem sprites.png and cpc\sprites.png). One step: the level named has its own.
rem %1 the level, %2 the key: the level in FROM
:levelfrom
set FROM=%1
set J_%2=
if exist ..\levels\%1\level.json for /f "usebackq tokens=1,* delims=:" %%A in ("..\levels\%1\level.json") do call :jsonkv %%A %%B
call set LFV=%%J_%2%%
if "%LFV%"=="" exit /b 0
if not exist ..\levels\%LFV%\ (
	echo ERROR: levels\%1\level.json: "%2": "%LFV%": there is no levels\%LFV%
	exit /b 1
)
set J_%2=
if exist ..\levels\%LFV%\level.json for /f "usebackq tokens=1,* delims=:" %%A in ("..\levels\%LFV%\level.json") do call :jsonkv %%A %%B
call set LFW=%%J_%2%%
if not "%LFW%"=="" (
	echo ERROR: levels\%1\level.json: "%2": "%LFV%", which takes it from another: name that one
	exit /b 1
)
set FROM=%LFV%
exit /b 0

rem The file: %1 the level, %2 the key, %3 the file (map.apor, cpc\work.png...)
rem in LF
:levelfile
call :levelfrom %1 %2 || exit /b 1
set LF=..\levels\%FROM%\%3
if not exist %LF% (
	echo ERROR: levels\%FROM%\%3 is missing
	exit /b 1
)
exit /b 0

rem map_from in a map.apor (%1): its value in MF
:mapfrom
set MF=
for /f "usebackq tokens=1,* delims=:" %%A in (`findstr /C:"\"map_from\"" "%1"`) do call :mapfrom2 %%B
exit /b 0
:mapfrom2
set "MF=%~1"
exit /b 0

rem What a level takes from others (%1), in SAYS
:levelsays
set SAYS=
call :levelfrom %1 apor
if not "%FROM%"=="%1" set SAYS=%SAYS%, map and enemies of %FROM%
call :mapfrom %APOR%
if "%MF%"=="" goto levelsays_tiles
set MF=%MF:/map.apor=%
set MF=%MF:../=%
set SAYS=%SAYS%, the map of %MF%
:levelsays_tiles
call :levelfrom %1 tiles
if not "%FROM%"=="%1" set SAYS=%SAYS%, tiles of %FROM%
call :levelfrom %1 sprites
if not "%FROM%"=="%1" set SAYS=%SAYS%, sprites of %FROM%
if "%SAYS%"=="" (set SAYS=its own files) else set SAYS=%SAYS:~2%
exit /b 0

rem A level's scripts start at this offset (msc-config.h): one more
:addoff
set SCRIPT_OFF_%NOFFS%=%1
set /a NOFFS+=1
exit /b 0

rem The level's script offset, for the levels' table: %1 the level's number,
rem in SOFF (", 0x0000"; nothing without ACTIVATE_SCRIPTING)
:scriptof
set SOFF=
call :defined ACTIVATE_SCRIPTING
if errorlevel 1 exit /b 0
call set SOFF=, %%SCRIPT_OFF_%1%%
exit /b 0

rem A value of a level.json line: "key": value, (J_key)
:jsonkv
if "%~1"=="" exit /b 0
set "J_%~1=%~2"
exit /b 0

rem The level's data: levels\%1 into assets\levels\%1.bun (a level bundle)
rem and its parts (assets\levels\%1_map.bin...: pieces=)
:buildlevel
set L=%1
set D=..\levels\%1
if not exist %D%\level.json (
	echo ERROR: levels\%1\level.json is missing
	exit /b 1
)
rem Its files (its own, or another level's), before its values: reading
rem another level.json changes J_...
call :levelfile %1 apor map.apor || exit /b 1
set APOR=%LF%
rem (the Spectrum's, for buildlevels: on the CPC, those there are)
call :levelfrom %1 tiles || exit /b 1
set ZT=%D%\work.png
if exist ..\levels\%FROM%\work.png set ZT=..\levels\%FROM%\work.png
call :levelfrom %1 sprites || exit /b 1
set ZS=%D%\sprites.png
if exist ..\levels\%FROM%\sprites.png set ZS=..\levels\%FROM%\sprites.png
if "%MACHINE%"=="cpc" goto buildlevel_cpcfiles
call :levelfile %1 tiles work.png || exit /b 1
set ZT=%LF%
call :levelfile %1 sprites sprites.png || exit /b 1
set ZS=%LF%
goto buildlevel_files
:buildlevel_cpcfiles
call :levelfile %1 tiles cpc\work.png || exit /b 1
set TILES=%LF%
call :levelfile %1 sprites cpc\sprites.png || exit /b 1
set SPRITES=%LF%
:buildlevel_files
call :levelsays %1
for %%K in (scr_ini ini_x ini_y max_objs enems_life ink music) do set J_%%K=
for /f "usebackq tokens=1,* delims=:" %%A in ("%D%\level.json") do call :jsonkv %%A %%B
call :aporsize %APOR% || exit /b 1
apor2mk1 %APOR% --map assets\levels\%L%.map --ene assets\levels\%L%.ene --behs assets\levels\%L%.behs || exit /b 1
for %%F in (assets\levels\%L%.ene) do set ESIZE=%%~zF
set /a HS=(ESIZE - 261 - LMAP_W * LMAP_H * 24) / (LMAP_W * LMAP_H)
if not %HS%==3 (
	echo ERROR: %APOR%: the hotspots have to be of 3 bytes ^(Aportador: the map's properties^)
	exit /b 1
)
set LOCK=lock=15
if %LOCK_TILE%==99 set LOCK=
set LINK=%J_ink%
if "%LINK%"=="" set LINK=%TS2BIN_INK%
if "%LINK%"=="" set LINK=7
set /a MAPSIZE=MAP_W * MAP_H
mk1_buildlevels assets\levels\%L%.bun mapsize=%MAPSIZE% mapfile=assets\levels\%L%.map ^
	map_w=%LMAP_W% map_h=%LMAP_H% %LOCK% tilesfile=%ZT% behsfile=assets\levels\%L%.behs ^
	defaultink=%LINK% spritesfile=%ZS% enemsfile=assets\levels\%L%.ene ^
	scr_ini=%J_scr_ini% ini_x=%J_ini_x% ini_y=%J_ini_y% max_objs=%J_max_objs% ^
	enems_life=%J_enems_life% pieces=assets\levels\%L% > assets\levels\%L%.log 2>&1
if errorlevel 1 goto buildlevel_error
if not exist assets\levels\%L%.bun goto buildlevel_error
for %%F in (assets\levels\%L%.bun) do if %%~zF==0 goto buildlevel_error
findstr /C:"unpacked map detected" assets\levels\%L%.log > nul
if errorlevel 1 goto buildlevel_ok
call :defined UNPACKED_MAP
if errorlevel 1 (
	echo ERROR: levels\%L% uses tiles 16 to 47: #define UNPACKED_MAP
	exit /b 1
)
:buildlevel_ok
set LEVEL_MUSIC=%J_music%
exit /b 0
:buildlevel_error
type assets\levels\%L%.log
echo ERROR: level %L%
exit /b 1

rem The songs of a folder (%1: mus\zx128, mus\cpc), in order, one a line
rem in %2: its songs.txt (# and empty lines don't count), or else its .mus
rem by name
:songlist
type nul > %2
if not exist %1\songs.txt goto songlist_names
for /f "usebackq eol=# tokens=1" %%S in ("%1\songs.txt") do (
	if exist %1\%%S (
		>> %2 echo %1\%%S
	) else (
		echo ERROR: %1\songs.txt: %%S is not there
	)
)
exit /b 0
:songlist_names
for %%S in (%1\*.mus) do >> %2 echo %%S
exit /b 0

rem The song's number: its place in the folder's list (%1 the folder, %2 the
rem song: its file name without .mus), in SONGN
:songnumber
set SONGN=0
if "%~2"=="" exit /b 0
call :songlist %1 assets\songs_n.txt
set SONGK=0
set SONGF=
for /f "usebackq delims=" %%S in ("assets\songs_n.txt") do call :songnumber2 %%S %2
if not defined SONGF echo ERROR: the song %2 is not in %1
del assets\songs_n.txt
exit /b 0
:songnumber2
if defined SONGF exit /b 0
if /i "%~n1"=="%~2" (
	set SONGN=%SONGK%
	set SONGF=1
)
set /a SONGK+=1
exit /b 0

rem A piece of a level, compressed: lvp_N (the same piece, the same N), in
rem PIECE. %1: the piece
:piece
set PIECE=
set PK=0
:piece_loop
if %PK% GEQ %NPIECES% goto piece_new
fc /b %1 assets\levels\p\raw_%PK%.bin > nul 2>&1
if not errorlevel 1 (
	set PIECE=lvp_%PK%
	exit /b 0
)
set /a PK+=1
goto piece_loop
:piece_new
copy /y %1 assets\levels\p\raw_%NPIECES%.bin > nul
zx0 -f %1 assets\levels\p\lvp_%NPIECES%.bin > nul || exit /b 1
set PIECE=lvp_%NPIECES%
set OWNER_%NPIECES%=%L%
set /a NPIECES+=1
exit /b 0

rem The 48K and the CPC (%1: speccy or cpc): the pieces of every level,
rem compressed, in the binary; the same piece once (a map, a tileset... that
rem two levels share). Writes assets\levelset.h.
:levelpieces
if exist assets\levels rmdir /s /q assets\levels
mkdir assets\levels
mkdir assets\levels\p
type nul > assets\levels\table.txt
set NPIECES=0
set LI=0
for %%L in (%LEVEL_NAMES%) do call :levelpiece %%L %1 || exit /b 1
set /a NPL=NPIECES - 1
> assets\levelset.h echo // The levels (build.bat, from levels/levels.txt): their pieces, compressed
for /l %%K in (0,1,%NPL%) do >> assets\levelset.h echo extern unsigned char lvp_%%K [0];
>> assets\levelset.h echo #asm
for /l %%K in (0,1,%NPL%) do (
	>> assets\levelset.h echo 	._lvp_%%K
	>> assets\levelset.h echo 		BINARY "assets/levels/p/lvp_%%K.bin"
)
>> assets\levelset.h echo #endasm
>> assets\levelset.h echo.
>> assets\levelset.h echo LEVEL levels [] = {
type assets\levels\table.txt >> assets\levelset.h
>> assets\levelset.h echo };
>> assets\levelset.h echo.
>> assets\levelset.h echo #ifndef MAX_LEVELS
>> assets\levelset.h echo 	#define MAX_LEVELS %LI%
>> assets\levelset.h echo #endif
echo     %LI% levels, %NPIECES% pieces
exit /b 0

rem What is stored once and used by more than one level: %1 what, %2 the
rem piece (lvp_N), added to STORED
:stored
set SN=%2
call set SO=%%OWNER_%SN:lvp_=%%%
if not "%SO%"=="%L%" set STORED=%STORED%, %1 as %SO%
exit /b 0

rem A level's pieces: %1 its folder, %2 speccy or cpc
:levelpiece
call :buildlevel %1 || exit /b 1
rem Its parts: map and bolts, tiles, enemies and hotspots, behaviours, sprites
call :piece assets\levels\%1_map.bin || exit /b 1
set P_MAP=%PIECE%
call :piece assets\levels\%1_enems.bin || exit /b 1
set P_ENE=%PIECE%
call :piece assets\levels\%1_behs.bin || exit /b 1
set P_BEH=%PIECE%
set MUSN=0
if "%2"=="cpc" goto levelpiece_cpc
call :piece assets\levels\%1_tiles.bin || exit /b 1
set P_TIL=%PIECE%
call :piece assets\levels\%1_sprites.bin || exit /b 1
set P_SPR=%PIECE%
goto levelpiece_line
:levelpiece_cpc
mkts_om platform=cpc cpcmode=%M% %PAL% mode=strait2x2 greyordered in=%TILES% out=assets\levels\p\raw.bin silent > nul || exit /b 1
call :piece assets\levels\p\raw.bin || exit /b 1
set P_TIL=%PIECE%
mkts_om platform=cpc cpcmode=%M% %PAL% mode=sprites in=%SPRITES% out=assets\levels\p\raw.bin mappings=assets\levels\p\map.h %PP% funcs2b silent > nul || exit /b 1
if not %LI%==0 goto levelpiece_same
copy /y assets\levels\p\map.h assets\spriteset_mappings.h > nul
for %%F in (assets\levels\p\raw.bin) do >> assets\mapsize.h echo #define CPC_SPRITES_SIZE %%~zF
goto levelpiece_spr
:levelpiece_same
fc assets\levels\p\map.h assets\spriteset_mappings.h > nul
if errorlevel 1 (
	echo ERROR: %SPRITES%: its sprites are not of the sizes of the first level's
	exit /b 1
)
:levelpiece_spr
call :piece assets\levels\p\raw.bin || exit /b 1
set P_SPR=%PIECE%
call :songnumber %MUS% "%LEVEL_MUSIC%"
set MUSN=%SONGN%
:levelpiece_line
set STORED=
call :stored map %P_MAP%
call :stored enemies %P_ENE%
call :stored behaviours %P_BEH%
call :stored tiles %P_TIL%
call :stored sprites %P_SPR%
if "%STORED%"=="" (set STORED=all its own) else set STORED=%STORED:~2%
echo     %1: %SAYS%; stored: %STORED%
set /p HEAD=<assets\levels\%1_head.txt
call :scriptof %LI%
set COMMA=,
set /a LN=LI + 1
if %LN%==%NLEVELS% set COMMA=
>> assets\levels\table.txt echo 	{ %HEAD%, 0, %P_MAP%, %P_TIL%, %P_ENE%, %P_BEH%, %P_SPR%, %MUSN%%SOFF% }%COMMA%
set /a LI+=1
exit /b 0

rem ZX128: a level's bundle, compressed, in the extra RAM: %1 its folder
:bundle
call :buildlevel %1 || exit /b 1
rem The same as another level's bundle: stored once
set BR=
set BI=0
:bundle_loop
if %BI% GEQ %K% goto bundle_new
fc /b assets\levels\%1.bun assets\levels\bun_%BI%.bun > nul 2>&1
if not errorlevel 1 (
	call set BR=%%BUNR_%BI%%%
	call set BL=%%BUNL_%BI%%%
	goto bundle_same
)
set /a BI+=1
goto bundle_loop
:bundle_new
copy /y assets\levels\%1.bun assets\levels\bun_%K%.bun > nul
zx0 -f assets\levels\%1.bun ..\bin\lv_%K%.bin > nul || exit /b 1
>> assets\list.txt echo lv_%K%.bin
set BR=LV_%K%_BIN
set BUNR_%K%=%BR%
set BUNL_%K%=%1
echo     %1: %SAYS%; stored: its own bundle
goto bundle_song
:bundle_same
rem (an empty copy, that never matches: the first one stays the one)
type nul > assets\levels\bun_%K%.bun
echo     %1: %SAYS%; stored: as %BL% ^(the same bundle^)
:bundle_song
call :songnumber ..\mus\zx128 "%LEVEL_MUSIC%"
call :scriptof %K%
set COMMA=,
set /a LN=K + 1
if %LN%==%NLEVELS% set COMMA=
>> assets\levels\table.txt echo 	{ %BR%, %SONGN%%SOFF% }%COMMA%
set /a K+=1
exit /b 0

rem A ZX fixed screen (%1: title, marco, ending), compressed, in ..\bin
:zxscreen
if not exist %GFX%\%1.png exit /b 0
png2scr %GFX%\%1.png assets\%1.scr > nul || exit /b 1
zx0 -f assets\%1.scr ..\bin\%1.bin > nul || exit /b 1
del assets\%1.scr
>> assets\list.txt echo %1.bin
exit /b 0

rem ZX128: a screen of gfx\speccy\screens (%1), for the extra RAM
:extrascreen
png2scr %1 assets\%~n1.scr > nul || exit /b 1
zx0 -f assets\%~n1.scr ..\bin\%~n1.bin > nul || exit /b 1
del assets\%~n1.scr
>> assets\list.txt echo %~n1.bin
exit /b 0

rem ZX128: a charset of gfx\speccy\charsets (%1): all its 8x8 characters
rem (256 pixels wide), bitmaps only
:charset
mk1_chr2bin %1 assets\%~n1.chr all noattrs > nul || exit /b 1
zx0 -f assets\%~n1.chr ..\bin\%~n1.bin > nul || exit /b 1
del assets\%~n1.chr
>> assets\list.txt echo %~n1.bin
exit /b 0

rem ZX128: a song (%1) for RAM 1
:zx128song
zx0 -f %1 assets\wyz\song_%K%.bin > nul || exit /b 1
>> assets\wyz\songs.asm echo SONG_%K%:
>> assets\wyz\songs.asm echo 	INCBIN "song_%K%.bin"
if "%TABLE%"=="" (set TABLE=SONG_%K%) else (set TABLE=%TABLE%, SONG_%K%)
if %~z1 GTR %BIGGEST% set BIGGEST=%~z1
set /a K+=1
exit /b 0

rem ZX128: the WYZ player has %1 at %2
:wyzsymbol
findstr /R /C:"^%1[ 	]*EQU %2" assets\wyz\symbols.txt > nul
if errorlevel 1 (
	echo ERROR: the WYZ player moved: %1 is not %2
	exit /b 1
)
exit /b 0

rem ZX128: %1 (in the map) has to be below 0xC000
:below48k
set ADDR=
for /f "tokens=3" %%A in ('findstr /B /I /R /C:"%1[ 	]" ..\bin\%GAME%.map') do if not defined ADDR set ADDR=%%A
if "%ADDR%"=="" exit /b 0
rem (the map: NAME = ADDR, ...: the third word, without the comma)
set ADDR=%ADDR:,=%
set /a AV=0x%ADDR%
if %AV% GEQ 49024 (
	echo ERROR: %1 is at %ADDR%: the code that pages the extra RAM has to be below 0xC000
	exit /b 1
)
exit /b 0

rem ZX128: the loader loads RAM page %1 (if there is one)
:loaderpage
if not exist ..\bin\ram%1.bin exit /b 0
for %%F in (..\bin\ram%1.bin) do set RSIZE=%%~zF
>> assets\loader.asm echo 	ld  a, $1%1
>> assets\loader.asm echo 	ld  bc, $7ffd
>> assets\loader.asm echo 	out (c), a
>> assets\loader.asm echo 	scf
>> assets\loader.asm echo 	ld  a, $ff
>> assets\loader.asm echo 	ld  ix, $c000
>> assets\loader.asm echo 	ld  de, %RSIZE%
>> assets\loader.asm echo 	call $0556
>> assets\loader.asm echo 	di
>> assets\loader.asm echo.
set BLOCKS=%BLOCKS% -d ..\bin\ram%1.bin
exit /b 0

rem CPC: a fixed screen (%1: title, marco, ending), compressed, in ..\bin
:cpcscreen
if exist %GFX%\%1.png goto cpcscreen_make
if not "%1"=="marco" exit /b 0
call :defined DIRECT_TO_PLAY
if not errorlevel 1 exit /b 0
echo ERROR: gfx\cpc\marco.png is missing (or #define DIRECT_TO_PLAY)
exit /b 1
:cpcscreen_make
mkts_om platform=cpc cpcmode=%M% %PAL% mode=superbuffer in=%GFX%\%1.png out=assets\%1.scr.bin silent > nul || exit /b 1
zx0 -f assets\%1.scr.bin ..\bin\%1.bin > nul || exit /b 1
del assets\%1.scr.bin
exit /b 0

rem CPC: a song (%1), compressed, in assets\songs.h
:cpcsong
zx0 -f %1 assets\song_%K%.mus.bin > nul || exit /b 1
set /a SB=36864 - %~z1
if %SB% LSS %SONG_BUFFER% set SONG_BUFFER=%SB%
>> assets\songs.h echo 	._song_%K%_mus_bin
>> assets\songs.h echo 		BINARY "assets/song_%K%.mus.bin"
if "%TABLE%"=="" (set TABLE=_song_%K%_mus_bin) else (set TABLE=%TABLE%, _song_%K%_mus_bin)
set /a K+=1
exit /b 0

rem A tile's behaviour (%1), one more in BEHS (48 at most)
:beh
if %NB% GEQ 48 exit /b 0
if %NB%==0 (set BEHS=%1) else (set BEHS=%BEHS%,%1)
set /a NB+=1
exit /b 0

rem Looks for env\z88dk in %1 and its parents
:findhome
set "D=%~f1"
:findhome_loop
if exist "%D%\env\z88dk" (
	set "CHURRERA_HOME=%D%"
	goto :eof
)
for %%P in ("%D%\..") do set "P=%%~fP"
if "%P%"=="%D%" goto :eof
set "D=%P%"
goto findhome_loop
