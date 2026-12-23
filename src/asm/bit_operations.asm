bits 64

section .text

global asm_set_bit
global asm_clear_bit
global asm_toggle_bit
global asm_test_bit

; uint64_t asm_set_bit(uint64_t value, uint64_t index)
asm_set_bit:
    bts rcx, rdx
    mov rax, rcx
    ret

; uint64_t asm_clear_bit(uint64_t value, uint64_t index)
asm_clear_bit:
    btr rcx, rdx
    mov rax, rcx
    ret

; uint64_t asm_toggle_bit(uint64_t value, uint64_t index)
asm_toggle_bit:
    btc rcx, rdx
    mov rax, rcx
    ret

; bool asm_test_bit(uint64_t value, uint64_t index)
asm_test_bit:
    bt rcx, rdx
    setc al
    movzx eax, al
    ret