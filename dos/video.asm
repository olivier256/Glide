; video.asm - Changement de mode video par le BIOS (INT 10h, AH=00h)
; Assemble en COMPACT pour compatibilite avec le reste du code
; ml /c /Cx /FoOBJ\VIDEO.OBJ dos\video.asm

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


