# mem/mem.inc — Freestanding x86_64 memory, string & integer primitives (GAS, zero libc, zero syscalls)
# Namespace prefix: mem_

.ifndef MEM_INC
.equ MEM_INC, 1

.include "gas-macros/elf.inc"

.macro mem_count_bytes ptr, len
    xorq \len, \len
.Lmem_count_\@:
    cmpb $0, (\ptr,\len,1)
    je   .Lmem_count_end_\@
    incq \len
    jmp  .Lmem_count_\@
.Lmem_count_end_\@:
.endm

# rdi = const char *s -> rax = length
.gas_comdat mem_strlen
.globl mem_strlen
mem_strlen:
    mem_count_bytes %rdi, %rax
    ret

# rdi = dst, rsi = src, rdx = n -> rax = dst
.gas_comdat mem_memcpy
.globl mem_memcpy
mem_memcpy:
    movq %rdi, %rax
    movq %rdx, %rcx
    rep  movsb
    ret

# rdi = dst, rsi = byte, rdx = n -> rax = dst
.gas_comdat mem_memset
.globl mem_memset
mem_memset:
    movq %rdi, %r8
    movq %rsi, %rax
    movq %rdx, %rcx
    rep  stosb
    movq %r8, %rax
    ret

# rdi = a, rsi = b, rdx = n -> rax = 0 if equal, else (a[i] - b[i])
.gas_comdat mem_memcmp
.globl mem_memcmp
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

# rdi = a, rsi = b -> rax = 1 if equal else 0
.gas_comdat mem_streq
.globl mem_streq
mem_streq:
1:
    movzbl (%rdi), %eax
    movzbl (%rsi), %ecx
    cmpl   %ecx, %eax
    jne    2f
    testl  %eax, %eax
    jz     3f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    ret
3:
    movl   $1, %eax
    ret

# rdi = s, rsi = prefix -> rax = 1 if s starts with prefix else 0
.gas_comdat mem_starts_with
.globl mem_starts_with
mem_starts_with:
1:
    movzbl (%rsi), %ecx
    testl  %ecx, %ecx
    jz     3f
    movzbl (%rdi), %eax
    cmpl   %ecx, %eax
    jne    2f
    incq   %rdi
    incq   %rsi
    jmp    1b
2:
    xorl   %eax, %eax
    ret
3:
    movl   $1, %eax
    ret

# rdi = s, rsi = suffix -> rax = 1 if s ends with suffix else 0
.gas_comdat mem_ends_with
.globl mem_ends_with
mem_ends_with: # asmr-api: in: rdi, rsi | clobber: rax, rcx, rdx, rsi, rdi, r8, r9 | ret: rax
    movq %rdi, %r8
    movq %rsi, %r9
    mem_count_bytes %r8, %rcx
    mem_count_bytes %r9, %rdx
    cmpq %rdx, %rcx
    jb   6f
    subq %rdx, %rcx
    leaq (%r8,%rcx,1), %rdi
    movq %r9, %rsi
    jmp  mem_streq
6:
    xorl %eax, %eax
    ret

# rdi = haystack, rsi = needle -> rax = 1 if case-insensitive substring match else 0
.gas_comdat mem_contains_ci
.globl mem_contains_ci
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
.globl mem_strcpy
mem_strcpy: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
    mem_copy_cstr
    ret

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.gas_comdat mem_strcat
.globl mem_strcat
mem_strcat: # asmr-api: in: rdi, rsi | clobber: rax, rsi, rdi | ret: rax
1:
    cmpb $0, (%rdi)
    je   2f
    incq %rdi
    jmp  1b
2:
    mem_copy_cstr
    ret

.purgem mem_copy_cstr

# rdi = u64 value, rsi = out_buf (at least 21 bytes) -> rax = length (NUL terminated)
.gas_comdat mem_u64_to_dec
.globl mem_u64_to_dec
mem_u64_to_dec:
    pushq %rbx
    subq  $32, %rsp
    movq  %rdi, %rax
    leaq  31(%rsp), %r8
    movb  $0, (%r8)
    xorq  %rcx, %rcx
    movq  $10, %rbx
    testq %rax, %rax
    jnz   1f
    decq  %r8
    movb  $'0', (%r8)
    incq  %rcx
    jmp   2f
1:
    xorq  %rdx, %rdx
    divq  %rbx
    addb  $'0', %dl
    decq  %r8
    movb  %dl, (%r8)
    incq  %rcx
    testq %rax, %rax
    jnz   1b
2:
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
.globl mem_dec_to_u64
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
