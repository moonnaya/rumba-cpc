// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// extrasprites.h
// The explosion, the empty sprite, the bullet
// Amstrad CPC (gfx/cpc/sprites_extra.png, sprites_bullet.png)
// Copyleft 2010 The Mojon Twins

// Frames extra por si se pueden eliminar los enemigos:

#if defined(PLAYER_CAN_FIRE) || defined(PLAYER_STEPS_ON_ENEMIES) || defined(ENABLE_PURSUERS)
	extern unsigned char sprite_17_a []; 
#endif

extern unsigned char sprite_18_a []; 

#if defined(PLAYER_CAN_FIRE) || defined ENABLE_SIMPLE_COCOS
	extern unsigned char sprite_19_a [];
	extern unsigned char sprite_19_b [];
#endif

#if defined(PLAYER_CAN_FIRE) || defined(PLAYER_STEPS_ON_ENEMIES) || defined(ENABLE_PURSUERS)
	#asm
		._sprite_17_a
			BINARY "assets/sprites_extra.bin"
	#endasm
#endif

#asm
	._sprite_18_a
		defs 96, 0
#endasm

#if defined(PLAYER_CAN_FIRE) || defined ENABLE_SIMPLE_COCOS
	#asm
		._sprite_19_a
			BINARY "assets/sprites_bullet.bin"
	#endasm
#endif

