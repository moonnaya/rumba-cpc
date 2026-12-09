// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// This code is used to display the "new level" screen. You can customize it for your game:

{
	blackout_area ();

	level_str [6] = 48 + (level + 1) / 10;
	level_str [7] = 48 + (level + 1) % 10;
	_x = 12; _y = 12; _t = 71; _gp_gen = level_str; print_str ();
	screen_update ();
	PLAY_SOUND (SFX_START);

	espera_activa (100);
}
