// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// definitions.h - ZX Spectrum: input, splib2 memory, sprites

void *joyfunc = sp_JoyKeyboard;		// (z88dk 1.10: no function pointer types)

const void *joyfuncs [] = {
	sp_JoyKeyboard, sp_JoyKempston, sp_JoySinclair1
};

unsigned char pad0;
#ifdef USE_TWO_BUTTONS
	unsigned char isJoy;
#endif

void *my_malloc(uint bytes) {
	return sp_BlockAlloc(0);
}

void *u_malloc = my_malloc;
void *u_free = sp_FreeBlock;

// Safe stuff in low(est) RAM

unsigned char safe_byte 		@ 23296;

unsigned int ram_address 		@ 23297;
unsigned int ram_destination 	@ 23299;

#ifdef MODE_128K
	unsigned char ram_page 		@ 23301;
#endif

// Globales muy globalizadas

struct sp_SS *sp_player;
struct sp_SS *sp_moviles [MAX_ENEMS];
#ifdef PLAYER_CAN_FIRE
	struct sp_SS *sp_bullets [MAX_BULLETS];
#endif
#ifdef ENABLE_ORTHOSHOOTERS
	struct sp_SS *sp_cocos [MAX_ENEMS];
#endif

unsigned int asm_int 			@ 23302;
