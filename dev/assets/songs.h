// The songs (build.bat, from mus/cpc): song n is wyz_songs [n]
extern unsigned char *wyz_songs [0];
#asm
	._song_0_mus_bin
		BINARY "assets/song_0.mus.bin"
	._song_1_mus_bin
		BINARY "assets/song_1.mus.bin"
	._song_2_mus_bin
		BINARY "assets/song_2.mus.bin"
	._song_3_mus_bin
		BINARY "assets/song_3.mus.bin"
	._song_4_mus_bin
		BINARY "assets/song_4.mus.bin"
	._song_5_mus_bin
		BINARY "assets/song_5.mus.bin"
	._song_6_mus_bin
		BINARY "assets/song_6.mus.bin"
	._song_7_mus_bin
		BINARY "assets/song_7.mus.bin"
	._song_8_mus_bin
		BINARY "assets/song_8.mus.bin"
	._song_9_mus_bin
		BINARY "assets/song_9.mus.bin"
	._song_10_mus_bin
		BINARY "assets/song_10.mus.bin"
	._wyz_songs
		defw _song_0_mus_bin, _song_1_mus_bin, _song_2_mus_bin, _song_3_mus_bin, _song_4_mus_bin, _song_5_mus_bin, _song_6_mus_bin, _song_7_mus_bin, _song_8_mus_bin, _song_9_mus_bin, _song_10_mus_bin
#endasm
