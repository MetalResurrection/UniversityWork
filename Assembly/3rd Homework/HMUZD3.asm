.model small
.stack 100h
JUMPS
.data
    infoMsg     db 'Autorius: Neimantas Stripeikis.', 13, 10
                db 'Procedura patikrina ar pertraukimas ivyko pries vykdant komanda NEG.', 13, 10
                db 'Jei taip, i ekrana isveda perspejima, ir visa informacija apie komanda: adresa, koda, mnemonika.', 13, 10, '$'

    hitMsg      db 'Zingsninio rezimo pertraukimas! $'
    crlf        db 13, 10, '$'
    space2      db '  $'

    mnemNegAh   db 'neg ah$'
    mnemNegAl   db 'neg al$'
    mnemNegAx   db 'neg ax$'
    mnemNeg     db 'neg$'

    oldInt1Off  dw ?
    oldInt1Seg  dw ?
    hexChars    db '0123456789ABCDEF'

.code
main proc
    mov ax, @data
    mov ds, ax

    mov ah, 9
    lea dx, infoMsg
    int 21h

    xor ax, ax
    mov es, ax
    mov ax, es:[0004h]
    mov oldInt1Off, ax
    mov ax, es:[0006h]
    mov oldInt1Seg, ax

    cli ;Clear Interrupt Flag
    mov word ptr es:[0004h], offset stepHandler ;Where INT 1 causes the cpu to jump to
    mov word ptr es:[0006h], cs
    sti ;Set Interrupt Flag

    pushf   ;Pushes flags
    pop ax
    or ax, 0100h ;Sets TF to 1
    push ax
    popf   ;Gets flags back

    mov ah, 5
    nop ;Trigger before
    neg ah
    nop

    pushf  
    pop ax 
    and ax, 0FEFFh ;Sets TF to 0
    push ax
    popf

    xor ax, ax 
    mov es, ax ; Restore vector
    cli
    mov ax, oldInt1Off
    mov es:[0004h], ax
    mov ax, oldInt1Seg
    mov es:[0006h], ax
    sti

    mov ax, 4C00h
    int 21h
main endp

stepHandler proc
    push ax
    push dx
    push ds
    push es
    mov bp, sp

    mov ax, @data
    mov ds, ax

    mov ax, [bp+10]     ; CS
    mov es, ax
    mov bx, [bp+8]      ; IP

    mov al, es:[bx]
    cmp al, 0F6h
    je checkNeg8
    cmp al, 0F7h
    je checkNeg16
    jmp doneStep

checkNeg8:
    mov bh, es:[bx+1] ; Reads ModR/M Byte after 0F6h
    mov dl, bh
    and dl, 38h  ;Save the 3 bits where NEG is saved
    cmp dl, 18h  ;Check if its equal to NEG
    jne doneStep

    
    push ax ;save AL 
    push bx ;Save ModR/M

    call printHeaderAndAddr

    pop bx
    pop ax
    call printHexByte
    mov al, bh
    call printHexByte

    mov ah, 09h
    lea dx, space2
    int 21h

    cmp bh, 0DCh
    je printNegAh
    cmp bh, 0D8h
    je printNegAl
    lea dx, mnemNeg
    jmp printMnem

printNegAh:
    lea dx, mnemNegAh
    jmp printMnem

printNegAl:
    lea dx, mnemNegAl

printMnem:
    mov ah, 09h
    int 21h
    lea dx, crlf
    int 21h
    jmp doneStep

checkNeg16:
    mov bh, es:[bx+1]
    mov dl, bh
    and dl, 38h
    cmp dl, 18h
    jne doneStep


    push ax
    push bx

    call printHeaderAndAddr

    pop bx
    pop ax
    call printHexByte
    mov al, bh
    call printHexByte

    mov ah, 09h
    lea dx, space2
    int 21h

    cmp bh, 0D8h
    je printNegAx
    lea dx, mnemNeg
    jmp printMnem16

printNegAx:
    lea dx, mnemNegAx

printMnem16:
    mov ah, 09h
    int 21h
    lea dx, crlf
    int 21h

doneStep:
    ; Keep TF set across steps until main disables single-stepping.
    pop es
    pop ds
    pop dx
    pop ax
    iret
stepHandler endp

printHeaderAndAddr proc
    push ax
    push dx

    mov ah, 09h
    lea dx, hitMsg
    int 21h

    mov ax, [bp+10]     ; CS
    call printHexWord

    mov ah, 02h
    mov dl, ':'
    int 21h

    mov ax, [bp+8]      ; IP
    call printHexWord

    mov ah, 09h
    lea dx, space2
    int 21h

    pop dx
    pop ax
    ret
printHeaderAndAddr endp

printHexWord proc
    push ax
    mov al, ah
    call printHexByte ;High byte
    pop ax
    call printHexByte ;Low byte
    ret
printHexWord endp

printHexByte proc
    push ax
    push bx
    push dx

    mov bl, al
    shr al, 4 ;Shift right 4
    call printHexNibble

    mov al, bl ;Puts original value but doesnt shift right 4
    and al, 0Fh
    call printHexNibble

    pop dx
    pop bx
    pop ax
    ret
printHexByte endp

printHexNibble proc
    push bx
    push dx

    and al, 0Fh ;Keeps only last 4 bits
    xor bh, bh
    lea bx, hexChars
    add bl, al
    adc bh, 0 ;Add with carry
    mov dl, [bx]
    mov ah, 02h
    int 21h

    pop dx
    pop bx
    ret
printHexNibble endp

end main