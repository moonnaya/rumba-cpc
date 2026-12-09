// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// The player is hurt (after player_kill).

// Rumba: a dog does not take life, it turns the robot back and takes battery

p_life = PLAYER_LIFE;
if (player_direction == 1) {
	player_direction = 2;
} else if (player_direction == 2) {
	player_direction = 1;
} else if (player_direction == 3) {
	player_direction = 4;
} else if (player_direction == 4) {
	player_direction = 3;
}

battery --;
step ();
