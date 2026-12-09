// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// machine_init.h - ZX Spectrum: interrupts, sound, splib2, tiles, sprites.
// #included at the start of main ().

// Install ISR

#asm
		di
#endasm

#if defined MODE_128K || defined MIN_FAPS_PER_FRAME
	sp_InitIM2(0xf1f1);
	sp_CreateGenericISR(0xf1f1);
	sp_RegisterHook(255, ISR);

	#asm
			ei
	#endasm
#endif

#ifdef MODE_128K
	#ifdef USE_ARKOS_PLAYER
		arkos_stop();
	#else
		wyz_init ();
	#endif

#endif

#include "my/ci/after_load.h"

cortina ();

// splib2 initialization
sp_Initialize (0, 0);
sp_Border (BLACK);
sp_AddMemory(0, NUMBLOCKS, 14, AD_FREE);

// Load tileset
#ifdef COMPRESSED_LEVELS
	gen_pt = font;
#else
	gen_pt = tileset;
#endif
gpit = 0; do {
	sp_TileArray (gpit, gen_pt);
	gen_pt += 8;
	gpit ++;
	#ifdef COMPRESSED_LEVELS
		if (gpit == 64) {
			gen_pt = tileset;
		}
	#endif
} while (gpit);

// Sprite creation
#ifdef NO_MASKS
	sp_player = sp_CreateSpr (NO_MASKS, 3, sprite_2_a);
	sp_AddColSpr (sp_player, sprite_2_b);
	sp_AddColSpr (sp_player, sprite_2_c);
	p_current_frame = p_next_frame = sprite_2_a;

	for (gpit = 0; gpit < MAX_ENEMS; gpit ++) {
		sp_moviles [gpit] = sp_CreateSpr(NO_MASKS, 3, sprite_9_a);
		sp_AddColSpr (sp_moviles [gpit], sprite_9_b);
		sp_AddColSpr (sp_moviles [gpit], sprite_9_c);
		en_an_current_frame [gpit] = sprite_9_a;
	}
#else
	sp_player = sp_CreateSpr (sp_MASK_SPRITE, 3, sprite_2_a);
	sp_AddColSpr (sp_player, sprite_2_b);
	sp_AddColSpr (sp_player, sprite_2_c);
	p_current_frame = p_next_frame = sprite_2_a;

	for (gpit = 0; gpit < MAX_ENEMS; gpit ++) {
		sp_moviles [gpit] = sp_CreateSpr(sp_MASK_SPRITE, 3, sprite_9_a);
		sp_AddColSpr (sp_moviles [gpit], sprite_9_b);
		sp_AddColSpr (sp_moviles [gpit], sprite_9_c);
		en_an_current_frame [gpit] = en_an_next_frame [gpit] = sprite_9_a;
	}
#endif

#ifdef PLAYER_CAN_FIRE
	for (gpit = 0; gpit < MAX_BULLETS; gpit ++) {
		#ifdef MASKED_BULLETS
			sp_bullets [gpit] = sp_CreateSpr (sp_MASK_SPRITE, 2, sprite_19_a);
		#else
			sp_bullets [gpit] = sp_CreateSpr (sp_OR_SPRITE, 2, sprite_19_a);
		#endif
		sp_AddColSpr (sp_bullets [gpit], sprite_19_a+32);
	}
#endif

#ifdef ENABLE_SIMPLE_COCOS
	for (gpit = 0; gpit < MAX_ENEMS; gpit ++) {
		#ifdef MASKED_BULLETS
			sp_cocos [gpit] = sp_CreateSpr (sp_MASK_SPRITE, 2, sprite_19_a);
		#else
			sp_cocos [gpit] = sp_CreateSpr (sp_OR_SPRITE, 2, sprite_19_a);
		#endif
		sp_AddColSpr (sp_cocos [gpit], sprite_19_a+32);
	}
#endif

#include "my/ci/after_splib2_init.h"
#include "my/ci/after_machine_init.h"
