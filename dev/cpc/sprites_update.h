// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// sprites_update.h - Amstrad CPC: the software sprites to their places (the
// game loop calls screen_update () next: cpc_UpdateNow (1), which also
// limits the frame rate, MIN_FAPS_PER_FRAME)

// The enemies (for (enit = 0; enit < MAX_ENEMS; enit ++) { enoffsmasi =
// enoffs + enit; enems_draw_current (); })

#asm
		xor a
	.su_enems_loop
		ld  (_enit), a
		ld  hl, (_enoffs)
		ld  e, a
		ld  d, 0
		add hl, de
		ld  (_enoffsmasi), hl
		call _enems_draw_current
		ld  a, (_enit)
		inc a
		cp  MAX_ENEMS
		jr  c, su_enems_loop
		ld  (_enit), a
#endasm

// The player. SP_PLAYER is the first sprite: sp_sw + 0.

#asm
	._player_spr_setup
		// cx is offset 8, cox is offset 6
		// sp_sw [0].cx = (gpx + VIEWPORT_X*8 + sp_sw [SP_PLAYER].cox) >> MODE_SHIFT;

		ld  a, (_gpx)
		ld  c, a
		ld  a, (_sp_sw + 6)
		add VIEWPORT_X * 8
		add c

	#ifdef PIXELPERFECT
		#if CPC_GFX_MODE == 0
				// Shift right 1
				srl a
		#endif
	#else
			// Shift right 2
			srl a
			srl a
	#endif
		ld  (_sp_sw + 8), a

		// cy is offset 9, coy is offset 7
		// sp_sw [rda].cy = (gpy + VIEWPORT_Y * 8 + sp_sw [rda].coy);

		ld  a, (_gpy)
		ld  c, a
		ld  a, (_sp_sw + 7)
		add VIEWPORT_Y * 8
		add c
		ld  (_sp_sw + 9), a

		// sp0 = p_next_frame, or the empty sprite when flickering
		ld  hl, (_p_next_frame)

		ld  a, (_p_estado)
		and EST_PARP
		jr  z, _player_spr_setup_frame

		ld  a, (_half_life)
		or  a
		jr  z, _player_spr_setup_frame

		ld  hl, _sprite_18_a

	._player_spr_setup_frame
		ld  (_sp_sw), hl
#endasm

// The bullets and the cocos: on, at x, y (4x8: no offset, sprite_19_a); off,
// the empty sprite at the origin. After each loop, as the C of before: rda,
// the next sprite; gpit, the count

#if defined (PLAYER_CAN_FIRE) || defined (ENABLE_SIMPLE_COCOS)
	#asm
			jr  su_shots_done

			// IX = the sprite, HL = its x, DE = its y, A = on (not 0) / off (0)
		.su_shot
			or  a
			jr  z, su_shot_off
			ld  a, (hl)
			add VIEWPORT_X * 8
			rra						// (x + VIEWPORT_X * 8) >> 2, 9 bits
			srl a
			ld  (ix + 8), a
			ld  a, (de)
			add VIEWPORT_Y * 8
			ld  (ix + 9), a
			ld  bc, _sprite_19_a
			jr  su_shot_sp0
		.su_shot_off
			ld  (ix + 8), (VIEWPORT_X * 8) / 4
			ld  (ix + 9), VIEWPORT_Y * 8
			ld  bc, _sprite_18_a		// SPRFR_EMPTY
		.su_shot_sp0
			ld  (ix + 0), c
			ld  (ix + 1), b
			ld  bc, 16
			add ix, bc
			inc hl
			inc de
			ret

		.su_shots_done
	#endasm
#endif

#ifdef PLAYER_CAN_FIRE
	#asm
			ld  ix, BASE_SPRITES + (SP_BULLETS_BASE) * 16
			ld  hl, _bullets_x
			ld  de, _bullets_y
			xor a
		.su_bullets_loop
			ld  (_gpit), a
			push hl
			ld  hl, _bullets_estado
			ld  c, a
			ld  b, 0
			add hl, bc
			ld  a, (hl)
			pop hl
			dec a					// On: bullets_estado == 1
			sub 1
			sbc a, a
			call su_shot
			ld  a, (_gpit)
			inc a
			cp  MAX_BULLETS
			jr  c, su_bullets_loop
			ld  (_gpit), a
			ld  a, SP_BULLETS_BASE + MAX_BULLETS
			ld  (_rda), a
	#endasm
#endif

#ifdef ENABLE_SIMPLE_COCOS
	#asm
			ld  ix, BASE_SPRITES + (SP_COCOS_BASE) * 16
			ld  hl, _cocos_x
			ld  de, _cocos_y
			xor a
		.su_cocos_loop
			ld  (_gpit), a
			ld  a, (de)				// On: cocos_y < 160
			cp  160
			sbc a, a
			call su_shot
			ld  a, (_gpit)
			inc a
			cp  MAX_ENEMS
			jr  c, su_cocos_loop
			ld  (_gpit), a
			ld  a, SP_COCOS_BASE + MAX_ENEMS
			ld  (_rda), a
	#endasm
#endif
