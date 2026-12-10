// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// The title screen. You can change it. To set level to anything different
// than 0, do it here.

// Rumba: then the difficulty, 1, 2 or 3

void title_screen (void) {
	// (no sprites in the title: the CPC draws them)
	clear_sprites ();
	screen_update ();
	blackout ();

	#ifdef MODE_128K
		get_resource (TITLE_BIN, SCREEN_BUFFER);
	#else
		unpack ((unsigned int) (s_title), SCREEN_BUFFER);
	#endif
	screen_show ();
	PLAY_MUSIC (MUSIC_TITLE);

	// Waits for the player to choose the controls (keyboard or joystick),
	// with the title tune
	select_controller ();
	wait_no_key ();

	screen_update ();
	blackout ();

	#ifdef CPC
		// 1 and 2 are KEY_AUX3 and KEY_AUX4 (the title screen); 3 (row 7,
		// bit 2) goes in KEY_AUX1
		#asm
				ld  hl, 0x4702
				ld  (cpc_KeysData + 12 + 16), hl
		#endasm
	#endif

	PLAY_MUSIC (8);
	difficulty = 255;
	while (difficulty == 255) {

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

	rumba_sfx (6);
	cortina ();
	screen_update ();
	blackout ();
	STOP_SOUND();
}
