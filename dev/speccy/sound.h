// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// sound.h - ZX Spectrum: WYZ on the 128K, the beeper on the 48K

#ifdef MODE_128K
	#include "speccy/sound/wyzplayer.h"
#else
	#include "speccy/sound/beeper.h"
	#ifdef MIN_FAPS_PER_FRAME
		#include "speccy/isr.h"
	#endif
#endif
