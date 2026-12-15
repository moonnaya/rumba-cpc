// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// The title screen. You can change it. To set level to anything different
// than 0, do it here.

// Rumba: then the difficulty, 1, 2 or 3

#ifdef CPC
	// The animation of the difficulty menu: the dog goes from left to right
	// with the vacuum cleaner behind it, they leave, and come back from right
	// to left in the opposite order (first the vacuum, then the dog). They are
	// two of the software sprites of the enemies (0 and 1), which are free
	// here. The sprites can not be clipped, so at the edges they pop in and
	// out: x is in CPC pixels, 0 to 120 (the screen is 128 wide, a cell 8).

	#define MENU_ANIM_Y		96		// Screen line (below the options)
	#define MENU_ANIM_GAP	10		// Pixels between the leader and the follower
	#define MENU_ANIM_RUN	131		// Steps of a crossing (120 + GAP + 1)
	#define MENU_ANIM_WAIT	30		// Steps with nobody on the screen

	unsigned int menu_anim_t;

	// Sprite n (0, 1) shows the cell at x, or nothing if x is 255
	void menu_sprite (unsigned char n, unsigned char cell, unsigned char x) {
		if (x == 255) {
			sp_sw [SP_ENEMS_BASE + n].sp0 = (int) (SPRFR_EMPTY);
		} else {
			// The draw routines of the cell
			enit = n;
			en_an_base_frame [n] = cell;
			enems_sprite_setup ();

			sp_sw [SP_ENEMS_BASE + n].cx = x;
			sp_sw [SP_ENEMS_BASE + n].cy = MENU_ANIM_Y;
			sp_sw [SP_ENEMS_BASE + n].sp0 = (int) (sm_sprptr [cell]);
		}
	}

	// One step of the animation, and the screen update
	void menu_anim_step (void) {
		unsigned int t;
		unsigned char f, dx, vx;

		t = menu_anim_t;
		f = (t >> 2) & 1;		// Walking frame
		dx = 255;				// The dog's x
		vx = 255;				// The vacuum cleaner's x

		if (t < MENU_ANIM_RUN) {
			// Left to right: the dog leads
			if (t <= 120) {
				dx = t;
			}
			if (t >= MENU_ANIM_GAP && t - MENU_ANIM_GAP <= 120) {
				vx = t - MENU_ANIM_GAP;
			}
			menu_sprite (0, 10 + f, dx);	// The dog facing right: cells 10, 11
			menu_sprite (1, f, vx);			// The vacuum facing right: cells 0, 1
		} else if (t >= MENU_ANIM_RUN + MENU_ANIM_WAIT && t < 2 * MENU_ANIM_RUN + MENU_ANIM_WAIT) {
			// Right to left: the vacuum cleaner leads
			t -= MENU_ANIM_RUN + MENU_ANIM_WAIT;
			if (t <= 120) {
				vx = 120 - t;
			}
			if (t >= MENU_ANIM_GAP && t - MENU_ANIM_GAP <= 120) {
				dx = 120 - (t - MENU_ANIM_GAP);
			}
			menu_sprite (0, 8 + f, dx);		// The dog facing left: cells 8, 9
			menu_sprite (1, 2 + f, vx);		// The vacuum facing left: cells 2, 3
		} else {
			menu_sprite (0, 10, 255);
			menu_sprite (1, 0, 255);
		}

		screen_update ();

		menu_anim_t ++;
		if (menu_anim_t == 2 * (MENU_ANIM_RUN + MENU_ANIM_WAIT)) {
			menu_anim_t = 0;
		}
	}
#endif

void title_screen (void) {
	// (no sprites in the title: the CPC draws them)
	clear_sprites ();
	screen_update ();
	blackout ();

	for (gpit = 0; gpit < SW_SPRITES_ALL; gpit ++) {
    sp_sw [gpit].ox = 0;               // en bytes (2 píxeles)
    sp_sw [gpit].oy = MENU_ANIM_Y;     // en líneas
}
	#ifdef MODE_128K
		get_resource (TITLE_BIN, SCREEN_BUFFER);
	#else
		unpack ((unsigned int) (s_title), SCREEN_BUFFER);
	#endif
	screen_show ();
	PLAY_MUSIC(MUSIC_TITLE);

	// Waits for the player to choose the controls (keyboard or joystick),
	// with the title tune
	select_controller ();
	wait_no_key ();

	screen_update ();
	blackout ();
	clear_sprites();
	#ifdef CPC
		// 1 and 2 are KEY_AUX3 and KEY_AUX4 (the title screen); 3 (row 7,
		// bit 2) goes in KEY_AUX1
		#asm
				ld  hl, 0x4702
				ld  (cpc_KeysData + 12 + 16), hl
		#endasm
	#endif

	// The difficulty menu has its own tune (select_controller stopped the
	// title one)
	#ifdef MUSIC_MENU
		PLAY_MUSIC (MUSIC_MENU);
	#endif

	#ifdef CPC
		menu_anim_t = 0;
	#endif

	PLAY_MUSIC(8);
	difficulty = 255;
	while (difficulty == 255) {
		if (color_diff > 7) {
			color_diff = 1;
		}

		_x = 10; _y = 9; _t = color_diff;
		_gp_gen = "1  EASY   ";
		print_str ();
		_x = 10; _y = 10; _t = color_diff;
		_gp_gen = "2  NORMAL ";
		print_str ();
		_x = 10; _y = 11; _t = color_diff;
		_gp_gen = "3  WOF WOF ";
		print_str ();

		screen_update ();
		color_diff ++;

		// A little wait, reading the keys (espera_activa would wait for
		// them to be released first)
		rdn = 5;
		do {
			#if defined (CPC)
				#asm
						halt
						halt
						halt
						halt
						halt
						halt
				#endasm
				//menu_anim_step ();
				if (key_pressed (KEY_AUX3)) {
					difficulty = 0;
				} else if (key_pressed (KEY_AUX4)) {
					difficulty = 1;
				} else if (key_pressed (KEY_AUX1)) {
					difficulty = 2;
				}
			#else
				#ifdef MODE_128K
					#asm
							halt
					#endasm
				#else
					gpjt = 250; do { gpit = 1; } while (-- gpjt);
				#endif
				gpjt = any_key ();
				if (gpjt == '1') {
					difficulty = 0;
				} else if (gpjt == '2') {
					difficulty = 1;
				} else if (gpjt == '3') {
					difficulty = 2;
				}
			#endif
		} while (-- rdn && difficulty == 255);
	}

	// The animation sprites out, before the curtain
	#ifdef CPC
		clear_sprites ();
		screen_update ();
	#endif

	rumba_sfx (6);
	cortina ();
	screen_update ();
	blackout ();
}