// MTE MK1 (la Churrera) v5.11
// Copyleft 2010-2014, 2020-2025 by the Mojon Twins

// lib.h - Amstrad CPC: CPCRSLIB as MK1 v5 has it (third_party/cpcrslib_mk1v5).
// #included by mk1.c before my/config.h.

#include <cpcrslib_mk1v5.h>

// We are using some stuff from CPCRSLIB directly.
#asm
		XREF _nametable
		LIB cpc_KeysData
		LIB cpc_UpdTileTable
		LIB cpc_InvalidateRect
#endasm
