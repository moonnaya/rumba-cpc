// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// tileset.h - Amstrad CPC: the font and the tiles (gfx/cpc/font.png, work.png)

extern unsigned char tileset [0];
#asm
		XDEF tiles
	._tileset
	.tiles
	._font
		BINARY "assets/font.bin" 	// 1024 bytes for 64 patterns
	._tspatterns
		BINARY "assets/work.bin"   	// 3072 bytes for 192 patterns
#endasm
