// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// c_levels.h - The level's data to its place (engine/levels.h)

void prepare_level (void) {
	level_p = &levels [level];

	#ifdef MODE_128K
		// The level bundle: header, map, bolts, tiles, enemies, hotspots,
		// behaviours and sprites, from the extra RAM
		get_resource (level_p->resource_id, (unsigned int) (level_data));
	#else
		// Each piece, where the bundle would have put it
		unpack ((unsigned int) level_p->c_map_bolts, (unsigned int) (mapa));
		#ifdef CPC
			unpack ((unsigned int) level_p->c_tileset, (unsigned int) (tspatterns));
		#else
			unpack ((unsigned int) level_p->c_tileset, (unsigned int) (tileset));
		#endif
		unpack ((unsigned int) level_p->c_enems_hotspots, (unsigned int) (malotes));
		unpack ((unsigned int) level_p->c_behs, (unsigned int) (behs));
		unpack ((unsigned int) level_p->c_sprites, (unsigned int) (sprites));

		// The header: map_w... enems_life (8 bytes)
		#asm
				ld  hl, (_level_p)
				ld  de, _level_data
				ld  bc, 8
				ldir
		#endasm
	#endif

	#ifdef ACTIVATE_SCRIPTING
		if (script_result != 3)
	#else
		if (warp_to_level == 0)
	#endif
	{
		n_pant = level_data.scr_ini;
		gpx = level_data.ini_x << 4; p_x = gpx << 6;
		gpy = level_data.ini_y << 4; p_y = gpy << 6;
	}

	#ifdef ACTIVATE_SCRIPTING
		// The level's scripts (script.spt: one END_OF_LEVEL per level)
		#ifdef MODE_128K
			main_script_offset = 0xC000 + level_p->script_offset;
		#else
			main_script_offset = (int) (main_script) + level_p->script_offset;
		#endif
	#endif
}
