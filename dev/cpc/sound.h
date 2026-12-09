// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// sound.h - Amstrad CPC: the WYZ player (or nothing, with SOUND_NONE), the
// effects (my/wyz/efectos.h), the instruments (mus/instrumentos.asm) and the
// songs (assets/songs.h: build.sh makes it from mus/cpc)

#ifndef SOUND_NONE
	#include "my/wyz/efectos.h"
	#include "assets/instrumentos.h"
	#include "assets/songs.h"
	#include "cpc/wyz_player.h"
#endif
