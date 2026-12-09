// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// machine.h - Amstrad CPC, with CPCRSLIB (tile map, superbuffer, software
// sprites) and WYZ. The same names as speccy/machine.h:
//
// Input		pad0, read_controller (), PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,
//				PAD_FIRE, PAD_B (bits of pad0, 0 = pressed), key_pressed (KEY_x),
//				any_key (), wait_no_key (), KEY_PAUSE, KEY_ABORT,
//				KEY_SCRIPTING, KEY_ITEM
// Sound		PLAY_SOUND (SFX_x), PLAY_MUSIC (n), STOP_SOUND (), HAS_MUSIC
// Screen		screen_update (), screen_update_nosprites (), SCREEN_BUFFER,
//				screen_show (), cortina (), step ()
// Memory		ADDR_MAP_ATTR, ADDR_MAP_BUFF, ADDR_BRK_BUFF

#ifndef CPC_GFX_MODE
	#define CPC_GFX_MODE 0
#endif

#asm
		defc viewport_x = VIEWPORT_X
		defc viewport_y = VIEWPORT_Y
		XDEF viewport_x
		XDEF viewport_y
#endasm

// Memory map (the code starts at 1024)

#define BASE_SUPERBUFF  	0x9000
#define BASE_ROOM_BUFFERS	0xC600
#define BASE_DIRTY_CELLS 	0xCE00
#define BASE_SPRITES 		0xE600
#define BASE_LUT			0xFE00

#define ADDR_MAP_ATTR		BASE_ROOM_BUFFERS
#define ADDR_MAP_BUFF		BASE_ROOM_BUFFERS + 150
#define ADDR_BRK_BUFF		BASE_ROOM_BUFFERS + 300

// Software sprites: player, enemies, bullets, cocos, extra

#ifdef PLAYER_CAN_FIRE
	#define SW_BULLETS		MAX_BULLETS
#else
	#define SW_BULLETS		0
#endif

#ifdef ENABLE_SIMPLE_COCOS
	#define MAX_COCOS		MAX_ENEMS
#else
	#define MAX_COCOS		0
#endif

#ifndef EXTRA_SPRITES
	#define EXTRA_SPRITES	0
#endif

#define SW_SPRITES_ALL 		1 + MAX_ENEMS + SW_BULLETS + MAX_COCOS + EXTRA_SPRITES

#if SW_SPRITES_ALL > 16
	#error Too many software sprites: 16 at most (see EXTRA_SPRITES)
#endif

#define SP_PLAYER 			0
#define SP_ENEMS_BASE 		1
#define SP_BULLETS_BASE 	SP_ENEMS_BASE + MAX_ENEMS
#define SP_COCOS_BASE 		SP_BULLETS_BASE + SW_BULLETS
#define SP_EXTRA_BASE 		SP_COCOS_BASE + MAX_COCOS

// The byte for the black pen, for blackout ()

#ifndef BLACK_PEN
	#define BLACK_PEN		0
#endif

#if CPC_GFX_MODE == 0
	// PIXEL 0  PIXEL 1
	// 3 2 1 0  3 2 1 0
	// 1 5 3 7  0 4 2 6
	#define BLACK_COLOUR_BYTE ((BLACK_PEN>>3)&1)|(((BLACK_PEN>>3)&1)<<1)\
	|(((BLACK_PEN>>1)&1)<<2)|(((BLACK_PEN>>1)&1)<<3)\
		|(((BLACK_PEN>>2)&1)<<4)|(((BLACK_PEN>>2)&1)<<5)\
		|((BLACK_PEN&1)<<6)|((BLACK_PEN&1)<<7)
#else
	// P_0 P_1 P_2 P_3
	// 1 0 1 0 1 0 1 0
	// 3 7 2 6 1 5 0 4
	#define BLACK_COLOUR_BYTE (BLACK_PEN>>1)|((BLACK_PEN>>1)<<1)\
		|((BLACK_PEN>>1)<<2)|((BLACK_PEN>>1)<<3)\
		|((BLACK_PEN&1)<<4)|((BLACK_PEN&1)<<5)\
		|((BLACK_PEN&1)<<6)|((BLACK_PEN&1)<<7)
#endif

// Input: the keys are entries in cpc_KeysData (cpc/definitions.h,
// my/config.h: def_keys). read_controller () builds pad0 from them, so the
// game reads the controller as on the ZX.

#define KEY_LEFT 			0
#define KEY_RIGHT			1
#define KEY_UP  			2
#define KEY_DOWN 			3
#define KEY_BUTTON_A		4
#define KEY_BUTTON_B		5
#define KEY_ENTER			6
#define KEY_ESC				7
#define KEY_AUX1			8
#define KEY_AUX2			9
#define KEY_AUX3 			10
#define KEY_AUX4 			11

#define PAD_UP				0x01
#define PAD_DOWN			0x02
#define PAD_LEFT			0x04
#define PAD_RIGHT			0x08
#define PAD_FIRE			0x10
#define PAD_B				0x20

#define key_pressed			cpc_TestKey
#define any_key				cpc_AnyKeyPressed
#define wait_no_key()		while (cpc_AnyKeyPressed ())

// USE_TWO_BUTTONS: the jump button

#define TWO_BUTTONS_JUMP	((pad0 & PAD_B) == 0)

#define KEY_PAUSE			KEY_ENTER
#define KEY_ABORT			KEY_ESC
#define KEY_SCRIPTING		KEY_AUX1
#define KEY_ITEM			KEY_AUX2

#define KEY_DEBUG_OBJS		KEY_AUX1
#define KEY_DEBUG_NEXT		KEY_AUX3
#define KEY_DEBUG_PREV		KEY_AUX4

// Screen

#define screen_update()				cpc_UpdateNow (1)
#define screen_update_nosprites()	cpc_UpdateNow (0)

// One character (tile t) at (x, y), colour c (ignored): the scripts use it

#define print_at_inv(y,x,c,t)	{ _y = (y); _x = (x); _t = (t); print_tile_char (); }

#define SCREEN_BUFFER		BASE_SUPERBUFF
#define screen_show()		cpc_ShowTileMap (1)
#define cortina()
#define step()					// No step sound (PLAYER_STEP_SOUND): the beeper

// Sprite cells: sm_sprptr [n] (assets/spriteset_mappings.h), and these two

#define SPRFR_EXPL			sprite_17_a
#define SPRFR_EMPTY			sprite_18_a

// Bullets die past these (the CPC doesn't clip the sprites)

#define BULLET_MAX_X		232
#define BULLET_MAX_Y		152

// Sound: WYZ (SOUND_WYZ) or nothing (SOUND_NONE). The effects are
// engine/ay_fx_numbers.h

#ifdef SOUND_NONE
	#define PLAY_SOUND(a)
	#define PLAY_MUSIC(a)
	#define STOP_SOUND()
	#define MUSIC_PAUSE()
	#define MUSIC_RESUME()
#else
	#define HAS_MUSIC
	#define SOUND_WYZ_FASTCALL		// (the scripts call _wyz_play_sound with L)

	#define PLAY_SOUND			wyz_play_sound
	#define PLAY_MUSIC			wyz_play_music
	#define STOP_SOUND			wyz_stop_sound
	#define MUSIC_PAUSE()		isr_player_on = 0
	#define MUSIC_RESUME()		isr_player_on = 1
#endif

#define SFX_LIFE_GET		SFX_REFILL_GET
#define SFX_AMMO_GET		SFX_REFILL_GET
#define SFX_TIME_GET		SFX_REFILL_GET
#define SFX_CHECKPOINT		SFX_START
#define SFX_TIME_OUT		SFX_HIT_ENEMY
#define SFX_FALL_OUT		SFX_BREAKABLE_HIT
#define SFX_ITEM_SELECT		SFX_START
#define SFX_DEBUG			SFX_START

// Prototypes

	void wyz_init (void);
void __FASTCALL__ wyz_play_sound (unsigned char s);
void __FASTCALL__ wyz_play_music (unsigned char m);
void wyz_stop_sound (void);
void cpc_UpdateNow (unsigned char sprites);
void pal_set (unsigned char *pal);
void print_tile_char (void);
void enems_sprite_setup (void);

// The sound effects, by name

#include "engine/ay_fx_numbers.h"
