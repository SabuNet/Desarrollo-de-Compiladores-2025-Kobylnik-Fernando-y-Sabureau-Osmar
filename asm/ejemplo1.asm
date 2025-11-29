format PE console
include 'C:\fasm\INCLUDE\WIN32A.INC'
entry start

section '.data' data readable writeable
 a_0 dd 0
 a_1 dd 0
 a_2 dd 0
 formatoEntero db '%d', 10, 0

 __tmp dd 0

section '.code' code readable executable
start:
    ; 2 * 3
    mov eax, 2
    imul eax, 3
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; 8 + __tmp
    mov eax, 8
    add eax, [__tmp]
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; __tmp + 2
    mov eax, [__tmp]
    add eax, 2
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; resultado -> a_0 (asignacion inmediata)
    mov dword [a_0], eax
    mov eax, [__tmp]
    ; a_0 = __tmp
    mov dword [a_0], eax
    ; a_0 > 1
    mov eax, [a_0]
    cmp eax, 1
    JG L19
    ; a_0 > 2
    mov eax, [a_0]
    cmp eax, 2
    JLE L24
L19:
    mov eax, 90
    ; a_1 = 90
    mov dword [a_1], eax
    ; print(a_1)
    push dword [a_1]
    push formatoEntero
    call [printf]
    add esp, 8
L24:
    ; a_1 > 15
    mov eax, [a_1]
    cmp eax, 15
    JLE L39
    ; a_1 > 12
    mov eax, [a_1]
    cmp eax, 12
    JLE L39
    mov eax, 55
    ; a_2 = 55
    mov dword [a_2], eax
    ; print(a_2)
    push dword [a_2]
    push formatoEntero
    call [printf]
    add esp, 8
L39:
    ; print(a_0)
    push dword [a_0]
    push formatoEntero
    call [printf]
    add esp, 8
    call [getchar]
    invoke ExitProcess, 0

section '.idata' import data readable writeable
    library kernel32,'kernel32.dll',\
            msvcrt,'msvcrt.dll'
    import kernel32, ExitProcess,'ExitProcess'
    import msvcrt, printf,'printf', getchar,'getchar'
