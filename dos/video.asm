; VIDEO.ASM - Changement de mode video par le BIOS (INT 10h, AH=00h)
; Assembl‚ en COMPACT pour compatibilit‚ avec le reste du code
; ml /c /Cx /FoOBJ\VIDEO.OBJ VIDEO.ASM

	.MODEL	COMPACT
	.CODE

	PUBLIC	_setVideoMode

; void setVideoMode(unsigned char mode);
_setVideoMode	PROC
	push	bp
	mov	bp, sp
	mov	al, [bp+4]	; mode : premier argument (octet bas)
	mov	ah, 00h		; fonction 00h : changer de mode
	int	10h
	pop	bp
	ret			; convention C : l'appelant depile

_setVideoMode	ENDP

	END


