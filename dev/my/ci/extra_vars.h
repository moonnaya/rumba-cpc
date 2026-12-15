// Rumba (MTE MK1 v5): the variables of the game

unsigned char player_direction = 0;

// control azulejos
unsigned char tile;
unsigned char p_txp = 0;
unsigned char p_typ = 0;
unsigned char change_tile = 0;

// acciones 
unsigned char action = 0;  //0: nothing, 1 aspire, 2 wash

unsigned char _en_direction = 1;

#define MUSIC_ENDING 10
// energia
unsigned char battery = 0;
unsigned char water_level = 0;
unsigned char cont_down_battery = 0;
unsigned char cont_down_water = 0;
unsigned char is_charging = 0;
unsigned char is_filling = 0;
unsigned char cont_charge_battery = 0;
unsigned char cont_filling_water = 0;
unsigned char has_rag = 0;  //0: no tiene, 1: tiene, 2: usado



//perros
// z88dk 1.10 has no two-dimensional arrays, and arrays of structs cost a
// multiplication on each access: a table per field instead.

// The paths of the dogs: the points of each (in tiles), one after the other, each
// path ending with 255; dogs_path [n]: where the path of dog n starts
unsigned char dogs_path [] = {0, 7, 14, 24, 33, 43, 55, 65, 78, 91, 101, 114, 126, 138, 151, 164, 178, 189, 201, 211, 221, 233};
unsigned char dogs_path_x [] = {
	2, 13, 13, 3, 3, 2, 255,
	13, 13, 3, 3, 13, 13, 255,
	2, 13, 13, 1, 1, 1, 5, 5, 2, 255,
	13, 13, 1, 1, 5, 5, 13, 13, 255,
	12, 2, 2, 5, 5, 11, 3, 3, 12, 255,
	13, 13, 1, 1, 4, 4, 7, 7, 7, 13, 13, 255,
	13, 8, 8, 12, 1, 7, 7, 2, 13, 255,
	3, 11, 11, 5, 5, 2, 2, 3, 3, 4, 4, 3, 255,
	2, 5, 5, 9, 9, 11, 11, 3, 3, 5, 5, 2, 255,
	13, 13, 12, 12, 11, 11, 12, 12, 13, 255,
	1, 13, 13, 11, 11, 8, 8, 5, 5, 2, 2, 1, 255,
	10, 10, 13, 13, 3, 3, 1, 1, 2, 2, 10, 255,
	13, 3, 3, 5, 5, 11, 11, 9, 9, 1, 13, 255,
	13, 2, 2, 8, 8, 12, 12, 2, 2, 6, 6, 13, 255,
	12, 1, 1, 4, 4, 8, 8, 10, 10, 12, 12, 12, 255,
	12, 3, 3, 13, 13, 1, 3, 3, 13, 13, 3, 3, 12, 255,
	1, 1, 13, 13, 9, 9, 5, 5, 1, 1, 255,
	12, 1, 1, 10, 10, 1, 13, 13, 1, 1, 12, 255,
	13, 13, 12, 12, 14, 14, 12, 12, 13, 255,
	13, 6, 6, 1, 1, 7, 7, 13, 13, 255,
	13, 2, 2, 5, 5, 9, 9, 12, 12, 13, 13, 255,
	9, 9, 9, 255
};
unsigned char dogs_path_y [] = {
	4, 4, 7, 7, 4, 4, 255,
	3, 6, 6, 5, 5, 3, 255,
	2, 2, 5, 5, 3, 5, 5, 2, 2, 255,
	4, 5, 5, 6, 6, 2, 2, 4, 255,
	6, 6, 3, 3, 4, 4, 4, 6, 6, 255,
	2, 6, 6, 4, 4, 6, 6, 3, 6, 6, 2, 255,
	7, 7, 2, 2, 2, 2, 7, 7, 7, 255,
	7, 7, 3, 3, 4, 4, 3, 3, 4, 4, 7, 7, 255,
	4, 4, 3, 3, 6, 6, 3, 3, 6, 6, 4, 4, 255,
	2, 7, 7, 5, 5, 4, 4, 2, 2, 255,
	4, 4, 6, 6, 7, 7, 3, 3, 7, 7, 4, 4, 255,
	7, 5, 5, 3, 3, 4, 4, 6, 6, 7, 7, 255,
	7, 7, 2, 2, 7, 7, 2, 2, 7, 7, 7, 255,
	4, 4, 5, 5, 7, 7, 4, 4, 2, 2, 4, 4, 255,
	7, 7, 2, 2, 7, 7, 2, 2, 7, 7, 2, 7, 255,
	8, 8, 3, 3, 2, 2, 2, 7, 7, 2, 2, 8, 8, 255,
	3, 4, 4, 6, 6, 2, 2, 8, 8, 3, 255,
	2, 2, 5, 5, 8, 8, 8, 5, 5, 2, 2, 255,
	2, 7, 7, 5, 5, 4, 4, 2, 2, 255,
	7, 7, 5, 5, 4, 4, 2, 2, 7, 255,
	6, 6, 2, 2, 7, 7, 2, 2, 7, 7, 6, 255,
	4, 8, 4, 255
};

// Each dog: how long it sleeps and waits (in frames), and its chances (of
// 100) of peeing, pooing and dirtying a tile
unsigned char dogs_time_sleeping [] = {150, 150, 130, 120, 120, 120, 100, 100, 100, 100, 80, 80, 75, 75, 70, 70, 60, 60, 0, 30, 30, 60};
unsigned char dogs_time_waiting [] = {100, 100, 90, 90, 90, 90, 90, 80, 120, 70, 60, 50, 50, 50, 45, 60, 40, 40, 0, 30, 20, 40};
unsigned char dogs_pee [] = {3, 2, 4, 1, 4, 4, 0, 4, 2, 2, 4, 4, 4, 4, 3, 1, 2, 2, 0, 2, 3, 0};
unsigned char dogs_poo [] = {3, 0, 1, 2, 2, 4, 4, 4, 2, 2, 1, 2, 3, 3, 4, 2, 2, 2, 0, 2, 3, 2};
unsigned char dogs_dirty [] = {46, 46, 56, 58, 60, 60, 64, 56, 66, 66, 70, 70, 68, 74, 74, 68, 66, 66, 150, 75, 85, 66};

// The dog of this screen (respawn_level loads it)
unsigned char *dog_path_x, *dog_path_y;
unsigned char dog_coords_index = 0;
unsigned char dog_target_x, dog_target_y, dog_t_x, dog_t_y;
unsigned char dog_time_sleeping, dog_time_waiting, dog_pee, dog_poo, dog_dirty;
unsigned char dog_status, dog_current_time_sleep, dog_current_time_waiting;
unsigned char dog_last_x, dog_last_y;

unsigned char shit_tile_acum = 0;
unsigned char lifes = 3;


//levels
// Each stage (n_pant): the level is n_pant / 5 + 1 and the stage n_pant % 5 + 1;
// the percentage to clean, the time, the battery, the water, where the
// player starts (in tiles) and its dog (255: none)
unsigned char level_percentaje_to_completed [] = {80, 60, 60, 60, 70, 80, 75, 80, 75, 70, 75, 75, 75, 83, 83, 84, 84, 76, 85, 85, 75, 93, 75, 73, 80, 90, 83, 76, 78, 78};
unsigned char level_time [] = {15, 20, 30, 15, 90, 30, 60, 50, 55, 60, 45, 50, 50, 28, 50, 50, 48, 60, 70, 50, 60, 40, 50, 50, 40, 40, 55, 30, 60, 80};
unsigned char level_battery [] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 50, 50, 100, 100, 100, 100, 100, 85, 100, 100, 100, 100, 70, 60, 50, 100, 70, 80};
unsigned char level_water_level [] = {50, 50, 50, 100, 100, 50, 50, 50, 100, 70, 30, 50, 50, 50, 100, 100, 50, 60, 50, 50, 70, 0, 50, 100, 30, 40, 30, 30, 50, 40};
unsigned char level_player_x [] = {4, 5, 2, 11, 11, 5, 13, 1, 11, 5, 1, 5, 7, 13, 2, 10, 1, 1, 6, 1, 3, 11, 9, 13, 13, 2, 12, 6, 13, 9};
unsigned char level_player_y [] = {4, 5, 5, 3, 3, 6, 4, 6, 2, 3, 2, 5, 3, 6, 1, 3, 4, 3, 7, 2, 6, 8, 7, 8, 8, 6, 3, 2, 2, 7};
unsigned char level_dog [] = {255, 255, 255, 255, 0, 1, 2, 3, 4, 5, 6, 7, 8, 255, 9, 10, 11, 12, 13, 14, 15, 21, 16, 17, 255, 255, 255, 18, 19, 20};
unsigned char tiles_to_clean_level = 0;
unsigned char total_perfect = 0;

// tiempo
unsigned char cuentafaps = 0;
unsigned char segundos = 0;
unsigned char cont_change_action = 0;
unsigned char percentaje_done = 0;
unsigned char percentaje_penalties = 0;

// menu y dificultad
unsigned char show_menu = 1;
unsigned char difficulty = 0;		// 0, 1, 2 (255: still choosing)
unsigned char color_diff = 3;
unsigned char fade;					// draw_level_text_start: 8 to 1

// Los efectos: rumba_sfx (n). The beeper of the engine (48K) has 10 of them (0 to 9):
// 10 to 13 are some of those
#ifdef SOUND_BEEPER
	unsigned char sfx_beeper [] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 7, 4, 9, 8};
	#define rumba_sfx(n)		PLAY_SOUND (sfx_beeper [n])
#else
	#define rumba_sfx(n)		PLAY_SOUND (n)
#endif

// The waits of the game were made for the 48K, where espera_activa counts
// in a busy loop (a unit is about a fifth of a frame); elsewhere it counts
// frames
#if defined (CPC) || defined (MODE_128K)
	#define rumba_wait(n)	espera_activa ((n) < 5 ? 1 : (n) / 5)
#else
	#define rumba_wait(n)	espera_activa (n)
#endif