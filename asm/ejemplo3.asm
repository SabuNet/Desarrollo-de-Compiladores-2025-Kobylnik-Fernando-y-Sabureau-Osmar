format PE console
include 'C:\fasm\INCLUDE\WIN32A.INC'
entry start

section '.data' data readable writeable
 a_0 dd 0
 i_0 dd 0
 a_1 dd 0
 formatoEntero db '%d', 10, 0

 __tmp dd 0

section '.code' code readable executable
start:
    mov eax, 8
    ; a_0 = 8
    mov dword [a_0], eax
    mov eax, 0
    ; i_0 = 0
    mov dword [i_0], eax
L6:
    ; i_0 < 10
    mov eax, [i_0]
    cmp eax, 10
    JGE L25
    ; a_1 + i_0
    mov eax, [a_1]
    add eax, [i_0]
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; resultado -> a_1 (asignacion inmediata)
    mov dword [a_1], eax
    mov eax, [__tmp]
    ; a_1 = __tmp
    mov dword [a_1], eax
    ; print(a_1)
    push dword [a_1]
    push formatoEntero
    call [printf]
    add esp, 8
    ; i_0 + 1
    mov eax, [i_0]
    add eax, 1
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; resultado -> i_0 (asignacion inmediata)
    mov dword [i_0], eax
    mov eax, [__tmp]
    ; i_0 = __tmp
    mov dword [i_0], eax
    JMP L6
L25:
    ; a_0 + 10
    mov eax, [a_0]
    add eax, 10
    ; resultado temporal -> __tmp
    mov dword [__tmp], eax
    ; resultado -> a_0 (asignacion inmediata)
    mov dword [a_0], eax
    mov eax, [__tmp]
    ; a_0 = __tmp
    mov dword [a_0], eax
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
