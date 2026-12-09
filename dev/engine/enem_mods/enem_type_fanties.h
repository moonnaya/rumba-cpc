// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// The almighty fanties!

// Positions and speeds: 16 bits, 10.6 fixed point (pixels << 6). In assembly
// (the C, with ints, was big): the same as it did, step by step.

#ifdef FANTIES_TYPE_HOMING
	rda = FANTIES_SIGHT_DISTANCE;			// A constant or a variable
#endif

#asm
		ld  a, 1
		ld  (_active), a

		// Copy from arrays as fast as possible:
		ld  a, (_enit)
		sla a
		ld  c, a
		ld  b, 0

		ld  hl, _en_an_x
		add hl, bc
		ld  e, (hl)
		inc hl
		ld  d, (hl)
		ld  (__en_an_x), de

		ld  hl, _en_an_y
		add hl, bc
		ld  e, (hl)
		inc hl
		ld  d, (hl)
		ld  (__en_an_y), de

		ld  hl, _en_an_vx
		add hl, bc
		ld  e, (hl)
		inc hl
		ld  d, (hl)
		ld  (__en_an_vx), de

		ld  hl, _en_an_vy
		add hl, bc
		ld  e, (hl)
		inc hl
		ld  d, (hl)
		ld  (__en_an_vy), de

		// cx2 = _en_x = _en_an_x >> 6; cy2 = _en_y = _en_an_y >> 6
		call _fanties_pixels
		ld  (_cx2), a
		ld  a, c
		ld  (_cy2), a

	#ifdef FANTIES_TYPE_HOMING
			// rdd = distance: rdx + rdy - rdn / 2 - rdn / 4 + rdn / 16, with
			// rdx = abs (cx2 - gpx), rdy = abs (cy2 - gpy), rdn the smaller
			// (8 bits, as the C did)
			ld  a, (_gpx)
			ld  b, a
			ld  a, (_cx2)
			sub b
			jr  nc, fanties_dx
			neg
		.fanties_dx
			ld  b, a

			ld  a, (_gpy)
			ld  c, a
			ld  a, (_cy2)
			sub c
			jr  nc, fanties_dy
			neg
		.fanties_dy
			ld  c, a

			ld  a, b
			cp  c
			jr  c, fanties_dn
			ld  a, c
		.fanties_dn
			ld  d, a				// D = rdn
			ld  a, b
			add c
			ld  e, a				// E = rdx + rdy
			ld  a, d
			srl a
			ld  b, a				// B = rdn / 2
			srl a
			ld  c, a				// C = rdn / 4
			srl a
			srl a					// A = rdn / 16
			add e
			sub b
			sub c
			ld  (_rdd), a

			// Seen? C = 255 if rdd > FANTIES_SIGHT_DISTANCE (out of sight), 0 if not
			ld  c, a
			ld  a, (_rda)
			cp  c
			sbc a, a
			ld  c, a

			ld  a, (_enit)
			ld  e, a
			ld  d, 0
			ld  hl, _en_an_state
			add hl, de
			ld  a, (hl)
			or  a
			jr  z, fanties_idle
			dec a
			jr  z, fanties_pursuing
			dec a
			jp  nz, fanties_moved

			// TYPE_6_RETREATING: back to (_en_x1, _en_y1), 48 a frame. Seen: pursue
			push hl
			ld  a, (__en_x)
			ld  b, a
			ld  a, (__en_x1)
			ld  hl, (__en_an_x)
			call _fanties_back
			ld  (__en_an_x), hl

			ld  a, (__en_y)
			ld  b, a
			ld  a, (__en_y1)
			ld  hl, (__en_an_y)
			call _fanties_back
			ld  (__en_an_y), hl
			pop hl

		.fanties_idle
			inc c
			jr  z, fanties_moved
			ld  (hl), TYPE_6_PURSUING
			jr  fanties_moved

		.fanties_pursuing
			inc c
			jr  nz, fanties_chase

			// Out of sight: stop and go back
			ld  (hl), TYPE_6_RETREATING
			ld  hl, 0
			ld  (__en_an_vx), hl
			ld  (__en_an_vy), hl
			jr  fanties_moved

		.fanties_chase
	#endif

		// _en_an_vx = limit (_en_an_vx + addsign (p_x - _en_an_x, FANTIES_A), -FANTIES_MAX_V, FANTIES_MAX_V)
		ld  hl, (_p_x)
		ld  de, (__en_an_x)
		ld  bc, (__en_an_vx)
		call _fanties_accel
		ld  (__en_an_vx), hl

		// The same in Y
		ld  hl, (_p_y)
		ld  de, (__en_an_y)
		ld  bc, (__en_an_vy)
		call _fanties_accel
		ld  (__en_an_vy), hl

		// _en_an_x = limit (_en_an_x + _en_an_vx, 0, 224 << 6)
		ld  hl, (__en_an_x)
		ld  de, (__en_an_vx)
		add hl, de
		ld  bc, 224 * 64
		call _fanties_limit0
		ld  (__en_an_x), hl

		// _en_an_y = limit (_en_an_y + _en_an_vy, 0, 144 << 6)
		ld  hl, (__en_an_y)
		ld  de, (__en_an_vy)
		add hl, de
		ld  bc, 144 * 64
		call _fanties_limit0
		ld  (__en_an_y), hl

	.fanties_moved
		// _en_x = _en_an_x >> 6; _en_y = _en_an_y >> 6
		call _fanties_pixels

	#ifdef FANTIES_TYPE_HOMING
			// Back home: idle
			ld  a, (_enit)
			ld  e, a
			ld  d, 0
			ld  hl, _en_an_state
			add hl, de
			ld  a, (hl)
			cp  TYPE_6_RETREATING
			jr  nz, fanties_home_done
			ld  a, (__en_x1)
			ld  b, a
			ld  a, (__en_x)
			cp  b
			jr  nz, fanties_home_done
			ld  a, (__en_y1)
			ld  b, a
			ld  a, (__en_y)
			cp  b
			jr  nz, fanties_home_done
			ld  (hl), TYPE_6_IDLE
		.fanties_home_done
	#endif

		// Update arrays as fast as possible:
		ld  a, (_enit)
		sla a
		ld  c, a
		ld  b, 0

		ld  hl, _en_an_x
		add hl, bc
		ld  de, (__en_an_x)
		ld  (hl), e
		inc hl
		ld  (hl), d

		ld  hl, _en_an_y
		add hl, bc
		ld  de, (__en_an_y)
		ld  (hl), e
		inc hl
		ld  (hl), d

		ld  hl, _en_an_vx
		add hl, bc
		ld  de, (__en_an_vx)
		ld  (hl), e
		inc hl
		ld  (hl), d

		ld  hl, _en_an_vy
		add hl, bc
		ld  de, (__en_an_vy)
		ld  (hl), e
		inc hl
		ld  (hl), d
#endasm
