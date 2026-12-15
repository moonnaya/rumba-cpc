// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// The ending, game over, time over, pause and zone clear screens. You can
// change them.

#ifdef SOUND_BEEPER
	void lame_sound (void) {
		gpit = 4; do {
			PLAY_SOUND (rda);
			PLAY_SOUND (rdb);
		} while (-- gpit);
		PLAY_SOUND (9);
	}
#endif

// Rumba: the ending, then the credits (my/bin/texts.bin, plugins/textbox.h)
void game_ending (void) {
	STOP_SOUND();
	screen_update ();
	blackout ();
	
	#ifdef MODE_128K
		// Resource 2 = ending
		get_resource (ENDING_BIN, SCREEN_BUFFER);
	#else
		unpack ((unsigned int) (s_ending), SCREEN_BUFFER);
	#endif
	screen_show ();
	PLAY_MUSIC (10);
	rumba_wait(1000);
	wait_no_key ();
	
	screen_update ();
	blackout ();
	textbox (0, 0);
	rumba_wait (300);
	blackout ();
	textbox (1, 0);
	rumba_wait (300);
	show_menu = 1;
	screen_update ();
	blackout ();
}

void game_over (void) {
	_x = 10; _y = 11; _t = 48; _gp_gen = spacer; print_str ();
	_x = 10; _y = 12; _t = 48; _gp_gen = (unsigned char *)("  WOF WOF!  "); print_str ();
	_x = 10; _y = 13; _t = 48; _gp_gen = spacer; print_str ();
	screen_update ();

	PLAY_MUSIC (9);

	report_wait (100);
}

#if defined(TIMER_ENABLE) && defined(SHOW_TIMER_OVER)
	void time_over (void) {
		_x = 10; _y = 11; _t = 79; _gp_gen = spacer; print_str ();
		_x = 10; _y = 12; _t = 79; _gp_gen = (unsigned char *)(" TIME'S UP! "); print_str ();
		_x = 10; _y = 13; _t = 79; _gp_gen = spacer; print_str ();
		screen_update_nosprites ();

		#ifdef SOUND_BEEPER
			rda = 1; rdb = 2;
			lame_sound ();
		#endif

		espera_activa (250);
	}
#endif

#ifdef PAUSE_ABORT
	void pause_screen (void) {
		_x = 10; _y = 11; _t = 79; _gp_gen = spacer; print_str ();
		_x = 10; _y = 12; _t = 79; _gp_gen = (unsigned char *)("   PAUSED   "); print_str ();
		_x = 10; _y = 13; _t = 79; _gp_gen = spacer; print_str ();
		screen_update_nosprites ();
	}
#endif

#ifdef COMPRESSED_LEVELS
	void zone_clear (void) {
		_x = 10; _y = 11; _t = 79; _gp_gen = spacer; print_str ();
		_x = 10; _y = 12; _t = 79; _gp_gen = (unsigned char *)(" ZONE CLEAR "); print_str ();
		_x = 10; _y = 13; _t = 79; _gp_gen = spacer; print_str ();
		screen_update_nosprites ();

		#ifdef MUSIC_SCLEAR
			PLAY_MUSIC (MUSIC_SCLEAR);
		#endif

		espera_activa (250);
	}
#endif
