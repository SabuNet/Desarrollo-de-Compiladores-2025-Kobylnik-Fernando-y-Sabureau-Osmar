format PE console
include 'C:\fasm\INCLUDE\WIN32A.INC'
entry start

section '.data' data readable writeable
 a_0 dd 0
 formatoEntero db '%d', 10, 0

 __tmp dd 0

section '.code' code readable executable
start:
    mov eax, 8
    ; a_0 = 8
    mov dword [a_0], eax
    ; a_0 > 1
    mov eax, [a_0]
    cmp eax, 1
    JG L13
    ; a_0 > 19
    mov eax, [a_0]
    cmp eax, 19
    JLE L16
L13:
    mov eax, 90
    ; a_0 = 90
    mov dword [a_0], eax
L16:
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
