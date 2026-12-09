// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// mk1.c
// One engine for the ZX Spectrum (speccy/) and the Amstrad CPC (cpc/, -DCPC).
// The game logic talks to the machine only through the names that
// speccy/machine.h and cpc/machine.h define.

//#define DEBUG_KEYS

// The library first: my/config.h defines the keys with its types

#ifdef CPC
	#include "cpc/lib.h"
#else
	#include <splib2_mk2.h>
#endif

#include "my/config.h"

// The map's size and the behaviours of the tiles (build.sh: from the map)
#include "assets/mapsize.h"
#ifndef COMPRESSED_LEVELS
	#include "assets/behs.h"
#endif
#include "prototypes.h"

// DON'T touch these
#define FIXBITS 		6
#define MAX_ENEMS 		3

// Fiddle if you need
#define MAX_TILANIMS	16
#define TILANIMS_PRIME	7

#ifdef PLAYER_CAN_FIRE
	#ifdef ENABLE_SIMPLE_COCOS
		#define MAX_PROJECTILES (MAX_BULLETS + MAX_ENEMS)
	#else
		#define MAX_PROJECTILES MAX_BULLETS
	#endif
#else
	#ifdef ENABLE_SIMPLE_COCOS
		#define MAX_PROJECTILES MAX_ENEMS
	#else
		#define MAX_PROJECTILES 0
	#endif
#endif

#ifdef CPC
	#include "cpc/machine.h"
#else
	#include "speccy/machine.h"
#endif

// Cosas del juego:

#include "definitions.h"
#include "mtasmlib.h"

#ifdef ACTIVATE_SCRIPTING
	#include "my/msc-config.h"
#endif

#ifdef MODE_128K
	#include "speccy/128k.h"
	#include "assets/librarian.h"
#endif

#ifdef USE_ZX0
	#include "zx0.h"
#else
	#include "aplib.h"
#endif

#ifdef CPC
	#include "cpc/pantallas.h"
#else
	#include "speccy/pantallas.h"
#endif

#ifdef COMPRESSED_LEVELS
	#include "engine/levels.h"
	#ifdef CPC
		#include "cpc/assets/extrasprites.h"
	#else
		#include "speccy/assets/extrasprites.h"
	#endif
	#include "assets/levelset.h"
#else
	#include "assets/mapa.h"
	#ifdef CPC
		#include "cpc/assets/tileset.h"
		#include "assets/enems.h"
		#include "cpc/assets/sprites.h"
		#include "cpc/assets/extrasprites.h"
	#else
		#include "speccy/assets/tileset.h"
		#include "assets/enems.h"
		#include "assets/sprites.h"
		#include "speccy/assets/extrasprites.h"
	#endif
#endif

#ifdef CPC
	// The palette, the sprite cells (sm_sprptr) and the LUT for the
	// transparent pixels
	#include "assets/pal.h"
	#include "assets/spriteset_mappings.h"
	#ifndef OR_SPRITES
		#include "cpc/assets/trpixlut.h"
	#endif
#endif

#include "my/ci/extra_vars.h"

#ifdef CPC
	#include "cpc/sound.h"
	#include "cpc/printer.h"
#else
	#include "speccy/sound.h"
	#include "speccy/printer.h"
#endif

#include "my/ci/extra_functions.h"

#ifdef ACTIVATE_SCRIPTING
	#ifdef ENABLE_EXTERN_CODE
		#include "my/extern.h"
	#endif
	#include "my/msc.h"
#endif

#include "engine/general.h"
#ifdef CPC
	#include "cpc/effects.h"
#else
	#include "speccy/effects.h"
#endif

#ifdef BREAKABLE_WALLS
	#include "engine/breakable.h"
#endif

#ifdef PLAYER_CAN_FIRE
	#include "engine/bullets.h"
#endif

#ifdef ENABLE_SIMPLE_COCOS
	#include "engine/simple_cocos.h"
#endif

#ifdef COMPRESSED_LEVELS
	#include "engine/c_levels.h"
#endif

#include "engine.h"
#include "engine/player.h"
#include "engine/enengine.h"
#include "engine/hotspots.h"

#ifdef ENABLE_CHECKPOINTS
	#include "savegame.h"
#endif

#include "mainloop/hud.h"
#include "mainloop.h"

#ifdef CPC
	#include "cpc/music.h"
#else
	#include "speccy/music.h"
#endif
