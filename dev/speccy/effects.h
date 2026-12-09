// MTE MK1 (la Churrera) v5.10
// Copyleft 2010-2014, 2020-2023 by the Mojon Twins

// effects.h - ZX Spectrum: step sound and the curtain (cortina)

#ifdef PLAYER_STEP_SOUND
	void step (void) {
		#asm
				ld a, 16
				out (254), a
				nop
				nop
				nop
				nop
				nop
				nop
				nop
				nop
				nop
				xor 16
				out (254), a
		#endasm
	}
#endif

void cortina (void) {
	#asm
			;; Antes que nada vamos a limpiar el PAPER de toda la pantalla
			;; para que no queden artefactos feos

			ld	de, 22528			; Apuntamos con DE a la zona de atributos
			ld	b,	3				; Procesamos 3 tercios
		.clearb1
			push bc

			ld	b, 0				; Procesamos los 256 atributos de cada tercio
		.clearb2

			ld	a, (de)				; Nos traemos un atributo
			and	199					; Le hacemos la máscara 11000111 y dejamos PAPER a 0
			ld	(de), a				; Y lo volvemos a poner

			inc de					; Siguiente atributo

			djnz clearb2

			pop bc
			djnz clearb1

			;; Y ahora el código original que escribí para UWOL:

			ld	a,	8

		.repitatodo
			ld	c,	a			; Salvamos el contador de "repitatodo" en 'c'

			ld	hl, 16384
			ld	a,	12

		.bucle
			ld	b,	a			; Salvamos el contador de "bucle" en 'b'
			ld	a,	0

		.bucle1
			sla (hl)
			inc hl
			dec a
			jr	nz, bucle1

			ld	a,	0
		.bucle2
			srl (hl)
			inc hl
			dec a
			jr	nz, bucle2

			ld	a,	b			; Restituimos el contador de "bucle" a 'a'
			dec a
			jr	nz, bucle

			ld	a,	c			; Restituimos el contador de "repitatodo" a 'a'
			dec a
			jr	nz, repitatodo
	#endasm
}
