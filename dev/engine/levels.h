// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// Levels.h

// Contains data structures used for multi level games. build.sh makes
// them from levels/levels.txt and levels/NAME/ (see the README): each
// level is a bundle, as the old buildlevels made them: map + bolts,
// tileset, enemies + hotspots, behs, sprites, plus its song.

// zx128: each bundle is a ZX0 compressed resource in the librarian.
// zx, cpc: each piece of a bundle is ZX0 compressed on its own, and
// pieces which are the same in several levels are stored only once.

// Definitions

// You can adjust this number if you need the bytes **ONLY** in 48K mode.
#define MAX_CERROJOS 32

// Types:

typedef struct {
	unsigned char map_w, map_h; 			// 0, 1
	unsigned char scr_ini, ini_x, ini_y; 	// 2, 3, 4
	unsigned char max_objs; 				// 5
	unsigned char enems_life; 				// 6
	unsigned char d01;	// Reserved
	unsigned char d02;
	unsigned char d03;
	unsigned char d04;
	unsigned char d05;
	unsigned char d06;
	unsigned char d07;
	unsigned char d08;
	unsigned char d09;
} LEVELHEADER;

typedef struct {
    unsigned char np, x, y, st;
} CERROJOS;

typedef struct {
	unsigned char x, y;
	unsigned char x1, y1, x2, y2;
	char mx, my;
	unsigned char t, life;
} MALOTE;

typedef struct {
	unsigned char xy, tipo, act;
} HOTSPOT;

// This space will be overwritten by level data

#ifndef CPC
	extern unsigned char font [0];
	#asm
		._font BINARY "font.bin"
	#endasm
#endif

extern LEVELHEADER level_data;
#asm
	._level_data defs 16
#endasm

extern unsigned char mapa [0];
#ifdef UNPACKED_MAP
	#asm
		._mapa defs MAP_W * MAP_H * 150
	#endasm
#else
	#asm
		._mapa defs MAP_W * MAP_H * 75
	#endasm
#endif

#ifndef DEACTIVATE_KEYS
	extern CERROJOS cerrojos [0];
	#asm
		._cerrojos defs 128	; 32 * 4
	#endasm
#endif

#ifdef CPC
	// The CPC: the font, then the tiles of the level (16 bytes a pattern)
	extern unsigned char tileset [0];
	extern unsigned char tspatterns [0];
	#asm
			XDEF tiles
		._tileset
		.tiles
		._font
			BINARY "assets/font.bin" 	// 1024 bytes for 64 patterns
		._tspatterns
			defs 3072 					// 192 patterns
	#endasm
#else
	extern unsigned char tileset [0];
	#asm
		._tileset defs 1792 ; 192 * 8 + 256
	#endasm
#endif

extern MALOTE malotes [0];
#asm
	._malotes defs MAP_W * MAP_H * MAX_ENEMS * 10
#endasm

extern HOTSPOT hotspots [0];
#asm
	._hotspots defs MAP_W * MAP_H * 3
#endasm

extern unsigned char behs [0];
#asm
	._behs defs 48
#endasm

extern unsigned char sprites [0];
#asm
	._sprites
#endasm

#ifdef CPC
	// The CPC: the sprites of the level (CPC_SPRITES_SIZE: build.sh, the
	// size of every level's)
	#asm
			defs CPC_SPRITES_SIZE
	#endasm
#else
	// Every level brings its sprites
	#include "speccy/assets/sprites-empty.h"
#endif

// The levels, in order (build.sh writes the table, assets/levelset.h, from
// levels/levels.txt): the 128K's are resources in the extra RAM (level
// bundles); the 48K's and the CPC's, compressed pieces in the binary,
// unpacked to the buffers above (the same piece for the levels that share
// it: a map, a tileset...)

typedef struct {
	#ifdef MODE_128K
		unsigned char resource_id;
	#else
		unsigned char map_w, map_h; 			// The first 8 bytes go to level_data
		unsigned char scr_ini, ini_x, ini_y;
		unsigned char max_objs;
		unsigned char enems_life;
		unsigned char d00;
		unsigned char *c_map_bolts;
		unsigned char *c_tileset;
		unsigned char *c_enems_hotspots;
		unsigned char *c_behs;
		unsigned char *c_sprites;
	#endif
	unsigned char music_id;
	#ifdef ACTIVATE_SCRIPTING
		unsigned int script_offset;
	#endif
} LEVEL;

LEVEL *level_p;
