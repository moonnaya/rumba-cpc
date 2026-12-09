// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// After the controller is read (pad0), before the player moves: change pad0.

// Rumba: the robot keeps going the way it was last told (player_direction:
// 1 up, 2 down, 3 right, 4 left), as if that key were still held

if ((pad0 & PAD_UP) == 0) {
	player_direction = 1;
} else if ((pad0 & PAD_DOWN) == 0) {
	player_direction = 2;
} else if ((pad0 & PAD_RIGHT) == 0) {
	player_direction = 3;
} else if ((pad0 & PAD_LEFT) == 0) {
	player_direction = 4;
}

pad0 = pad0 | (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
if (player_direction == 1) {
	pad0 = pad0 & (~PAD_UP);
} else if (player_direction == 2) {
	pad0 = pad0 & (~PAD_DOWN);
} else if (player_direction == 3) {
	pad0 = pad0 & (~PAD_RIGHT);
} else if (player_direction == 4) {
	pad0 = pad0 & (~PAD_LEFT);
}
