# `mem`

> **Zero-dependency, OS-independent freestanding x86_64 memory, string, and integer primitives for GNU Assembler (`gas`).**

Part of the foundational layer of the [`asmr`](https://github.com/asmrsh/asmr) ecosystem. Zero syscalls, zero libc, COMDAT dead-code elimination, verified with [`asff`](https://github.com/asmrsh/asff).

## Install

```sh
asmr add mem
```

## Primitives (`include/mem/mem.inc`)

- `mem_strlen(rdi=s) -> rax=len`
- `mem_memcpy(rdi=dst, rsi=src, rdx=n) -> rax=dst`
- `mem_memset(rdi=dst, rsi=byte, rdx=n) -> rax=dst`
- `mem_memcmp(rdi=a, rsi=b, rdx=n) -> rax=0 if equal, <0 or >0`
- `mem_streq(rdi=a, rsi=b) -> rax=1 if equal else 0`
- `mem_starts_with(rdi=s, rsi=prefix) -> rax=1 else 0`
- `mem_skip_prefix(rdi=s, rsi=prefix) -> rax=pointer after prefix, or 0 on mismatch` (0.3.2 development)
- `mem_contains_ci(rdi=haystack, rsi=needle) -> rax=1 else 0`
- `mem_strcpy(rdi=dst, rsi=src) -> rax=ptr to NUL`
- `mem_strcat(rdi=dst, rsi=src) -> rax=ptr to NUL`
- `mem_u64_to_dec(rdi=val, rsi=out_buf) -> rax=len`
- `mem_dec_to_u64(rdi=s) -> rax=val`

## License

MIT

## Documentation

[Project documentation](https://asmrsh.github.io/mem/) is generated from the package manifest and assembly source. Run `asmr docs` to open the same reference locally.
