// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// machine.h - ZX Spectrum (48K or 128K), with splib2.
// What the game logic may use of the machine:
//
// Input		pad0, read_controller (), PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,
//				PAD_FIRE (bits of pad0, 0 = pressed), key_pressed (KEY_x),
//				any_key (), wait_no_key (), KEY_PAUSE, KEY_ABORT,
//				KEY_SCRIPTING, KEY_ITEM
// Sound		PLAY_SOUND (SFX_x), PLAY_MUSIC (n), STOP_SOUND (), SOUND_BLOCKS
//				(defined when a sound stops the game while it plays)
// Screen		screen_update ()
// Memory		ADDR_MAP_ATTR, ADDR_MAP_BUFF, ADDR_BRK_BUFF

// splib2 itself is #included by mk1.c, before my/config.h.
// We are using some stuff from splib2 directly.
#asm
		LIB SPMoveSprAbs
		LIB SPPrintAtInv
		LIB SPTileArray
		LIB SPInvalidate
		LIB SPCompDListAddr
		LIB SPUpdateNow
#endasm

/* splib2 memory map
61440 - 61696 IM2 vector table
61697 - 61936 FREEPOOL (240 bytes)
61937 - 61948 ISR
61949 - 61951 Free (3 bytes)
61952 - 65535 Horizontal Rotation Tables
 */

#ifdef MODE_128K
	#pragma output STACKPTR=23999
	#define FREEPOOL 61697
#else
	#pragma output STACKPTR=61936
	#define FREEPOOL 61697
#endif

// Room buffers, out of the way

#define ADDR_MAP_ATTR		23296+16+150
#define ADDR_MAP_BUFF		FREEPOOL
#define ADDR_BRK_BUFF		23296+16

// Input

#define PAD_UP				sp_UP
#define PAD_DOWN			sp_DOWN
#define PAD_LEFT			sp_LEFT
#define PAD_RIGHT			sp_RIGHT
#define PAD_FIRE			sp_FIRE

#define read_controller()	pad0 = (joyfunc) (&keys)
#define key_pressed			sp_KeyPressed
#define any_key				sp_GetKey
#define wait_no_key			sp_WaitForNoKey

#define KEY_M 				0x047f
#define KEY_H 				0x10bf
#define KEY_Y 				0x10df
#define KEY_Z 				0x02fe

#define KEY_PAUSE			KEY_H
#define KEY_ABORT			KEY_Y
#define KEY_SCRIPTING		KEY_M
#define KEY_ITEM			KEY_Z

// USE_TWO_BUTTONS: the jump button (joystick: up; keyboard: key_jump)

#define TWO_BUTTONS_JUMP	(isJoy ? ((pad0 & PAD_UP) == 0) : (key_pressed (key_jump)))

#define KEY_DEBUG_OBJS		KEY_M
#define KEY_DEBUG_NEXT		KEY_H
#define KEY_DEBUG_PREV		KEY_Y

// The enemies need nothing more when they get a sprite cell (the CPC does)

#define enems_sprite_setup()

// Screen

#define screen_update		sp_UpdateNow
#define screen_update_nosprites() sp_UpdateNowEx (0)

// One character (tile t) at (x, y), colour c: the scripts use it

#define print_at_inv		sp_PrintAtInv

// Fixed screens (title, frame, ending) are unpacked to SCREEN_BUFFER, then
// screen_show () shows them. And the ZX curtain effect: cortina ()

#define SCREEN_BUFFER		16384
#define screen_show()

// Bullets die past these (splib2 clips the sprites to the game area)

#define BULLET_MAX_X		240
#define BULLET_MAX_Y		160

// Sprite cells: sm_sprptr [n] (speccy/cells.h), and these two

#define SPRFR_EXPL			sprite_17_a
#define SPRFR_EMPTY			sprite_18_a

// Sound. Every sound has a name: the 128K plays its effect (engine/
// ay_fx_numbers.h), the 48K the beeper sound in this table.

#ifdef MODE_128K
	#define HAS_MUSIC
	#define SOUND_WYZ_FASTCALL		// (the scripts call _wyz_play_sound with L)

	#define PLAY_MUSIC			wyz_play_music
	#define PLAY_SOUND			wyz_play_sound
	#define STOP_SOUND			wyz_stop_sound

	#define MUSIC_PAUSE()		player_on = 0
	#define MUSIC_RESUME()		player_on = 1

	// The effects, by name (engine/ay_fx_numbers.h)
	#include "engine/ay_fx_numbers.h"

	#define SFX_LIFE_GET		SFX_REFILL_GET
	#define SFX_AMMO_GET		SFX_REFILL_GET
	#define SFX_TIME_GET		SFX_REFILL_GET
	#define SFX_CHECKPOINT		SFX_START
	#define SFX_TIME_OUT		SFX_HIT_ENEMY
	#define SFX_FALL_OUT		SFX_BREAKABLE_HIT
	#define SFX_ITEM_SELECT		SFX_START
	#define SFX_DEBUG			SFX_START
#else
	#define SOUND_BEEPER
	#define SOUND_BLOCKS

	#define PLAY_SOUND			beep_fx

	#define MUSIC_PAUSE()
	#define MUSIC_RESUME()

	#define SFX_START 			1
	#define SFX_BREAKABLE_HIT 	1
	#define SFX_BREAKABLE_BREAK 0
	#define SFX_PUSH_BOX 		2
	#define SFX_OPEN_LOCK 		8
	#define SFX_SHOOT 			6
	#define SFX_OBJECT_GET 		9
	#define SFX_KILL_ENEMY_STEP 5
	#define SFX_KILL_ENEMY_SHOOT 5
	#define SFX_HIT_ENEMY 		1
	#define SFX_ONE_OBJECT_GET	9
	#define SFX_ONE_OBJECT_WRONG 4
	#define SFX_KEY_GET 		7
	#define SFX_JUMP 			3
	#define SFX_SPIKES 			4
	#define SFX_ENEMY_HIT 		4

	#define SFX_LIFE_GET		8
	#define SFX_AMMO_GET		9
	#define SFX_TIME_GET		7
	#define SFX_CHECKPOINT		7
	#define SFX_TIME_OUT		4
	#define SFX_FALL_OUT		4
	#define SFX_ITEM_SELECT		2
	#define SFX_DEBUG			0
#endif

// Prototypes

#ifdef MODE_128K
	// 128k.h
	void SetRAMBank (void);

	// wyzplayer.h
	void ISR (void);
	void INIT_PLAYER (void);
	void wyz_play_sound (unsigned char fx_number);
	void wyz_play_music (unsigned char song_number);
	void wyz_stop_sound (void);
#else
	// beeper.h
	void beep_fx (unsigned char n);
#endif

// effects.h
void cortina (void);
void step (void);

// splib2 memory: the blocks for the sprites

#define NUMBLOCKS (((1 + MAX_ENEMS) * 10) + (MAX_PROJECTILES * 5))

unsigned char AD_FREE [NUMBLOCKS * 15];
