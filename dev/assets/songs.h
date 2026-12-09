// The songs (build.bat, from mus/cpc): song n is wyz_songs [n]
extern unsigned char *wyz_songs [0];
#asm
	._song_0_mus_bin
		BINARY "assets/song_0.mus.bin"
	._song_1_mus_bin
		BINARY "assets/song_1.mus.bin"
	._wyz_songs
		defw _song_0_mus_bin, _song_1_mus_bin
#endasm
