; compile with 'fasm2.cmd working.asm'

format pe64 console
entry start

start:
	mov eax, 42
	ret
