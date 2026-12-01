# mem/mem.inc — Freestanding x86_64 memory, string & integer primitives (GAS, zero libc, zero syscalls)
# Namespace prefix: mem_

.ifndef MEM_INC
.equ MEM_INC, 1

# rdi = const char *s -> rax = length
.section .text.mem_strlen,"axG",@progbits,mem_strlen,comdat
.globl mem_strlen
mem_strlen:
    xorq %rax, %rax
1:
    cmpb $0, (%rdi,%rax,1)
    je   2f
    incq %rax
    jmp  1b
2:
    ret

# rdi = dst, rsi = src, rdx = n -> rax = dst
.section .text.mem_memcpy,"axG",@progbits,mem_memcpy,comdat
.globl mem_memcpy
mem_memcpy:
    movq %rdi, %rax
    movq %rdx, %rcx
    rep  movsb
    ret

# rdi = dst, rsi = byte, rdx = n -> rax = dst
.section .text.mem_memset,"axG",@progbits,mem_memset,comdat
.globl mem_memset
mem_memset:
    movq %rdi, %r8
    movq %rsi, %rax
    movq %rdx, %rcx
    rep  stosb
    movq %r8, %rax
    ret

# rdi = a, rsi = b, rdx = n -> rax = 0 if equal, else (a[i] - b[i])
.section .text.mem_memcmp,"axG",@progbits,mem_memcmp,comdat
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
.section .text.mem_streq,"axG",@progbits,mem_streq,comdat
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
.section .text.mem_starts_with,"axG",@progbits,mem_starts_with,comdat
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
.section .text.mem_ends_with,"axG",@progbits,mem_ends_with,comdat
.globl mem_ends_with
mem_ends_with:
    movq %rdi, %r8
    movq %rsi, %r9
    xorq %rcx, %rcx
1:
    cmpb $0, (%r8,%rcx,1)
    je   2f
    incq %rcx
    jmp  1b
2:
    xorq %rdx, %rdx
3:
    cmpb $0, (%r9,%rdx,1)
    je   4f
    incq %rdx
    jmp  3b
4:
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
.section .text.mem_contains_ci,"axG",@progbits,mem_contains_ci,comdat
.globl mem_contains_ci
mem_contains_ci:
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
    cmpl   $'A', %eax
    jl     21f
    cmpl   $'Z', %eax
    jg     21f
    addl   $32, %eax
21:
    cmpl   $'A', %ecx
    jl     22f
    cmpl   $'Z', %ecx
    jg     22f
    addl   $32, %ecx
22:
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

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.section .text.mem_strcpy,"axG",@progbits,mem_strcpy,comdat
.globl mem_strcpy
mem_strcpy:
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
    ret

# rdi = dst, rsi = src -> rax = ptr to NUL terminator of dst
.section .text.mem_strcat,"axG",@progbits,mem_strcat,comdat
.globl mem_strcat
mem_strcat:
1:
    cmpb $0, (%rdi)
    je   2f
    incq %rdi
    jmp  1b
2:
    movb (%rsi), %al
    movb %al, (%rdi)
    testb %al, %al
    jz   3f
    incq %rdi
    incq %rsi
    jmp  2b
3:
    movq %rdi, %rax
    ret

# rdi = u64 value, rsi = out_buf (at least 21 bytes) -> rax = length (NUL terminated)
.section .text.mem_u64_to_dec,"axG",@progbits,mem_u64_to_dec,comdat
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
.section .text.mem_dec_to_u64,"axG",@progbits,mem_dec_to_u64,comdat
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
