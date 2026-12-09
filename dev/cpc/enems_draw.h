// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// enems_draw.h - Amstrad CPC: the software sprite of enemy enit

void enems_sprite_setup (void) {
	// The draw routines and offsets of the enemy's sprite cell: rda = its
	// sprite, rdb = its cell (99, none)
	#asm
			ld  a, (_enit)
			ld  c, a
			add SP_ENEMS_BASE
			ld  (_rda), a
			add a, a
			add a, a
			add a, a
			add a, a
			ld  ixl, a
			ld  ixh, BASE_SPRITES / 256
			ld  b, 0
			ld  hl, _en_an_base_frame
			add hl, bc
			ld  a, (hl)
			ld  (_rdb), a
			cp  99
			ret nc

			ld  e, a
			ld  d, 0
			ld  hl, _sm_cox
			add hl, de
			ld  a, (hl)
			ld  (ix + 6), a
			ld  hl, _sm_coy
			add hl, de
			ld  a, (hl)
			ld  (ix + 7), a
			ld  hl, _sm_invfunc
			add hl, de
			add hl, de
			ld  a, (hl)
			ld  (ix + 12), a
			inc hl
			ld  a, (hl)
			ld  (ix + 13), a
			ld  hl, _sm_updfunc
			add hl, de
			add hl, de
			ld  a, (hl)
			ld  (ix + 14), a
			inc hl
			ld  a, (hl)
			ld  (ix + 15), a
	#endasm
}

void enems_draw_current (void) {
	#asm
			// _en_x = malotes [enoffsmasi].x; _en_y = malotes [enoffsmasi].y
			// (x and y first; calc_baddies_pointer: engine/enengine.h)
			call calc_baddies_pointer
			ld  a, (hl)
			ld  (__en_x), a
			inc hl
			ld  a, (hl)
			ld  (__en_y), a

			// Calculate a pointer to sp_sw [SP_ENEMS_BASE + enit]
			// sp_sw is 16 bytes wide, and is max. 256 big, plus it is page-aligned

			ld  a, (_enit)
			add SP_ENEMS_BASE
			sla a
			sla a
			sla a
			sla a 							// * 16
			ld  ixl, a
			ld  ixh, BASE_SPRITES/256	 	// page-aligned pointer

			// cx is offset 8, cox is offset 6
			// sp_sw [rda].cx = (_en_x + VIEWPORT_X * 8 + sp_sw [rda].cox) >> MODE_SHIFT;

			ld  a, (__en_x)
			add VIEWPORT_X * 8
			add (ix + 6)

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
			ld  (ix + 8), a

			// cy is offset 9, coy is offset 7
			// sp_sw [rda].cy = (_en_y + VIEWPORT_Y * 8 + sp_sw [rda].coy);

			ld  a, (__en_y)
			add VIEWPORT_Y * 8
			add (ix + 7)
			ld  (ix + 9), a

			// sp0 (offset 0, 1) = en_an_next_frame [enit]
			ld  a, (_enit)
			sla a
			ld  c, a
			ld  b, 0
			ld  hl, _en_an_next_frame
			add hl, bc
			ld  a, (hl)
			ld  (ix + 0), a
			inc hl
			ld  a, (hl)
			ld  (ix + 1), a
	#endasm
}
