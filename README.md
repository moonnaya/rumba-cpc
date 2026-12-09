# Rumba (MTE MK1 v5: ZX Spectrum 48K, 128K and Amstrad CPC)

A Churrera project: open `rumba.churrera` (File > Open), or build it from
`dev/` with the Churrera (`CHURRERA_HOME` set to its folder).

Rumba, by jfjara (code, graphics and idea: Wanflan Jara), a top-view game
on MTE MK1 v5.0: clean 30 floors with a robot vacuum before the time or the
battery run out, while the dogs dirty them. Imported into the Churrera
(File > Import) and ported to the merged MK1 v5 engine in `dev/`, which
builds it for the three machines:

    cd dev
    ./build.sh rumba zx         # bin/rumba.tap
    ./build.sh rumba zx128      # bin/rumba.tap
    ./build.sh rumba cpc        # bin/rumba.sna, bin/rumba.cdt

The original changed the engine itself (`engine.h`, `engine/player.h`,
`engine/general.h`, the hotspots, the beeper). Here the engine is the
Churrera's, and the game is all in `dev/my`:

- `my/ci/extra_functions.h`: what the original added to `engine.h` (the
  dogs, the marker, the level texts, the level report, `respawn_level ()`),
  written for both machines: `print_at_inv`, `screen_update ()`,
  `PLAY_SOUND`. And the credits (`plugins/textbox.h`, `my/bin/texts.bin`).
- `my/ci/after_read_controller.h`: the robot keeps going the way it was
  last told (the original did it in `player.h`).
- `my/ci/on_player_killed.h`: a dog turns the robot back and takes
  battery, not life (the original's `player_deplete ()`).
- `my/config.h`: the robot's box against the map is 4 pixels wide,
  `BB_LEFT 6`, `BB_RIGHT 9` (the original changed `player.h`).
- `my/ci/extra_routines.h`, `my/ci/enems_move.h` (the dogs, enemy type 5),
  `my/title_screen.h` (the difficulty), `my/fixed_screens.h`: as they
  were, with the engine's names.

z88dk 1.10 has no two-dimensional arrays, and arrays of structs cost a
multiplication on each access: the dogs' paths (`dog_coords [21][14]`),
the dogs (`dogs [21]`) and the levels (`game_level [30]`) are a table per
field in `my/ci/extra_vars.h`, and the dog of the screen is plain
variables. Also for 1.10: `== -1` on an `unsigned char` is never true
(255 instead).

Different from the original:

- The music and the sound effects are the template's (Lala Prologue), for
  now: WYZ
  on the 128K and the CPC, the engine's beeper on the 48K (which has 10
  effects: 10 to 13 play some of them, `rumba_sfx ()`).
- The waits were made for the 48K, where a unit of `espera_activa ()` is
  about a fifth of a frame: on the 128K and the CPC they are a fifth
  (`rumba_wait ()`).
- The robot's box (6 to 9) is used both to find the tiles and to push it
  out of a wall, so it stops with the box against the wall. The original
  changed only the tile lookup, so it pushed the robot back as if the box
  were 8 pixels wide, leaving it 2 pixels away from side walls.
- The CPC's graphics are the Spectrum's, converted (Project > Make the CPC
  graphics from the Spectrum's), and its text has one colour. The
  difficulty is chosen with 1, 2 and 3 on both.
