// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// mainloop.h
// Churrera copyleft 2011 by The Mojon Twins.

void main (void) {

	#ifdef CPC
		#include "cpc/machine_init.h"
	#else
		#include "speccy/machine_init.h"
	#endif
	game_ending();

	while (1) {
		#ifdef ACTIVATE_SCRIPTING
			#ifndef MODE_128K
				main_script_offset = (int) (main_script);
			#else
				#ifndef COMPRESSED_LEVELS
					// The scripts are at the start of RAM page SCRIPT_PAGE
					main_script_offset = 0xC000;
				#endif
			#endif
		#endif

		level = 0;

		// Here the title screen

		title_screen ();

		#ifdef ENABLE_CHECKPOINTS
			sg_submenu ();
		#endif

		#include "my/ci/before_game.h"

		#ifdef NO_RESET_STATS
			p_objs = 0;
			p_keys = 0;
			p_killed = 0;
			#ifdef MAX_AMMO
				#ifdef INITIAL_AMMO
					p_ammo = INITIAL_AMMO;
				#else
					p_ammo = MAX_AMMO;
				#endif
			#endif
		#endif

		#ifdef COMPRESSED_LEVELS
			silent_level = 0;

			#ifdef ENABLE_CHECKPOINTS
				if (sg_do_load) {
					level = sg_level;
				} else {
					level = 0;
				}
			#endif

			#ifndef REFILL_ME
				p_life = PLAYER_LIFE;
			#endif

			#ifdef ACTIVATE_SCRIPTING
				script_result = 0;
			#else
				warp_to_level = 0;
			#endif

			while (1)
		#endif

			{
			#ifdef COMPRESSED_LEVELS
				if (silent_level == 0) {
					#include "my/level_screen.h"
				}

				silent_level = 0;

				prepare_level ();
			#endif

			#ifndef DIRECT_TO_PLAY
				// Clear screen and show game frame
				cortina ();
				screen_update ();
				#ifdef MODE_128K
					// Resource 1 = marco.bin
					get_resource (MARCO_BIN, SCREEN_BUFFER);
				#else
					unpack ((unsigned int) (s_marco), SCREEN_BUFFER);
				#endif
				screen_show ();
			#endif

			// Let's do it.
			#include "mainloop/game_loop.h"

			#ifdef COMPRESSED_LEVELS
				if (success) {
					if (silent_level == 0) {
						zone_clear ();
					}

					#ifdef ACTIVATE_SCRIPTING
						if (script_result != 3)
					#else
							if (warp_to_level == 0)
					#endif
						{
						level ++;
					}

					if (level >= MAX_LEVELS
					#ifdef ACTIVATE_SCRIPTING
							|| script_result == 4
					#endif
						) {
						game_ending ();
						break;
					}
				} else {
					#if defined(TIMER_ENABLE) && defined(TIMER_GAMEOVER_0) && defined(SHOW_TIMER_OVER)
						if (timer_zero) {
							time_over ();
						} else {
							game_over ();
						}
					#else
						game_over ();
					#endif

					#include "my/ci/after_game_over.h"

					#ifdef HAS_MUSIC
						STOP_SOUND ();
					#endif
					break;
				}
			#else
				if (success) {
					game_ending ();
				} else {
					game_over ();
					#include "my/ci/after_game_over.h"
				}
			#endif

			#if !defined (DIRECT_TO_PLAY) || !defined (COMPRESSED_LEVELS)
				cortina ();
			#endif
		}

		clear_sprites ();

		#include "my/ci/after_game.h"
	}
}
