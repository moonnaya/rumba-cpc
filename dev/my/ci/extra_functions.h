// Rumba (MTE MK1 v5): the functions of the game. They were in engine.h; here
// they work on the ZX Spectrum and on the CPC (print_at_inv, screen_update,
// PLAY_SOUND). On the CPC the text has one colour: _n and _t are ignored.

void print_number_wan (void);
void draw_percent_level (void);
void draw_battery_level (void);
void draw_watter_level (void);
void draw_action (void);
void draw_rag_status (unsigned char color);
void animate_overlay (void);

// Two digits (_t) at (_x, _y), colour _n
void print_number_wan (void) {
	rda = 16 + (_t / 10); rdb = 16 + (_t % 10);
	rdx = _x; rdy = _y;
	print_at_inv (rdy, rdx, _n, rda);
	print_at_inv (rdy, rdx + 1, _n, rdb);
}

// perros

unsigned char isDogInTarget (void) {
	if (_en_x == dog_target_x && _en_y == dog_target_y) {
		return 1;
	}
	return 0;
}

// The dog's cells in the spriteset. On the CPC sprites.bin has the vacuum
// cleaner in cells 0-7 (the player) and the dog in 8-15
// (GENERAL_ENEMS_BASE_CELL), so the dog's frames (left 0, right 2, up 4,
// down 6) are relative to that. The ZX Spectrum keeps them as they were.
#ifdef CPC
	#define DOG_BASE_CELL	GENERAL_ENEMS_BASE_CELL
#else
	#define DOG_BASE_CELL	0
#endif

void move_dog (void) {
	if (_en_x < dog_target_x) {
		_en_direction = 1;
		_en_x ++;
		en_an_base_frame [enit] = DOG_BASE_CELL + 2;
	} else if (_en_x > dog_target_x) {
		_en_direction = 2;
		_en_x --;
		en_an_base_frame [enit] = DOG_BASE_CELL + 0;
	} else if (_en_y > dog_target_y) {
		_en_direction = 4;
		_en_y --;
		en_an_base_frame [enit] = DOG_BASE_CELL + 4;
	} else if (_en_y < dog_target_y) {
		_en_direction = 3;
		_en_y ++;
		en_an_base_frame [enit] = DOG_BASE_CELL + 6;
	}
}

void dog_sleep (void) {
	_en_x = 255;
	_en_y = 255;
	move_dog ();
	_x = dog_path_x [0];
	_y = dog_path_y [0];
	_t = 11;
	_n = 8;
	update_tile ();
}

void dirty (unsigned char percentaje) {
	rdx = _en_x >> 4;
	rdy = _en_y >> 4;
	_x = rdx;
	_y = rdy;
	_n = 0;

	rda = rand () % 100;
	if (rda < percentaje) {
		tile = qtile (rdx, rdy);
		if (rda < dog_pee) {
			dog_status = 3;
		} else if (rda < dog_poo) {
			dog_status = 4;
		} else if (tile == 0) {
			_t = 2;
			update_tile ();
		} else if (tile == 2) {
			_t = 3;
			update_tile ();
		}
	}
}

void ooops (unsigned char tile) {
	_x = _en_x >> 4;
	_y = _en_y >> 4;
	_t = tile;
	_n = 0;
	update_tile ();
}

void update_dog_target (void) {
	if (dog_path_x [dog_coords_index] == 255) {
		dog_status = 0;
		dog_current_time_sleep = 0;
		return;
	}
	dog_target_x = dog_path_x [dog_coords_index] << 4;
	dog_target_y = dog_path_y [dog_coords_index] << 4;
	dog_coords_index ++;
}

// El marcador

// The bars, animated with characters of the font (not tiles): the water
// alternates the characters 61 to 63, and the battery the 59 and 60
void animate_overlay (void) {
	rdb = water_level / 10;
	for (rdn = 0; rdn < rdb; rdn ++) {
		print_at_inv (22, 1 + rdn, 15, 61 + (rand () % 3));
	}

	rdb = battery / 10;
	for (rdn = 0; rdn < rdb; rdn ++) {
		print_at_inv (22, 21 + rdn, 6, 59 + (rand () & 1));
	}
}

void calculate_percent_clean (void) {
	rdc = 0;
	for (rda = 0; rda < 150; rda ++) {
		if (map_buff [rda] == 0) {
			rdc ++;
		}
	}
	percentaje_done = (rdc * 100) / tiles_to_clean_level;
}

void calculate_penalties (void) {
	for (rda = 0; rda < 150; rda ++) {
		rdb = map_buff [rda];
		if (rdb == 3) {
			percentaje_penalties += 1;
		}
		if (rdb == 42 || rdb == 20) {
			percentaje_penalties += 4;
		}
		if (rdb == 1) {
			percentaje_penalties += 12;
		}
	}
}

void draw_percent_level (void) {
	calculate_percent_clean ();

	_x = 7;
	_y = 0;
	_t = percentaje_done;

	if (percentaje_done >= 100) {
		_x = 7; _y = 0; _t = _n;
		_gp_gen = "WOF";
		print_str ();
	} else {
		_n = 2;
		if (percentaje_done >= level_percentaje_to_completed [n_pant]) {
			_n = 4;
		}

		print_number_wan ();

		_x = 9; _y = 0; _t = _n;
		_gp_gen = "@";
		print_str ();
	}
}

void update_time (void) {
	cuentafaps ++; if (cuentafaps == 25) { cuentafaps = 0; segundos --; }
	_x = 28;
	_y = 0;
	_t = segundos;
	_n = 3;
	print_number_wan ();
}

// The battery: character 59, one per 10%
void draw_battery_level (void) {
	rda = battery / 10;
	for (rdb = 0; rdb < rda; rdb ++) {
		print_at_inv (22, 21 + rdb, 6, 59);
	}

	rda = 10 - rda;
	for (rdb = 0; rdb < rda; rdb ++) {
		print_at_inv (22, 30 - rdb, 0, 0);
	}
}

void draw_watter_level (void) {
	rda = 10 - (water_level / 10);
	for (rdb = 0; rdb < rda; rdb ++) {
		print_at_inv (22, 10 - rdb, 0, 0);
	}
}

void draw_action (void) {
	_x = 15;
	_y = 22;
	if (action == 1) {
		_t = 43;
	}
	if (action == 2) {
		_t = 44;
	}
	draw_coloured_tile ();
	invalidate_tile ();
}

void draw_rag_status (unsigned char color) {
	#ifdef CPC
		// The CPC font has the colour baked in the glyph (there is no ink):
		// 0 nothing (blank), 7 white, 2 red, 6 yellow. The glyphs are
		// ';' white, '<' red and '=' yellow (gfx/cpc/font.png).
		if (color == 0) _gp_gen = " ";
		else if (color == 2) _gp_gen = "<";
		else if (color == 6) _gp_gen = "=";
		else _gp_gen = ";";
	#else
		_gp_gen = ";";
	#endif
	_n = color; _x = 13; _y = 22; _t = _n;
	print_str ();
	screen_update ();
}

// Las pantallas de nivel

// The curtain: tiles are cleared one by one (row by row) and the screen is
// updated every CLEAR_GAMEZONE_STEP tiles: 1 = every tile, 5 = 30 updates,
// 15 = a row at a time. On the CPC the updates in the curtain skip the
// sprites (they are already cleared when the curtain runs), which is cheaper.
#ifndef CLEAR_GAMEZONE_STEP
	#define CLEAR_GAMEZONE_STEP	1
#endif

#ifdef CPC
	#define curtain_update()	screen_update_nosprites ()
#else
	#define curtain_update()	screen_update ()
#endif

void clear_gamezone (void) {
	unsigned char n_upd;

	n_upd = 0;
	for (rda = 0; rda < 10; rda ++) {
		for (rdb = 0; rdb < 15; rdb ++) {
			_x = rdb;
			_y = rda;
			_t = 0;
			draw_invalidate_coloured_tile_gamearea ();
			n_upd ++;
			if (n_upd == CLEAR_GAMEZONE_STEP) {
				n_upd = 0;
				curtain_update ();
			}
		}
	}
	screen_update ();
}

// A pause of n FRAMES (report_wait) that does not read the keyboard at all
// (6 halts a frame on the CPC), so it can not be cut short by a key or the
// joystick: with espera_activa () the pauses of the level report and of the
// level screen were being cut by any_key ().
#ifdef CPC
	void report_halt_frames (unsigned int frames) {
		while (frames --) {
			#asm
					halt
					halt
					halt
					halt
					halt
					halt
			#endasm
		}
	}
	#define report_wait(n)	report_halt_frames (n)
#else
	#define report_wait(n)	rumba_wait ((n) * 5)
#endif

void draw_info_end_level (void) {
	PLAY_MUSIC(7);
	#ifndef CPC
		// The player out of the screen (on the CPC, clear_sprites took it)
		#asm
				ld  ix, (_sp_player)
				ld  iy, vpClipStruct

				ld  hl, (_p_next_frame)
				ld  de, (_p_current_frame)
				or  a
				sbc hl, de
				ld  b, h
				ld  c, l

				ld  a, 255
				srl a
				srl a
				srl a
				add VIEWPORT_Y
				ld  h, a

				ld  a, 255
				srl a
				srl a
				srl a
				add VIEWPORT_X
				ld  l, a

				ld  a, 255
				and 7
				ld  d, a

				ld  a, 255
				and 7
				ld  e, a

				call SPMoveSprAbs
		#endasm
	#endif

	clear_gamezone ();
	calculate_penalties ();

	_x = 7; _y = 7; _t = 4;
	_gp_gen = "LEVEL REPORT";
	print_str ();
	screen_update ();
	rumba_sfx (5);
	report_wait (100);

	_x = 7; _y = 9; _t = 3;
	_gp_gen = "CLEAN        @";
	print_str ();
	_t = percentaje_done;
	if (percentaje_done >= 100) {
		_x = 18; _y = 9; _t = 132;
		_gp_gen = "PERFECT!";
		print_str ();
		screen_update ();
		rumba_sfx (13);
	} else {
		_x = 18; _y = 9; _n = 4;
		print_number_wan ();
		rumba_sfx (5);
	}
	screen_update ();
	report_wait (100);

	_x = 7; _y = 10; _t = 3;
	_gp_gen = "PENALTIES    @";
	print_str ();
	if (percentaje_done >= 100) {
		_x = 18; _y = 10; _t = 132;
		_gp_gen = "PERFECT!";
		total_perfect = total_perfect + 1;
		print_str ();
		screen_update ();
		rumba_sfx (13);
	} else {
		_t = percentaje_penalties;
		_x = 18; _y = 10; _n = 4;
		print_number_wan ();
		rumba_sfx (5);
	}
	screen_update ();
	report_wait (100);

	_x = 7; _y = 11; _t = 3;
	_gp_gen = "TOTAL        @";
	print_str ();

	if (percentaje_done >= 100) {
		_x = 18; _y = 11; _t = 132;
		_gp_gen = "PERFECT!";
		print_str ();
		screen_update ();
		rumba_sfx (13);
	} else {
		_t = percentaje_done - percentaje_penalties;
		if (_t >= level_percentaje_to_completed [n_pant]) {
			_n = 4;
		} else {
			_n = 2;
		}
		_x = 18; _y = 11;
		print_number_wan ();
		screen_update ();
		rumba_sfx (5);
	}
	report_wait (100);

	_x = 7; _y = 12; _t = 3;
	_gp_gen = "LIVES    ";
	print_str ();
	_t = lifes;
	_x = 18; _y = 12; _n = 2;
	print_number_wan ();
	screen_update ();
	rumba_sfx (5);
	report_wait (100);

	_x = 7; _y = 13; _t = 3;
	_gp_gen = "PERFECTS    ";
	print_str ();
	_t = total_perfect;
	_x = 18; _y = 13; _n = 4;
	print_number_wan ();
	screen_update ();
	rumba_sfx (5);
	report_wait (100);

	if (total_perfect >= 3) {
		lifes ++;
		total_perfect = 0;
		_t = lifes;
		_x = 18; _y = 12; _n = 2;
		rumba_sfx (13);
		print_number_wan ();
		screen_update ();
		_t = 0;
		_x = 18; _y = 13; _n = 4;
		print_number_wan ();
		screen_update ();
		report_wait (100);
	}

	if ((percentaje_done - percentaje_penalties) >= level_percentaje_to_completed [n_pant]) {
		_x = 7; _y = 15; _t = 132;
		_gp_gen = "GOOD JOB!";
		print_str ();
		rumba_sfx (12);
		screen_update ();
	} else {
		_t = lifes - 1;
		_x = 18; _y = 12; _n = 2;
		print_number_wan ();
		screen_update ();
		if (lifes - 1 > 0) {
			_x = 7; _y = 15; _t = 130;
			_gp_gen = "TRY AGAIN...";
			print_str ();
			rumba_sfx (11);
			screen_update ();
		}
	}
	report_wait (150);
	blackout_area ();
	screen_update ();
}

// A level starts (or starts again): its values, its dog
void respawn_level (void) {
	tiles_to_clean_level = 0;
	for (rda = 0; rda < 150; rda ++) {
		rdb = map_buff [rda];
		if (rdb == 0 || rdb == 1 || rdb == 2 || rdb == 3 || rdb == 20 || rdb == 42) {
			tiles_to_clean_level ++;
		}
	}

	percentaje_penalties = 0;
	percentaje_done = 0;
	cuentafaps = 0;
	segundos = level_time [n_pant];
	battery = level_battery [n_pant];
	water_level = level_water_level [n_pant];
	gpx = level_player_x [n_pant] << 4; p_x = gpx << FIXBITS;
	gpy = level_player_y [n_pant] << 4; p_y = gpy << FIXBITS;

	cont_down_battery = 0;
	cont_down_water = 0;
	action = 1;
	player_direction = 255;
	has_rag = 0;
	draw_rag_status (0);

	cont_charge_battery = 0;
	cont_filling_water = 0;

	p_vx = 0;
	p_vy = 0;

	shit_tile_acum = 0;

	draw_watter_level ();
	draw_battery_level ();
	animate_overlay ();
	draw_action ();

	// The dog of this screen (255: none, it takes the path of dog 0)
	dog_target_x = dog_target_y = 0;
	dog_t_x = dog_t_y = 0;
	dog_status = dog_current_time_sleep = dog_current_time_waiting = 0;
	dog_last_x = dog_last_y = 0;
	rda = level_dog [n_pant]; if (rda == 255) rda = 0;
	dog_path_x = dogs_path_x + dogs_path [rda];
	dog_path_y = dogs_path_y + dogs_path [rda];
	dog_time_sleeping = dogs_time_sleeping [rda];
	dog_time_waiting = dogs_time_waiting [rda];
	dog_pee = dogs_pee [rda] + difficulty;
	dog_poo = dogs_poo [rda] + difficulty;
	dog_dirty = dogs_dirty [rda] + (difficulty << 2);
	PLAY_MUSIC (1 + n_pant / 5);
}

// "LEVEL 1 - 1", and the percentage to clean
void draw_level_text (void) {
	blackout_area ();
	_x = 9; _y = 9; _t = 4;
	_gp_gen = "LEVEL ";
	print_str ();

	_x = 15; _y = 9; _t = n_pant / 5 + 1; _n = 4;
	print_number_wan ();

	_x = 17; _y = 9; _t = _n;
	_gp_gen = " -";
	print_str ();

	_x = 20; _y = 9; _t = n_pant % 5 + 1; _n = 4;
	print_number_wan ();

	_x = 14; _y = 11; _t = level_percentaje_to_completed [n_pant]; _n = 4;
	print_number_wan ();

	_x = 16; _y = 11; _t = _n;
	_gp_gen = "@";
	print_str ();

	screen_update ();
	PLAY_MUSIC (7);
	report_wait (150);
	blackout_area ();
	screen_update ();
}

// The same, fading out (colours 7 to 0)
void draw_level_text_start (void) {
	fade = 8;
	while (fade) {
		fade --;
		blackout_area ();
		_n = fade;
		_x = 9; _y = 9; _t = fade;
		_gp_gen = "LEVEL ";
		print_str ();

		_x = 15; _y = 9; _t = n_pant / 5 + 1;
		print_number_wan ();

		_x = 17; _y = 9; _n = fade; _t = fade;
		_gp_gen = " -";
		print_str ();

		_x = 20; _y = 9; _t = n_pant % 5 + 1;
		print_number_wan ();

		_x = 14; _y = 11; _t = level_percentaje_to_completed [n_pant];
		print_number_wan ();

		_x = 16; _y = 11; _t = fade;
		_gp_gen = "@";
		print_str ();

		screen_update ();
		rumba_wait (150);
	}
	rumba_wait (1300);

	blackout_area ();
}

#include "plugins/textbox.h"