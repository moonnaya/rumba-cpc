; behindtilemasks.asm - The CPC: which tiles are drawn over the sprites
;
; 256 values, one per character of the tilemap (each 16x16 tile is four:
; tile n is characters 64 + n * 4 to 64 + n * 4 + 3, from the font's 64):
; 1, the character is drawn over the sprites (the sprites go behind it:
; leaves, a fence, a window...); 0, the sprites are drawn over it.
; cpcrslib_mk1v5 (the "fg" build of MK1_Pestecera's) reads it, with
; cpc/tilemap_conf.asm. All 0: nothing goes over the sprites.

defb 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
defb 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
defb 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,0,1,1,1,1,1,1,1,1
defb 1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0
defb 1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,0,0,1,1,0,0,1,1,0,0
defb 1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0
defb 1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0
defb 1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,1,1,0,0

