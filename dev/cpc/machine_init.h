// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// machine_init.h - Amstrad CPC: sound, the interrupt (300 Hz: WYZ at 50),
// the LUT, the palette, the mode, the 32x24 screen, the software sprites.
// #included at the start of main ().

// CPC initialization

#ifndef SOUND_NONE
	wyz_init ();
#endif

#asm
		di

		ld  hl, 0xC000
		xor a
		ld  (hl), a
		ld  de, 0xC001
		ld  bc, 0x3DFF
		ldir

		ld  a, 195
		ld  (0x38), a
		ld  hl, _isr
		ld  (0x39), hl
		jp  isr_done

	._isr
		push af

		ld  a, (isr_c1)
		inc a
		cp  6
		jr  c, _skip_player

		ld  a, (isr_c2)
		inc a
		ld  (isr_c2), a

	#ifdef SOUND_WYZ
			ld  a, (_isr_player_on)
			or  a
			jr  z, _skip_player

			push hl
			push de
			push bc
			push ix
			push iy

			call WYZ_PLAYER_ISR

			pop iy
			pop ix
			pop bc
			pop de
			pop hl
	#endif

		xor a

	._skip_player
		ld  (isr_c1), a

		pop af
		ei
		ret

	.isr_c1
		defb 0
	.isr_c2
		defb 0

	.isr_done
#endasm

// Border 0

#asm
		ld 	a, 0x54
		ld  bc, 0x7F11
		out (c), c
		out (c), a
#endasm

#ifndef OR_SPRITES
	// Decompress LUT in place

	unpack ((unsigned int) (trpixlutc), BASE_LUT);
#endif

blackout ();

pal_set (my_inks);

// Set mode

cpc_SetMode (CPC_GFX_MODE);

// Set tweaked mode
// (thanks Augusto Ruiz for the code & explanations!)

#asm
		; Horizontal chars (32), CRTC REG #1
		ld    b, 0xbc
		ld    c, 1			; REG = 1
		out   (c), c
		inc   b
		ld    c, 32			; VALUE = 32
		out   (c), c

		; Horizontal pos (42), CRTC REG #2
		ld    b, 0xbc
		ld    c, 2			; REG = 2
		out   (c), c
		inc   b
		ld    c, 42			; VALUE = 42
		out   (c), c

		; Vertical chars (24), CRTC REG #6
		ld    b, 0xbc
		ld    c, 6			; REG = 6
		out   (c), c
		inc   b
		ld    c, 24			; VALUE = 24
		out   (c), c
#endasm

// Sprite creation (in assembly: the same as the C of before)

#asm
		// The player: its first cell
		ld  ix, BASE_SPRITES
		ld  a, (_sm_cox)
		ld  (ix + 6), a
		ld  a, (_sm_coy)
		ld  (ix + 7), a
		ld  hl, (_sm_invfunc)
		ld  (ix + 12), l
		ld  (ix + 13), h
		ld  hl, (_sm_updfunc)
		ld  (ix + 14), l
		ld  (ix + 15), h
		ld  hl, (_sm_sprptr)
		ld  (ix + 0), l
		ld  (ix + 1), h
		ld  (ix + 2), l
		ld  (ix + 3), h

		// Enemies, then bullets and cocos (4x8: no offset, sprite_19_a)
		ld  b, MAX_ENEMS + SW_BULLETS + MAX_COCOS
		ld  de, 16
	.mi_sprites_loop
		add ix, de
		ld  hl, cpc_PutSpTileMap4x8
		ld  (ix + 12), l
		ld  (ix + 13), h
		ld  hl, cpc_PutTrSp4x8TileMap2b
		ld  (ix + 14), l
		ld  (ix + 15), h
	#if defined (PLAYER_CAN_FIRE) || defined (ENABLE_SIMPLE_COCOS)
			ld  a, b
			cp  SW_BULLETS + MAX_COCOS + 1
			jr  nc, mi_sprites_next
			xor a
			ld  (ix + 6), a
			ld  (ix + 7), a
			ld  hl, _sprite_19_a
			ld  (ix + 0), l
			ld  (ix + 1), h
			ld  (ix + 2), l
			ld  (ix + 3), h
		.mi_sprites_next
	#endif
		djnz mi_sprites_loop

		// Turn off all sprites
		ld  ix, BASE_SPRITES
		ld  hl, BASE_SPRITES + (SW_SPRITES_ALL) * 18
		ld  b, SW_SPRITES_ALL
	.mi_sprites_off
		ld  (hl), 0
		inc hl
		ld  (ix + 10), (VIEWPORT_X * 8) / 4
		ld  (ix + 11), VIEWPORT_Y * 8
		add ix, de
		djnz mi_sprites_off
#endasm

#include "my/ci/after_load.h"

#asm
		ei
#endasm

#include "my/ci/after_machine_init.h"
