# mem/mem.inc — Freestanding x86_64 memory, string & integer primitives (GAS, zero libc, zero syscalls)
# Namespace prefix: mem_

.ifndef MEM_INC
.equ MEM_INC, 1

.include "gas-macros/elf.inc"

.macro mem_scan_to_nul address, cursor
1:
    cmpb $0, \address
    je   2f
    incq \cursor
    jmp  1b
2:
.endm

.macro mem_count_bytes ptr, len
    xorq \len, \len
    mem_scan_to_nul "(\ptr,\len,1)", \len
.endm

.globl mem_strlen, mem_memcpy, mem_memset, mem_memcmp, mem_streq, mem_starts_with
.globl mem_skip_prefix, mem_ends_with, mem_contains_ci, mem_strcpy, mem_strcat, mem_u64_to_dec, mem_dec_to_u64

# rdi = const char *s -> rax = length
.gas_comdat mem_strlen
mem_strlen:
    mem_count_bytes %rdi, %rax
    ret

# rdi = dst, rsi = src, rdx = n -> rax = dst
.gas_comdat mem_memcpy
mem_memcpy:
    movq %rdi, %rax
    movq %rdx, %rcx
    rep  movsb
    ret

# rdi = dst, rsi = byte, rdx = n -> rax = dst
.gas_comdat mem_memset
mem_memset:
    movq %rdi, %r8
    movq %rsi, %rax
    movq %rdx, %rcx
    rep  stosb
    movq %r8, %rax
    ret

# rdi = a, rsi = b, rdx = n -> rax = 0 if equal, else (a[i] - b[i])
.gas_comdat mem_memcmp
mem_memcmp:
    xorq %rax, %rax
    testq %rdx, %rdx
    jz   2f
1:
    movzbl (%rdi), %eax
    movzbl (%rsi), %ecx
    subl %ecx, %eax
    jnz  2f
    incq %rdi
    incq %rsi
    decq %rdx
    jnz  1b
2:
    movslq %eax, %rax
    ret

.macro mem_match_next
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    ret
3:
    movl   $1, %eax
.endm

.gas_comdat mem_streq
mem_streq: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
1:
    movzbl (%rdi), %eax
    movzbl (%rsi), %ecx
    cmpl   %ecx, %eax
    jne    2f
    testl  %eax, %eax
    jz     3f
    mem_match_next
    ret

.gas_comdat mem_starts_with
# On a match, %rdi points just past the prefix for mem_skip_prefix.
mem_starts_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
1:
    movzbl (%rsi), %ecx
    testl  %ecx, %ecx
    jz     3f
    movzbl (%rdi), %eax
    cmpl   %ecx, %eax
    jne    2f
    mem_match_next
    ret

.purgem mem_match_next

# rdi = NUL-terminated string, rsi = NUL-terminated prefix.
# Return the byte after the prefix, or NULL on mismatch.
.gas_comdat mem_skip_prefix
mem_skip_prefix: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rsi, rdi | ret: rax
    subq $8, %rsp
    call mem_starts_with
    addq $8, %rsp
    testl %eax, %eax
    cmovne %rdi, %rax
    ret

# rdi = s, rsi = suffix -> rax = 1 if s ends with suffix else 0
.gas_comdat mem_ends_with
mem_ends_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9 | ret: rax
    mem_count_bytes %rdi, %rcx
    mem_count_bytes %rsi, %rdx
    cmpq %rdx, %rcx
    jb   6f
    subq %rdx, %rcx
    leaq (%rdi,%rcx,1), %rdi
    jmp  mem_streq
6:
    xorl %eax, %eax
    ret

# rdi = haystack, rsi = needle -> rax = 1 if case-insensitive substring match else 0
.gas_comdat mem_contains_ci
mem_contains_ci: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdi, r8, r9 | ret: rax
    cmpb $0, (%rsi)
    je   5f
1:
    cmpb $0, (%rdi)
    je   4f
    movq %rdi, %r8
    movq %rsi, %r9
2:
    movzbl (%r9), %ecx
    testl  %ecx, %ecx
    jz     5f
    movzbl (%r8), %eax
    testl  %eax, %eax
    jz     4f
    .irp byte, %eax, %ecx
        cmpl   $'A', \byte
        jl     21f
        cmpl   $'Z', \byte
        jg     21f
        addl   $32, \byte
21:
    .endr
    cmpl   %ecx, %eax
    jne    3f
    incq   %r8
    incq   %r9
    jmp    2b
3:
    incq   %rdi
    jmp    1b
4:
    xorl   %eax, %eax
    ret
5:
    movl   $1, %eax
    ret

.purgem mem_count_bytes

# Uses the rdi/rsi cursors and leaves the destination terminator in rax.
.macro mem_copy_cstr
1:
    movb (%rsi), %al
    movb %al, (%rdi)
    testb %al, %al
    jz   2f
    incq %rdi
    incq %rsi
    jmp  1b
2:
    movq %rdi, %rax
.endm

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.gas_comdat mem_strcpy
mem_strcpy: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
    mem_copy_cstr
    ret

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.gas_comdat mem_strcat
mem_strcat: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
    mem_scan_to_nul (%rdi), %rdi
    mem_copy_cstr
    ret

.purgem mem_copy_cstr
.purgem mem_scan_to_nul

# rdi = u64 value, rsi = out_buf (at least 21 bytes) -> rax = length (NUL terminated)
.gas_comdat mem_u64_to_dec
mem_u64_to_dec:
    pushq %rbx
    subq  $32, %rsp
    movq  %rdi, %rax
    leaq  31(%rsp), %r8
    movb  $0, (%r8)
    xorq  %rcx, %rcx
    movq  $10, %rbx
1:
    xorq  %rdx, %rdx
    divq  %rbx
    addb  $'0', %dl
    decq  %r8
    movb  %dl, (%r8)
    incq  %rcx
    testq %rax, %rax
    jnz   1b
    movq  %rcx, %rax
    movq  %rsi, %rdi
    movq  %r8, %rsi
    incq  %rcx
    rep   movsb
    addq  $32, %rsp
    popq  %rbx
    ret

# rdi = const char *s -> rax = parsed unsigned decimal u64
.gas_comdat mem_dec_to_u64
mem_dec_to_u64:
    xorq %rax, %rax
1:
    movzbl (%rdi), %ecx
    subl $'0', %ecx
    cmpl $9, %ecx
    ja   2f
    imulq $10, %rax, %rax
    addq %rcx, %rax
    incq %rdi
    jmp  1b
2:
    ret

.text
.endif
