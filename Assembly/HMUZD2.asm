.model small
.stack 100h
JUMPS

.data
    helpMsg      db 'Naudojimas: programa.exe <duomenu_failas> <rezultatu_failas>', 13, 10
                 db 'Pvz: UZDHM2.EXE duom.txt rez.txt', 13, 10, '$'
    errOpenMsg   db 'Klaida: Nepavyko atidaryti duomenu failo arba jis neegzistuoja.', 13, 10, '$'
    errCreateMsg db 'Klaida: Nepavyko sukurti rezultatu failo.', 13, 10, '$'

    inputFile    db 64 dup(0)
    outputFile   db 64 dup(0)

    fragment     db 'abcd'
    fragLen      equ $ - fragment

    separator    db ': '
    crlf         db 13, 10     ;makes new line

    inHandle     dw ?          ;Stores the handle of input
    outHandle    dw ?          ;Stores the handle of output

    lineBuf      db 256 dup(?)
    lineLen      dw 0
    lineNum      dw 1

    found        db 0
    charBuf      db ?

    numBuf       db 6 dup(?)   ;temporarily stores the line number converted into text
    numLen       dw ?

.code

main proc
    mov ax, @data
    mov ds, ax

    ; Analyze the cmd entry
    call parseCommandLine

    ; Open input file
    mov ah, 3Dh
    mov al, 0
    lea dx, inputFile
    int 21h
    jc errorOpen               ; If file not found (Kept)
    mov inHandle, ax

    ; Create output file
    mov ah, 3Ch
    mov cx, 0
    lea dx, outputFile
    int 21h
    jc errorCreate             ; If it failed to create (Kept)
    mov outHandle, ax

readChar:
    ; Read one character
    mov ah, 3Fh
    mov bx, inHandle
    mov cx, 1
    lea dx, charBuf
    int 21h
    
    cmp ax, 0
    je eof                     ; End of file

    mov al, charBuf

    ; Ignore CR
    cmp al, 13
    je readChar

    ; LF means end of line
    cmp al, 10
    je processLine

    ; Add character to buffer
    mov bx, lineLen
    cmp bx, 255
    ja readChar

    mov lineBuf[bx], al
    inc lineLen

    jmp readChar

processLine:
    call searchLine

    cmp found, 1
    jne nextLine

    call writeLine

nextLine:
    inc lineNum
    mov lineLen, 0
    jmp readChar

eof:
    ; Process final line if it has characters
    cmp lineLen, 0
    je closeFiles

    call searchLine

    cmp found, 1
    jne closeFiles

    call writeLine

closeFiles:
    mov ah, 3Eh
    mov bx, inHandle
    int 21h

    mov ah, 3Eh
    mov bx, outHandle
    int 21h

    jmp finish

errorOpen:
    ; If file was not found or any other error occured show the error message
    mov ah, 9
    lea dx, errOpenMsg
    int 21h
    jmp showHelpAndExit

errorCreate:
    mov ah, 9
    lea dx, errCreateMsg
    int 21h
    jmp finish

showHelpAndExit:
    mov ah, 9
    lea dx, helpMsg
    int 21h
    jmp finish

finish:
    mov ax, 4C00h
    int 21h

main endp


parseCommandLine proc
    mov si, 80h             ; PSP command line length
    mov cl, es:[si]         ; Length in bytes
    cmp cl, 0
    je showHelpAndExit     ; If no paramaters

    inc si                 ; Move pointer to first symbol
    
    
skipSpaces:
    mov al, es:[si]
    inc si
    cmp al, ' '
    je skipSpaces
    dec si                 ; return by 1 symbol

    ; Check if it isnt /?
    mov al, es:[si]
    cmp al, '/'
    je showHelpAndExit

    ; Read the first file
    lea di, inputFile
copyFirstFile:
    mov al, es:[si]
    inc si
    cmp al, ' '
    je finishFirstFile
    cmp al, 13             ; carriage return 
    je showHelpAndExit
    cmp al, 0
    je showHelpAndExit
    mov [di], al
    inc di
    jmp copyFirstFile

finishFirstFile:
    mov byte ptr [di], 0   ; End on 0

    
skipSpaces2:
    mov al, es:[si]
    inc si
    cmp al, ' '
    je skipSpaces2
    dec si

    ; Read second file
    lea di, outputFile
copySecondFile:
    mov al, es:[si]
    inc si
    cmp al, ' '
    je finishSecondFile
    cmp al, 13
    je finishSecondFile
    cmp al, 0
    je finishSecondFile
    mov [di], al
    inc di
    jmp copySecondFile

finishSecondFile:
    mov byte ptr [di], 0
    ret
parseCommandLine endp


; Search for fragment in current line
searchLine proc
    mov found, 0

    mov ax, lineLen
    cmp ax, fragLen
    jb searchDone         ;Checks if it can even be the same length as the fragment, if not, skip.

    xor si, si

searchLoop:
    mov ax, lineLen
    sub ax, fragLen

    cmp si, ax
    ja searchDone

    xor di, di

compareLoop:
    mov bx, si
    add bx, di

    mov al, lineBuf[bx]
    cmp al, fragment[di]
    jne nextPosition

    inc di
    cmp di, fragLen
    jne compareLoop

    mov found, 1
    jmp searchDone

nextPosition:
    inc si
    jmp searchLoop

searchDone:
    ret
searchLine endp


; Write line number and line to output
writeLine proc
    ; Convert line number to decimal
    mov ax, lineNum

    lea di, numBuf
    add di, 5           ; Moves pointer to the end, cause we build the number backwards

    xor cx, cx
    mov bx, 10

convertLoop:
    xor dx, dx
    div bx

    add dl, '0'        ; Convert Number into ASCII
    mov [di], dl     

    dec di             ; Move number one step left
    inc cx

    cmp ax, 0          ; Check if any numbers left
    jne convertLoop

    inc di             ; Move di back into place
    mov numLen, cx     ; Length of line number

    ; Write line number
    mov ah, 40h
    mov bx, outHandle
    mov cx, numLen
    mov dx, di
    int 21h

    ; Write ": "
    mov ah, 40h
    mov bx, outHandle
    mov cx, 2
    lea dx, separator
    int 21h

    ; Write line contents
    mov ah, 40h
    mov bx, outHandle
    mov cx, lineLen
    lea dx, lineBuf
    int 21h

    ; Write CR LF
    mov ah, 40h
    mov bx, outHandle
    mov cx, 2
    lea dx, crlf
    int 21h

    ret
writeLine endp

end main