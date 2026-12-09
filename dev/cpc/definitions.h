// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// definitions.h - Amstrad CPC: input, software sprites, safe memory

unsigned char pad0;
unsigned char is_joystick;

// The joystick keys (my/config.h has def_keys, the keyboard)

extern unsigned char def_keys_joy [0];
#asm
	._def_keys_joy
		defw 0x4904, 0x4908, 0x4901, 0x4902, 0x4910, 0x4920
		defw 0x4004, 0x4804, 0x4880, 0x4780, 0x4801, 0x4802
#endasm

// The software sprites. 16 bytes each: the screen update finds them by
// multiplying by 16 in 8 bits, page-aligned (so 16 sprites at most).

typedef struct sprite {
	unsigned int sp0;			// 0
	unsigned int sp1; 			// 2
	unsigned int coord0;
	signed char cox, coy;		// 6 7
	unsigned char cx, cy; 		// 8 9
	unsigned char ox, oy;		// 10 11
	void *invfunc;				// 12
	void *updfunc;				// 14
} SPR;

SPR sp_sw [SW_SPRITES_ALL] 					@ BASE_SPRITES;
unsigned char *spr_next [SW_SPRITES_ALL] 	@ BASE_SPRITES + (SW_SPRITES_ALL)*16;
unsigned char spr_on [SW_SPRITES_ALL]		@ BASE_SPRITES + (SW_SPRITES_ALL)*18;
unsigned char spr_x [SW_SPRITES_ALL]		@ BASE_SPRITES + (SW_SPRITES_ALL)*19;
unsigned char spr_y [SW_SPRITES_ALL]		@ BASE_SPRITES + (SW_SPRITES_ALL)*20;

unsigned char enspit;

// Safe stuff in non paged RAM

unsigned char safe_byte 		@ 0xC7FF;

unsigned int ram_address;
unsigned int ram_destination;
unsigned int asm_int;

unsigned char isr_player_on;

// pad0 from the keys (0 = pressed, as the ZX)

void read_controller (void) {
	pad0 = 0xff;
	if (cpc_TestKey (KEY_UP)) {
		pad0 ^= PAD_UP;
	}

	if (cpc_TestKey (KEY_DOWN)) {
		pad0 ^= PAD_DOWN;
	}

	if (cpc_TestKey (KEY_LEFT)) {
		pad0 ^= PAD_LEFT;
	}

	if (cpc_TestKey (KEY_RIGHT)) {
		pad0 ^= PAD_RIGHT;
	}

	if (cpc_TestKey (KEY_BUTTON_A)) {
		pad0 ^= PAD_FIRE;
	}

	if (cpc_TestKey (KEY_BUTTON_B)) {
		pad0 ^= PAD_B;
	}
}
