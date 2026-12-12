# `mem`

<!-- readmeter:views -->
![README](https://github.com/LIghtJUNction/gh-readmeter/releases/download/portfolio-readmeters/repo-1479847323.gif)![README views (estimated)](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fapi.github.com%2Frepos%2FLIghtJUNction%2Fgh-readmeter%2Freleases%2Fassets%2F872175378&query=%24.download_count&label=README%20%E6%9F%A5%E7%9C%8B%E6%AC%A1%E6%95%B0%EF%BC%88%E4%BC%B0%E7%AE%97%EF%BC%89&style=flat-square&labelColor=24292f&color=087f70)
<!-- /readmeter:views -->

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
