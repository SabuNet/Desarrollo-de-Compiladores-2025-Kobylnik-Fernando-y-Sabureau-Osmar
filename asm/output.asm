format PE console
include 'C:\fasm\INCLUDE\WIN32A.INC'
entry start

section '.data' data readable writeable
    a dd 44
    c dd 0
    b dd 99
    formatoEntero db '%d', 10, 0

section '.code' code readable executable
start:
    ; a = 44
    mov eax, 44
    mov dword [a], eax
    ; b = 99
    mov eax, 99
    mov dword [b], eax
    ; print(a)
    push dword [a]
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
