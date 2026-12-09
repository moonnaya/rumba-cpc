// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// select_controller.h - Amstrad CPC: the title screen waits for KEY_AUX3
// (keyboard: def_keys, my/config.h) or KEY_AUX4 (joystick: def_keys_joy)
// while the title tune plays, and puts those keys in cpc_KeysData.

void select_controller (void) {
	PLAY_MUSIC (MUSIC_TITLE);

	while (1) {
		if (cpc_TestKey (KEY_AUX3)) {
			_gp_gen = def_keys;
			is_joystick = 0;
			break;
		}

		if (cpc_TestKey (KEY_AUX4)) {
			_gp_gen = def_keys_joy;
			is_joystick = 1;
			break;
		}
	}

	STOP_SOUND ();

	// Copy keys to extern
	#asm
		._copy_keys_to_extern
			ld  hl, (__gp_gen)
			ld  de, cpc_KeysData + 12
			ld  bc, 24
			ldir
	#endasm
}
