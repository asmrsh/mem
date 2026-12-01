# `asm-mem`

> **Zero-dependency, OS-independent freestanding x86_64 memory, string, and integer primitives for GNU Assembler (`gas`).**

Part of the foundational layer of the [`asmr`](https://github.com/asmrsh/asmr) ecosystem. Zero syscalls, zero libc, COMDAT dead-code elimination, verified with [`asff`](https://github.com/asmrsh/asff).

## Install

```sh
asmr add asm-mem
```

## Primitives (`include/asm-mem/mem.inc`)

- `asm_mem_strlen(rdi=s) -> rax=len`
- `asm_mem_memcpy(rdi=dst, rsi=src, rdx=n) -> rax=dst`
- `asm_mem_memset(rdi=dst, rsi=byte, rdx=n) -> rax=dst`
- `asm_mem_memcmp(rdi=a, rsi=b, rdx=n) -> rax=0 if equal, <0 or >0`
- `asm_mem_streq(rdi=a, rsi=b) -> rax=1 if equal else 0`
- `asm_mem_starts_with(rdi=s, rsi=prefix) -> rax=1 else 0`
- `asm_mem_contains_ci(rdi=haystack, rsi=needle) -> rax=1 else 0`
- `asm_mem_strcpy(rdi=dst, rsi=src) -> rax=ptr to NUL`
- `asm_mem_strcat(rdi=dst, rsi=src) -> rax=ptr to NUL`
- `asm_mem_u64_to_dec(rdi=val, rsi=out_buf) -> rax=len`
- `asm_mem_dec_to_u64(rdi=s) -> rax=val`

## License

MIT
