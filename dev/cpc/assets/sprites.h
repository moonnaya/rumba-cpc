// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// sprites.h - Amstrad CPC: the sprites (gfx/cpc/sprites.png); the cells are
// assets/spriteset_mappings.h (sm_sprptr)

extern unsigned char sprites [0];

#asm
	._sprites
		BINARY "assets/sprites.bin"
#endasm
