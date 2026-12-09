#!/bin/bash
# build.sh - Builds the game (Linux). MTE MK1 v5 (La Churrera)
# Copyleft 2010-2014, 2020-2023, 2026 The Mojon Twins
#
#   ./build.sh [game name] [zx|zx128|cpc]
#
# Finds the Churrera tools (z88dk 1.10, splib2_mk2, cpcrslib_mk1v5 and the
# converters) in $CHURRERA_HOME, or in the folder written in
# ../.churrera_home, or in a parent folder that has env/z88dk.
#
#   ZX Spectrum 48K (zx, the default): bin/game.tap and bin/game.bin,
#     from gfx/speccy/*.png (or gfx/*.png) (TS2BIN_INK: the ink for the
#     tiles with one colour, 7 if not set).
#   ZX Spectrum 128K (zx128): bin/game.tap, with MODE_128K. Besides the
#     48K's: the title, frame and ending screens, gfx/speccy/screens/*.png
#     (more screens), gfx/speccy/charsets/*.png (charsets) and, in a
#     game with levels (levels/levels.txt), each level's bundle go to the
#     extra RAM (The Librarian: assets/librarian.h, NAME_BIN for
#     NAME.png); the scripts to RAM page SCRIPT_PAGE; the WYZ player and the
#     songs of mus/zx128 (*.mus, in order, with instrumentos.asm and
#     efectos.asm) to RAM 1.
#   Amstrad CPC (cpc): bin/game.sna (a snapshot, to try it), bin/game.cdt
#     (the tape) and bin/game.bin, from gfx/cpc/*.png and the WYZ songs in
#     mus/cpc (CPC_GFX_MODE in my/config.h: 0 or 1).
#
# All: map/mapa.apor (Aportador: map, enemies, hotspots, behaviours; or an
# MK1 project's map/mapa.MAP and enems/enems.ene, with MAP_W, MAP_H and
# behs [] in my/config.h), script/script.spt (with ACTIVATE_SCRIPTING),
# config in dev/my/config.h. A game with levels: levels/levels.txt (the
# folders, in order) and levels/NAME/ (map.apor, work.png, sprites.png,
# cpc/work.png, cpc/sprites.png, level.json) instead of map/ and the
# tiles and sprites in gfx/.

set -e
cd "$(dirname "$0")"
GAME="${1:-game}"
MACHINE="${2:-speccy}"
case $MACHINE in
	speccy|zx|zx48) MACHINE=speccy ;;
	zx128|cpc) ;;
	*) echo "ERROR: $MACHINE: the platforms are zx, zx128 and cpc"; exit 1 ;;
esac

# --- The tools ---------------------------------------------------------------

if [ -z "$CHURRERA_HOME" ] && [ -f ../.churrera_home ]; then
	CHURRERA_HOME="$(head -n 1 ../.churrera_home | tr -d '\r')"
fi
if [ -z "$CHURRERA_HOME" ]; then
	d="$(pwd)"
	while [ "$d" != "/" ]; do
		if [ -d "$d/env/z88dk" ]; then CHURRERA_HOME="$d"; break; fi
		d="$(dirname "$d")"
	done
fi
if [ -z "$CHURRERA_HOME" ] || [ ! -d "$CHURRERA_HOME/env/z88dk" ]; then
	echo "ERROR: can't find the Churrera tools. Set CHURRERA_HOME to the Churrera folder."
	exit 1
fi
Z88="$CHURRERA_HOME/env/z88dk"
BIN="$CHURRERA_HOME/env/bin/linux"
export PATH="$Z88/bin:$BIN:$PATH"
export Z80_OZFILES="$Z88/lib/"

CONFIG=my/config.h
defined () { grep -q -E "^\s*#define\s+$1\b" $CONFIG; }
value () { grep -E "^\s*#define\s+$1\b" $CONFIG | head -1 | awk '{print $3}'; }

# The locks are tile 15; 99, no locks (no keys, or a map whose tile 15 is a normal tile)
LOCK_TILE=15
defined DEACTIVATE_KEYS && LOCK_TILE=99
defined NO_LOCKS && LOCK_TILE=99

mkdir -p assets ../bin

# zcc 1.10 reads its paths from zx.cfg (cpc.cfg), and they have to be
# absolute: they are written here, for this build, with the real place of
# z88dk.
export ZCCCFG="$(pwd)/assets/"
zcccfg () { # $1: crt0, $2: math library, $3: options
	cat << EOF
Z80EXE		z80asm
CPP		zcpp
LINKER		z80asm
COMPILER	sccz80
COPTEXE		copt
COPYCMD		cp
APPMAKER	appmake
Z88MATHFLG	-D__NATIVE_MATH__
STYLECPP	2
INCPATH		-I$Z88/include
ASMOPTS		-Mo -I$Z88/lib
COPTRULES1	$Z88/lib/z80rules.1
COPTRULES2	$Z88/lib/z80rules.2
COPTRULES3	$Z88/lib/z80rules.0
CRT0		$Z88/lib/$1
LINKOPTS	-a -m -Mo -L$Z88/lib/clibs -I$Z88/lib
Z88MATHLIB	$2
STARTUPLIB	z80_crt0
GENMATHLIB	gen_math
OPTIONS		$3
EOF
}
zcccfg spec_crt0 mzx "-v -O2 -I. -lzx_clib -DZ80 -DSMALL_C -DSPECTRUM -D__SPECTRUM__ -M -DSCCZ80 -Cz+zx" > assets/zx.cfg
zcccfg cpc_crt0 cpc_math "-v -O2 -I. -DZ80 -DSMALL_C -DCPC -D__CPC__ -M -DSCCZ80 -Cz+cpc" > assets/cpc.cfg

if ! defined USE_ZX0; then
	echo "ERROR: the Churrera compresses with ZX0: #define USE_ZX0 in my/config.h"
	exit 1
fi

# A level's files: its own, or those of the level its level.json names
# ("apor": map.apor, "tiles": work.png and cpc/work.png, "sprites":
# sprites.png and cpc/sprites.png). One step: the level named has its own.
level_from () { # $1: the level, $2: the key (apor, tiles, sprites); echoes the level
	local j f
	j=$(tr -d '\r\n' < ../levels/$1/level.json 2>/dev/null)
	f=$(echo "$j" | grep -o "\"$2\"[[:space:]]*:[[:space:]]*\"[^\"]*\"" | sed 's/.*:[[:space:]]*//; s/"//g')
	[ -n "$f" ] || { echo $1; return; }
	[ -d ../levels/$f ] || { echo "ERROR: levels/$1/level.json: \"$2\": \"$f\": there is no levels/$f" >&2; echo $1; return 1; }
	j=$(tr -d '\r\n' < ../levels/$f/level.json 2>/dev/null)
	if echo "$j" | grep -q "\"$2\"[[:space:]]*:"; then
		echo "ERROR: levels/$1/level.json: \"$2\": \"$f\", which takes it from another: name that one" >&2; echo $1; return 1
	fi
	echo $f
}
level_file () { # $1: the level, $2: the key, $3: the file (map.apor, work.png, cpc/work.png...)
	local f
	f=$(level_from $1 $2) || exit 1
	[ -f ../levels/$f/$3 ] || { echo "ERROR: levels/$f/$3 is missing" >&2; exit 1; }
	echo ../levels/$f/$3
}

# --- The levels, or the map ----------------------------------------------------

# A game with levels has levels/levels.txt: their folders, in order (one a
# line). Each folder: level.json (where the player starts, objects, enemies'
# life, the ink for the tiles with one colour, the song), map.apor (the map,
# the enemies, the hotspots and the behaviours), work.png and sprites.png
# (ZX), cpc/work.png and cpc/sprites.png (CPC). That is COMPRESSED_LEVELS.
LEVELS=
OPT_LEVELS=
if [ -f ../levels/levels.txt ]; then
	LEVELS=1
	defined COMPRESSED_LEVELS || OPT_LEVELS=-DCOMPRESSED_LEVELS
	LEVEL_NAMES=$(tr -d '\r' < ../levels/levels.txt | grep -v -E '^\s*(#|$)')
	if [ -z "$LEVEL_NAMES" ]; then echo "ERROR: levels/levels.txt lists no levels"; exit 1; fi
	# With levels, the engine uses MAP_W and MAP_H for two things: MAP_W *
	# MAP_H, the buffers (as big as the biggest level), and MAP_W > 1 / MAP_H
	# > 1, whether the player can go left and right / up and down (some
	# level is wider / taller than a screen). So: the screens of the biggest
	# level, split so that each is more than 1 if some level goes that way.
	SCREENS=1; WIDE=; TALL=
	for l in $LEVEL_NAMES; do
		APOR=$(level_file $l apor map.apor) || exit 1
		eval "$(apor2mk1 $APOR --info | grep -E '^MAP_[WH]=' | sed 's/^/L/')"
		[ $((LMAP_W * LMAP_H)) -gt $SCREENS ] && SCREENS=$((LMAP_W * LMAP_H))
		[ $LMAP_W -gt 1 ] && WIDE=1
		[ $LMAP_H -gt 1 ] && TALL=1
	done
	if [ -n "$WIDE" ] && [ -n "$TALL" ]; then
		MAP_W=$(( (SCREENS + 1) / 2 )); MAP_H=2
	elif [ -n "$TALL" ]; then
		MAP_W=1; MAP_H=$SCREENS
	else
		MAP_W=$SCREENS; MAP_H=1
	fi
	if defined MAP_W; then
		CW=$(value MAP_W); CH=$(value MAP_H)
		if [ $((CW * CH)) -lt $SCREENS ]; then echo "ERROR: MAP_W * MAP_H in my/config.h is smaller than the biggest level ($SCREENS screens)"; exit 1; fi
		MAP_W=$CW; MAP_H=$CH
	fi
elif defined COMPRESSED_LEVELS; then
	echo "ERROR: COMPRESSED_LEVELS, but there is no levels/levels.txt"; exit 1
elif [ -f ../map/mapa.apor ]; then
	eval "$(apor2mk1 ../map/mapa.apor --info | grep -E '^MAP_[WH]=')"
else
	MAP_W=$(value MAP_W); MAP_H=$(value MAP_H)
fi
{
	echo "// The map's size (build.sh, from the map)"
	echo "#ifndef MAP_W"
	echo "	#define MAP_W $MAP_W"
	echo "	#define MAP_H $MAP_H"
	echo "#endif"
} > assets/mapsize.h

# --- The script --------------------------------------------------------------

if defined ACTIVATE_SCRIPTING; then
	echo "### Script"
	if [ ! -f ../script/script.spt ]; then
		echo "ERROR: ACTIVATE_SCRIPTING, but there is no script/script.spt"; exit 1
	fi
	ROOMS=$(( MAP_W * MAP_H ))
	rm -rf assets/msc && mkdir assets/msc
	cp ../script/script.spt assets/msc/script.spt
	# msc4 v=5.X: msc3_mk1's language, the interpreter in assembly (msc.h)
	RAMPAGE=; [ $MACHINE = zx128 ] && RAMPAGE=rampage=1
	if ! ( cd assets/msc && msc4 in=script.spt v=5.X rooms=$ROOMS $RAMPAGE > msc.log 2>&1 ) || grep -q ERROR assets/msc/msc.log; then
		cat assets/msc/msc.log; echo "ERROR: the script has errors"; exit 1
	fi
	cp assets/msc/msc.h assets/msc/msc-config.h my/
	cp assets/msc/scripts.bin .
	rm -rf assets/msc
	# Where each level's scripts start (script.spt: one END_OF_LEVEL each)
	SCRIPT_OFFS=($(grep -E '^#define [A-Za-z0-9_]+ 0x' my/msc-config.h | awk '{print $3}'))
	if [ -n "$LEVELS" ] && [ ${#SCRIPT_OFFS[@]} -lt $(echo $LEVEL_NAMES | wc -w) ]; then
		echo "ERROR: script/script.spt has the scripts of ${#SCRIPT_OFFS[@]} levels, levels/levels.txt has $(echo $LEVEL_NAMES | wc -w) (END_OF_LEVEL ends each level)"; exit 1
	fi
fi

# The level's script offset, for the levels' table (with ACTIVATE_SCRIPTING)
script_of () { # $1: the level's number
	defined ACTIVATE_SCRIPTING && echo ", ${SCRIPT_OFFS[$1]}"
	return 0
}

# --- The data ----------------------------------------------------------------

# The level's data: levels/NAME into assets/levels/NAME.bun (a level bundle,
# uncompressed; NAME.log says where each part starts)
build_level () { # $1: the level's folder name
	local l=$1 d=../levels/$1 j
	j=$(tr -d '\r\n' < $d/level.json 2>/dev/null)
	lv () { echo "$j" | grep -o "\"$1\"[[:space:]]*:[[:space:]]*[^,}]*" | sed 's/.*:[[:space:]]*//; s/"//g; s/[[:space:]]*$//'; }
	local APOR
	APOR=$(level_file $l apor map.apor) || exit 1
	if [ $MACHINE = cpc ]; then
		TILES=$(level_file $l tiles cpc/work.png) || exit 1
		SPRITES=$(level_file $l sprites cpc/sprites.png) || exit 1
	fi
	# (the Spectrum's, for buildlevels: on the CPC, those there are)
	local ZT=$d/work.png ZS=$d/sprites.png
	[ -f ../levels/$(level_from $l tiles)/work.png ] && ZT=../levels/$(level_from $l tiles)/work.png
	[ -f ../levels/$(level_from $l sprites)/sprites.png ] && ZS=../levels/$(level_from $l sprites)/sprites.png
	if [ $MACHINE != cpc ]; then
		ZT=$(level_file $l tiles work.png) || exit 1
		ZS=$(level_file $l sprites sprites.png) || exit 1
	fi
	apor2mk1 $APOR --info > assets/levels/$l.info
	eval "$(grep -E '^MAP_[WH]=' assets/levels/$l.info | sed 's/^/L/')"
	apor2mk1 $APOR --map assets/levels/$l.map --ene assets/levels/$l.ene --behs assets/levels/$l.behs
	if [ $(( ($(wc -c < assets/levels/$l.ene) - 261 - LMAP_W * LMAP_H * 3 * 8) / (LMAP_W * LMAP_H) )) != 3 ]; then
		echo "ERROR: ${APOR#../}: the hotspots have to be of 3 bytes (Aportador: the map's properties)"; exit 1
	fi
	# What it takes from other levels (level.json), and whose map it uses
	# (map_from in its map.apor): said, so it is never a surprise
	local SAYS= MF
	[ "$(level_from $l apor)" != $l ] && SAYS="$SAYS, map and enemies of $(level_from $l apor)"
	MF=$(tr -d '\r\n' < $APOR | grep -o '"map_from"[[:space:]]*:[[:space:]]*"[^"]*"' | sed 's/.*:[[:space:]]*//; s/"//g')
	MF=${MF%/map.apor}; MF=${MF#../}
	[ -n "$MF" ] && SAYS="$SAYS, the map of $MF"
	[ "$(level_from $l tiles)" != $l ] && SAYS="$SAYS, tiles of $(level_from $l tiles)"
	[ "$(level_from $l sprites)" != $l ] && SAYS="$SAYS, sprites of $(level_from $l sprites)"
	LEVEL_SAYS=${SAYS#, }
	local LOCK=lock=15
	[ $LOCK_TILE = 99 ] && LOCK=
	local INK=$(lv ink); INK=${INK:-${TS2BIN_INK:-7}}
	if ! mk1_buildlevels assets/levels/$l.bun mapsize=$((MAP_W * MAP_H)) mapfile=assets/levels/$l.map \
		map_w=$LMAP_W map_h=$LMAP_H $LOCK tilesfile=$ZT behsfile=assets/levels/$l.behs \
		defaultink=$INK spritesfile=$ZS enemsfile=assets/levels/$l.ene \
		scr_ini=$(lv scr_ini) ini_x=$(lv ini_x) ini_y=$(lv ini_y) max_objs=$(lv max_objs) \
		enems_life=$(lv enems_life) pieces=assets/levels/$l > assets/levels/$l.log 2>&1 || [ ! -s assets/levels/$l.bun ]; then
		cat assets/levels/$l.log; echo "ERROR: level $l"; exit 1
	fi
	if grep -q 'unpacked map detected' assets/levels/$l.log; then
		defined UNPACKED_MAP || { echo "ERROR: levels/$l uses tiles 16 to 47: #define UNPACKED_MAP"; exit 1; }
	fi
	LEVEL_MUSIC=$(lv music)
}

# The songs of a folder (mus/zx128, mus/cpc), in order: its songs.txt (a
# file a line; # and empty lines don't count), or else its .mus by name
song_list () { # $1: the folder
	local f
	if [ -f $1/songs.txt ]; then
		tr -d '\r' < $1/songs.txt | grep -v -E '^\s*(#|$)' | while read -r f; do
			[ -f "$1/$f" ] || { echo "ERROR: ${1#../}/songs.txt: $f is not there" >&2; continue; }
			echo "$1/$f"
		done
	else
		for f in $1/*.mus; do [ -f "$f" ] && echo "$f"; done
	fi
}

# The song's number: its place in the platform's folder (mus/zx128, mus/cpc)
song_number () { # $1: the folder, $2: the song (its file name without .mus)
	local k=0 m
	[ -n "$2" ] || { echo 0; return; }
	for m in $(song_list $1); do
		[ "$(basename "$m" .mus)" = "$2" ] && { echo $k; return; }
		k=$((k + 1))
	done
	echo "ERROR: the song $2 is not in ${1#../}" >&2; echo 0
}

# The 48K and the CPC: the pieces of every level, compressed, in the binary;
# the same piece once (a map, a tileset... that two levels share). Writes
# assets/levelset.h.
level_pieces () { # $1: speccy or cpc
	local i=0 l
	declare -A OWNER			# piece -> the first level that has it
	rm -rf assets/levels/p && mkdir -p assets/levels/p
	: > assets/levels/table.txt
	for l in $LEVEL_NAMES; do
		build_level $l
		# Its parts (mk1_buildlevels pieces=): map and bolts, tiles, enemies
		# and hotspots, behaviours, sprites
		local P_MAP=$(piece_of assets/levels/${l}_map.bin)
		local P_ENE=$(piece_of assets/levels/${l}_enems.bin)
		local P_BEH=$(piece_of assets/levels/${l}_behs.bin)
		local P_TIL P_SPR
		if [ $1 = speccy ]; then
			P_TIL=$(piece_of assets/levels/${l}_tiles.bin)
			P_SPR=$(piece_of assets/levels/${l}_sprites.bin)
		else
			mkts_om platform=cpc cpcmode=$M $PAL mode=strait2x2 greyordered in=$TILES out=assets/levels/p/raw.bin silent > /dev/null
			P_TIL=$(piece_of assets/levels/p/raw.bin)
			mkts_om platform=cpc cpcmode=$M $PAL mode=sprites in=$SPRITES out=assets/levels/p/raw.bin mappings=assets/levels/p/map.h $PP funcs2b silent > /dev/null
			if [ $i = 0 ]; then
				cp assets/levels/p/map.h assets/spriteset_mappings.h
				echo "#define CPC_SPRITES_SIZE $(wc -c < assets/levels/p/raw.bin)" >> assets/mapsize.h
			elif ! cmp -s assets/levels/p/map.h assets/spriteset_mappings.h; then
				echo "ERROR: ${SPRITES#../}: its sprites are not of the sizes of the first level's"; exit 1
			fi
			P_SPR=$(piece_of assets/levels/p/raw.bin)
		fi
		# What is stored once and used by more than one level: said
		local k p w STORED=
		for k in map:$P_MAP enemies:$P_ENE behaviours:$P_BEH tiles:$P_TIL sprites:$P_SPR; do
			p=${k#*:}; w=${k%%:*}
			if [ -n "${OWNER[$p]}" ]; then STORED="$STORED, $w as ${OWNER[$p]}"; else OWNER[$p]=$l; fi
		done
		STORED=${STORED#, }
		echo "    $l: ${LEVEL_SAYS:-its own files}; stored: ${STORED:-all its own}"
		local MUS=0
		[ $1 = cpc ] && MUS=$(song_number $MUS_DIR "$LEVEL_MUSIC")
		echo "	{ $(tr -d '\r\n' < assets/levels/${l}_head.txt), 0, $P_MAP, $P_TIL, $P_ENE, $P_BEH, $P_SPR, $MUS$(script_of $i) }" >> assets/levels/table.txt
		i=$((i + 1))
	done
	{
		echo "// The levels (build.sh, from levels/levels.txt): their pieces, compressed"
		for f in assets/levels/p/lvp_*.bin; do
			n=$(basename $f .bin)
			echo "extern unsigned char $n [0];"
		done
		echo "#asm"
		for f in assets/levels/p/lvp_*.bin; do
			n=$(basename $f .bin)
			printf '\t._%s\n\t\tBINARY "%s"\n' $n $f
		done
		echo "#endasm"
		echo
		echo "LEVEL levels [] = {"
		sed '$!s/$/,/' assets/levels/table.txt
		echo "};"
		echo
		echo "#ifndef MAX_LEVELS"
		echo "	#define MAX_LEVELS $i"
		echo "#endif"
	} > assets/levelset.h
	echo "    $i levels, $(ls assets/levels/p/lvp_*.bin | wc -l) pieces, $(cat assets/levels/p/lvp_*.bin | wc -c) bytes"
}

# A piece, compressed: lvp_<its checksum> (the same piece, the same name)
piece_of () {
	local h=$(md5sum < $1 | head -c 10)
	[ -f assets/levels/p/lvp_$h.bin ] || zx0 -f $1 assets/levels/p/lvp_$h.bin > /dev/null
	echo lvp_$h
}

if [ -z "$LEVELS" ]; then
	echo "### Map, enemies and hotspots"
	PACKED=packed
	defined UNPACKED_MAP && PACKED=
	if [ -f ../map/mapa.apor ]; then
		# The map, the enemies and hotspots, and the behaviours of the tiles
		apor2mk1 ../map/mapa.apor --map assets/mapa.map --ene assets/enems.ene --behs assets/behs.txt
		MAPF=assets/mapa.map; ENEF=assets/enems.ene
		{
			echo "// The behaviours of the tiles (build.sh, from map/mapa.apor)"
			echo "unsigned char behs [] = {"
			tr ',' '\n' < assets/behs.txt | head -48 | paste -sd, - | sed 's/^/\t/'
			echo "};"
		} > assets/behs.h
	else
		MAPF=../map/mapa.MAP; ENEF=../enems/enems.ene
		echo "// (the behaviours are in my/config.h)" > assets/behs.h
	fi
	mk1_mapcnv $MAPF assets/mapa.h $MAP_W $MAP_H 15 10 $LOCK_TILE $PACKED > assets/mapcnv.log || exit 1
	grep -i 'warning' assets/mapcnv.log || true
	# Hotspots of 2 or 3 bytes: what is left after the enemies
	TWOB=
	[ $(( ($(wc -c < $ENEF) - 261 - MAP_W * MAP_H * 3 * 8) / (MAP_W * MAP_H) )) = 2 ] && TWOB=2bytes
	mk1_ene2h $ENEF assets/enems.h $TWOB > /dev/null
	rm -f assets/mapa.map assets/enems.ene assets/behs.txt
fi

if [ $MACHINE != cpc ]; then
	GFX=../gfx/speccy
	[ -d $GFX ] || GFX=../gfx
	INK=${TS2BIN_INK:-7}
	OPT=
	[ $MACHINE = zx128 ] && OPT=-DMODE_128K

	echo "### Tileset and sprites"
	if [ -n "$LEVELS" ]; then
		# The tiles and the sprites come in each level
		ts2bin $GFX/font.png notiles font.bin $INK > /dev/null
	else
		ts2bin $GFX/font.png $GFX/work.png tileset.bin $INK > /dev/null
		mk1_sprcnv $GFX/sprites.png assets/sprites.h > /dev/null
	fi
	mk1_sprcnvbin $GFX/sprites_extra.png sprites_extra.bin 1 > /dev/null
	mk1_sprcnvbin8 $GFX/sprites_bullet.png sprites_bullet.bin 1 > /dev/null

	echo "### Screens"
	LIST=
	for s in title marco ending; do
		if [ -f $GFX/$s.png ]; then
			png2scr $GFX/$s.png assets/$s.scr > /dev/null
			zx0 -f assets/$s.scr ../bin/$s.bin > /dev/null
			rm -f assets/$s.scr
			LIST="$LIST $s.bin"
		fi
	done
	png2scr $GFX/loading.png assets/loading.scr > /dev/null

	if [ $MACHINE = zx128 ]; then
		echo "### The extra RAM"
		for f in $GFX/screens/*.png; do
			[ -f "$f" ] || continue
			n=$(basename "$f" .png)
			png2scr "$f" assets/$n.scr > /dev/null
			zx0 -f assets/$n.scr ../bin/$n.bin > /dev/null
			rm -f assets/$n.scr
			LIST="$LIST $n.bin"
		done
		for f in $GFX/charsets/*.png; do
			[ -f "$f" ] || continue
			n=$(basename "$f" .png)
			# All the 8x8 characters of the picture (256 pixels wide), bitmaps only
			mk1_chr2bin "$f" assets/$n.chr all noattrs > /dev/null
			zx0 -f assets/$n.chr ../bin/$n.bin > /dev/null
			rm -f assets/$n.chr
			LIST="$LIST $n.bin"
		done
		if [ -n "$LEVELS" ]; then
			# Each level, a bundle (the order: levels/levels.txt)
			echo "### Levels"
			rm -rf assets/levels && mkdir -p assets/levels
			k=0; : > assets/levels/table.txt
			declare -A BUNDLE			# a bundle's md5 -> its LV_n and level
			rm -f ../bin/lv_*.bin
			for l in $LEVEL_NAMES; do
				build_level $l
				h=$(md5sum < assets/levels/$l.bun | head -c 10)
				if [ -n "${BUNDLE[$h]}" ]; then
					# The same as another level's: stored once
					R=${BUNDLE[$h]%% *}
					echo "    $l: ${LEVEL_SAYS:-its own files}; stored: as ${BUNDLE[$h]#* } (the same bundle)"
				else
					zx0 -f assets/levels/$l.bun ../bin/lv_$k.bin > /dev/null
					LIST="$LIST lv_$k.bin"
					R=LV_${k}_BIN
					BUNDLE[$h]="$R $l"
					echo "    $l: ${LEVEL_SAYS:-its own files}; stored: its own bundle"
				fi
				echo "	{ $R, $(song_number ../mus/zx128 "$LEVEL_MUSIC")$(script_of $k) }" >> assets/levels/table.txt
				k=$((k + 1))
			done
			{
				echo "// The levels (build.sh, from levels/levels.txt): bundles in the extra RAM"
				echo "LEVEL levels [] = {"
				sed '$!s/$/,/' assets/levels/table.txt
				echo "};"
				echo
				echo "#ifndef MAX_LEVELS"
				echo "	#define MAX_LEVELS $k"
				echo "#endif"
			} > assets/levelset.h
		fi

		# The scripts, first in their RAM page
		rm -f ../bin/preload?.bin
		if defined ACTIVATE_SCRIPTING; then
			cp scripts.bin ../bin/preload$(value SCRIPT_PAGE).bin
		fi

		rm -f ../bin/ram?.bin
		: > assets/list.txt
		for f in $LIST; do echo $f >> assets/list.txt; done
		if ! mk1_librarian list=assets/list.txt index=assets/librarian.h bins_prefix=../bin/ rams_prefix=../bin/ > assets/librarian.log 2>&1; then
			cat assets/librarian.log; echo "ERROR: the extra RAM is full"; exit 1
		fi
		rm -f ../bin/preload?.bin

		echo "### Music (RAM 1)"
		MUS=../mus/zx128
		rm -rf assets/wyz && mkdir assets/wyz
		cp speccy/wyz/WYZproPlay47aZXc.ASM $MUS/instrumentos.asm $MUS/efectos.asm assets/wyz/
		: > assets/wyz/songs.asm
		k=0; TABLE=; BIGGEST=0
		for m in $(song_list $MUS); do
			zx0 -f "$m" assets/wyz/song_$k.bin > /dev/null
			printf 'SONG_%d:\n\tINCBIN "song_%d.bin"\n' $k $k >> assets/wyz/songs.asm
			TABLE="$TABLE${TABLE:+, }SONG_$k"
			sz=$(wc -c < "$m"); [ $sz -gt $BIGGEST ] && BIGGEST=$sz
			k=$((k + 1))
		done
		if [ $k = 0 ]; then echo "ERROR: there are no songs in mus/zx128"; exit 1; fi
		printf '\nTABLA_SONG:\tDW\t%s\n' "$TABLE" >> assets/wyz/songs.asm
		( cd assets/wyz && pasmo WYZproPlay47aZXc.ASM ../../../bin/ram1.bin symbols.txt > /dev/null 2>&1 )
		# The engine calls the player at these addresses (speccy/sound/wyzplayer.h)
		for a in "INICIO 0C000H" "INIT_BUFFERS 0C018H" "CARGA_CANCION 0C087H" "PLAYER_OFF 0C062H" "INICIA_EFECTO 0C47EH"; do
			if ! grep -q -E "^${a% *}\s+EQU ${a#* }" assets/wyz/symbols.txt; then
				echo "ERROR: the WYZ player moved: ${a% *} is not ${a#* }"; exit 1
			fi
		done
		# Each song is unpacked after the player: the biggest has to fit
		R1=$(wc -c < ../bin/ram1.bin)
		if [ $((R1 + BIGGEST)) -gt 16384 ]; then
			echo "ERROR: RAM 1: the player and the songs ($R1 bytes) and the biggest song unpacked ($BIGGEST) take more than 16384 bytes"; exit 1
		fi
		rm -rf assets/wyz
	fi

	if [ -n "$LEVELS" ] && [ $MACHINE = speccy ]; then
		echo "### Levels"
		rm -rf assets/levels && mkdir -p assets/levels
		level_pieces speccy
	fi

	echo "### Compiling"
	rm -f ../bin/$GAME.bin zcc_opt.def
	zcc +zx -vn -m mk1.c -O3 $OPT $OPT_LEVELS -o ../bin/$GAME.bin -lsplib2_mk2 -zorg=24000
	printsize ../bin/$GAME.bin 2> /dev/null || ls -l ../bin/$GAME.bin

	echo "### Tape"
	if [ $MACHINE = speccy ]; then
		mktap -o ../bin/$GAME.tap -n "$GAME" -c ../bin/$GAME.bin -a 24000 -s assets/loading.scr > /dev/null
	else
		SIZE=$(wc -c < ../bin/$GAME.bin)
		END=$((24000 + SIZE))
		# Up to the interrupt vectors (0xF000)
		if [ $END -gt 61440 ]; then
			echo "ERROR: the game is too big: it ends at $END, over the interrupt table (61440)"; exit 1
		fi
		# The code that pages RAM in at 0xC000 can't be up there
		for f in SETRAMBANK _ISR _WYZ_INIT _WYZ_PLAY_SOUND _WYZ_PLAY_MUSIC _WYZ_STOP_SOUND _GET_RESOURCE MSC_READ_BYTE; do
			a=$(grep -i "^$f\s" ../bin/$GAME.map | head -1 | sed 's/.*= \([0-9A-Fa-f]*\),.*/\1/')
			[ -n "$a" ] || continue
			if [ $((0x$a)) -ge $((0xC000 - 128)) ]; then
				echo "ERROR: $f is at $a: the code that pages the extra RAM has to be below 0xC000"; exit 1
			fi
		done

		# The loader (it is a BASIC program, with OVER USR 7 in it) loads
		# the screen, each RAM page and the game
		{
			printf '\torg $5ccb\n\tld  sp, 23999\n\tdi\n\tdb $de, $c0, $37, $0e, $8f, $39, $96 ; OVER USR 7 ($5ccb)\n\n'
			printf '\tcall blackout\n\n\tscf\n\tld  a, $ff\n\tld  ix, $4000\n\tld  de, 6912\n\tcall $0556\n\tdi\n\n'
			BLOCKS="-d assets/loading.scr"
			for n in 1 3 4 6 7; do
				[ -f ../bin/ram$n.bin ] || continue
				printf '\tld  a, $1%d\n\tld  bc, $7ffd\n\tout (c), a\n\tscf\n\tld  a, $ff\n\tld  ix, $c000\n\tld  de, %d\n\tcall $0556\n\tdi\n\n' $n $(wc -c < ../bin/ram$n.bin)
				BLOCKS="$BLOCKS -d ../bin/ram$n.bin"
			done
			printf '\tld  a, $10\n\tld  bc, $7ffd\n\tout (c), a\n\tscf\n\tld  a, $ff\n\tld  ix, 24000\n\tld  de, %d\n\tcall $0556\n\tdi\n\tjp  24000\n\n' $SIZE
			printf 'blackout:\n\tld  bc, 767\n\tld  hl, $5800\n\tld  de, $5801\n\tld  (hl), l\n\tldir\n\tret\n'
			echo "$BLOCKS" > assets/blocks.txt
		} > assets/loader.asm
		pasmo assets/loader.asm assets/loader.bin > /dev/null
		mktap -o ../bin/$GAME.tap -n "$GAME" -b assets/loader.bin $(cat assets/blocks.txt) -d ../bin/$GAME.bin > /dev/null
	fi
	rm -f tileset.bin font.bin sprites_extra.bin sprites_bullet.bin zcc_opt.def assets/loading.scr assets/zx.cfg assets/cpc.cfg
	echo "Done: bin/$GAME.tap"
	exit 0
fi

# --- The CPC -----------------------------------------------------------------

GFX=../gfx/cpc
MUS=../mus/cpc
M=$(value CPC_GFX_MODE); M=${M:-0}
PAL="pal=$GFX/pal.png"
PP=; defined PIXELPERFECT && PP=pixelperfectm$M
NEED="pal font work sprites sprites_extra sprites_bullet title ending loading"
[ -n "$LEVELS" ] && NEED="pal font sprites_extra sprites_bullet title ending loading"
for f in $NEED; do
	if [ ! -f $GFX/$f.png ]; then echo "ERROR: gfx/cpc/$f.png is missing"; exit 1; fi
done

echo "### Palette, tileset and sprites"
mkts_om platform=cpc mode=pals in=$GFX/pal.png prefix=my_inks out=assets/pal.h silent > /dev/null
mkts_om platform=cpc cpcmode=$M $PAL mode=chars greyordered in=$GFX/font.png out=assets/font.bin silent > /dev/null
if [ -z "$LEVELS" ]; then
	mkts_om platform=cpc cpcmode=$M $PAL mode=strait2x2 greyordered in=$GFX/work.png out=assets/work.bin silent > /dev/null
	# (funcs2b: the sprite routines of cpcrslib_mk1v5 are the 2b ones)
	mkts_om platform=cpc cpcmode=$M $PAL mode=sprites in=$GFX/sprites.png out=assets/sprites.bin mappings=assets/spriteset_mappings.h $PP funcs2b silent > /dev/null
fi
mkts_om platform=cpc cpcmode=$M $PAL mode=sprites in=$GFX/sprites_extra.png out=assets/sprites_extra.bin silent > /dev/null
mkts_om platform=cpc cpcmode=$M $PAL mode=sprites in=$GFX/sprites_bullet.png out=assets/sprites_bullet.bin metasize=1,1 silent > /dev/null

echo "### Screens"
for s in title marco ending; do
	if [ -f $GFX/$s.png ]; then
		mkts_om platform=cpc cpcmode=$M $PAL mode=superbuffer in=$GFX/$s.png out=assets/$s.scr.bin silent > /dev/null
		zx0 -f assets/$s.scr.bin ../bin/$s.bin > /dev/null
		rm -f assets/$s.scr.bin
	elif [ $s = marco ] && ! defined DIRECT_TO_PLAY; then
		echo "ERROR: gfx/cpc/marco.png is missing (or #define DIRECT_TO_PLAY)"; exit 1
	fi
done
# The loading screen: the whole screen, with its own palette
# (pal_loading.png, or pal.png)
LPAL=$GFX/pal_loading.png; [ -f $LPAL ] || LPAL=$GFX/pal.png
mkts_om platform=cpc cpcmode=$M pal=$LPAL mode=scr in=$GFX/loading.png out=assets/loading.bin silent > /dev/null

echo "### The LUT for the transparent pixels"
pasmo cpc/assets/cpc_TrPixLutM$M.asm assets/trpixlut.bin > /dev/null
zx0 -f assets/trpixlut.bin assets/trpixlutc.bin > /dev/null

# The songs are unpacked, one at a time, in the song buffer: up to the
# superbuffer (0x9000), so it starts 0x9000 minus the biggest song
SONG_BUFFER=$((0x9000))
if ! defined SOUND_NONE; then
	echo "### Music"
	# WYZ: the instruments of mus/cpc/instrumentos.asm, and each song
	# (mus/cpc: songs.txt, or the .mus by name) compressed, in
	# assets/songs.h (wyz_songs)
	wyzTrackerParser $MUS/instrumentos.asm assets/instrumentos.h > /dev/null
	k=0; TABLE=
	{
		echo "// The songs (build.sh, from mus/cpc): song n is wyz_songs [n]"
		echo "extern unsigned char *wyz_songs [0];"
		echo "#asm"
		for m in $(song_list $MUS); do
			zx0 -f $m assets/song_$k.mus.bin > /dev/null
			[ $((0x9000 - $(wc -c < $m))) -lt $SONG_BUFFER ] && SONG_BUFFER=$((0x9000 - $(wc -c < $m)))
			printf '\t._song_%d_mus_bin\n\t\tBINARY "assets/song_%d.mus.bin"\n' $k $k
			TABLE="$TABLE${TABLE:+, }_song_${k}_mus_bin"
			k=$((k + 1))
		done
		printf '\t._wyz_songs\n\t\tdefw %s\n' "${TABLE:-0}"
		echo "#endasm"
	} > assets/songs.h
	if [ $k = 0 ]; then echo "ERROR: there are no songs in mus/cpc"; exit 1; fi
fi

MUS_DIR=$MUS
if [ -n "$LEVELS" ]; then
	echo "### Levels"
	rm -rf assets/levels && mkdir -p assets/levels
	level_pieces cpc
fi

echo "### Compiling"
rm -f ../bin/$GAME.bin zcc_opt.def
zcc +cpc -vn -m -O3 -DCPC -DWYZ_SONG_BUFFER=$SONG_BUFFER $OPT_LEVELS -zorg=1024 -lcpcrslib_mk1v5 cpc/tilemap_conf.asm mk1.c -o ../bin/$GAME.bin
rm -f zcc_opt.def
SIZE=$(wc -c < ../bin/$GAME.bin)
END=$((1024 + SIZE))
# Up to the song buffer
FREE=$((SONG_BUFFER - END))
echo "$GAME.bin: $SIZE bytes, 1024 to $END ($FREE bytes free; the song buffer: $(printf '0x%X' $SONG_BUFFER))"
if [ "$FREE" -lt 0 ]; then
	echo "ERROR: the game is too big: it runs over the song buffer ($(printf '0x%X' $SONG_BUFFER): 0x9000 minus the biggest song)."
	exit 1
fi

echo "### Snapshot"
rm -f ../bin/$GAME.sna
cpctbin2sna ../bin/$GAME.bin 0x400 -pc 0x400 -o ../bin/$GAME.sna > /dev/null

echo "### Tape"
# A loader (in BASIC format, from the firmware) loads the real loader,
# which loads the loading screen and the game (zx7, fast blocks)
rm -f assets/loading.zx7 assets/game.zx7
zx7 assets/loading.bin assets/loading.zx7 > /dev/null
zx7 ../bin/$GAME.bin assets/game.zx7 > /dev/null
imanol in=cpc/loader/loader.asm-orig out=assets/loader.asm \
	scrc_size=?assets/loading.zx7 \
	mainbin_size=?assets/game.zx7 \
	loading_palette=!$LPAL \
	loader_mode=0 > /dev/null
pasmo assets/loader.asm assets/loader.bin > /dev/null
imanol in=cpc/loader/preloader.asm-orig out=assets/preloader.asm \
	loader_size=?assets/loader.bin \
	loader_mode=0 > /dev/null
pasmo assets/preloader.asm assets/preloader.bin > /dev/null
rm -f ../bin/$GAME.cdt
cpc2cdt -r "$GAME" -m cpc -l 1024 -x 1024 -p 2000 assets/preloader.bin ../bin/$GAME.cdt > /dev/null
cpc2cdt -r LOADER -m raw1full -rl 740 -p 2000 assets/loader.bin ../bin/$GAME.cdt > /dev/null
cpc2cdt -r SCR -m raw1full -rl 740 -p 2000 assets/loading.zx7 ../bin/$GAME.cdt > /dev/null
cpc2cdt -r MAIN -m raw1full -rl 740 -p 2000 assets/game.zx7 ../bin/$GAME.cdt > /dev/null
rm -f assets/zx.cfg assets/cpc.cfg
echo "Done: bin/$GAME.sna, bin/$GAME.cdt"
