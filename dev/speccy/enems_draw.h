// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// enems_draw.h - ZX Spectrum: moves the sprite of enemy enit (splib2)

void enems_draw_current (void) {
	_en_x = malotes [enoffsmasi].x;
	_en_y = malotes [enoffsmasi].y;

	#asm
			; enter: IX = sprite structure address
			;        IY = clipping rectangle, set it to "ClipStruct" for full screen
			;        BC = animate bitdef displacement (0 for no animation)
			;         H = new row coord in chars
			;         L = new col coord in chars
			;         D = new horizontal rotation (0..7) ie horizontal pixel position
			;         E = new vertical rotation (0..7) ie vertical pixel position

			// sp_moviles [enit] = sp_moviles + enit*2
			ld  a, (_enit)
			sla a
			ld  c, a
			ld  b, 0 				// BC = offset to [enit] in 16bit arrays
			ld  hl, _sp_moviles
			add hl, bc
			ld  e, (hl)
			inc hl
			ld  d, (hl)
			push de
			pop ix

			// Clipping rectangle
			ld  iy, vpClipStruct

			// Animation
			// en_an_next_frame [enit] - en_an_current_frame [enit]
			ld  hl, _en_an_current_frame
			add hl, bc 				// HL -> en_an_current_frame [enit]
			ld  e, (hl)
			inc hl
			ld  d, (hl) 			// DE = en_an_current_frame [enit]

			ld  hl, _en_an_next_frame
			add hl, bc 				// HL -> en_an_next_frame [enit]
			ld  a, (hl)
			inc hl
			ld  h, (hl)
			ld  l, a 				// HL = en_an_next_frame [enit]

			or  a 					// clear carry
			sbc hl, de 				// en_an_next_frame [enit] - en_an_current_frame [enit]

			push bc 				// Save for later

			ld  b, h
			ld  c, l 				// ** BC = animate bitdef **

			//VIEWPORT_Y + (rdy >> 3), VIEWPORT_X + (rdx >> 3)
			ld  a, (__en_y)
			srl a
			srl a
			srl a
			add VIEWPORT_Y
			ld h, a

			ld  a, (__en_x)
			srl a
			srl a
			srl a
			add VIEWPORT_X
			ld  l, a

			// rdx & 7, rdy & 7
			ld  a, (__en_x)
			and 7
			ld  d, a

			ld  a, (__en_y)
			and 7
			ld  e, a

			call SPMoveSprAbs

			// en_an_current_frame [enit] = en_an_next_frame [enit];

			pop bc 					// Retrieve index

			ld  hl, _en_an_current_frame
			add hl, bc
			ex  de, hl 				// DE -> en_an_current_frame [enit]

			ld  hl, _en_an_next_frame
			add hl, bc 				// HL -> en_an_next_frame [enit]

			ldi
			ldi
	#endasm
}
