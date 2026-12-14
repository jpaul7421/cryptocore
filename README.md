# CryptoCore-32
A small 32-bit RISC ISA, assembler and cycle-counting simulator in C++17, with two crypto instructions:

- `QR a,b,c,d`: one ChaCha20 quarter round (assumed 4 cycles)
- `SIG rd,rs,n`: SHA-256 sigma function n (0 = Σ0, 1 = Σ1, 2 = σ0, 3 = σ1; assumed 1 cycle)

## Run
Needs g++ and make.

    make test    # test suite (normal and edge cases)
    make demo    # the two examples and latency sweeps; also writes the .asm files

Saved output is in `results/`.

## Layout
- `src/`: ISA, assembler, CPU (`cryptocore.hpp`), ChaCha20 and SHA-256 programs, demo
- `tests/`: test suite
- `asm/`: generated assembly programs
- `results/`: saved test and demo output
- `web/`: browser demo. Open `web/index.html`.

## Limitations
Cycle counts come from an assumed latency model, not a hardware design. No pipeline or hazard model.
Messages are limited to 4096 bytes. ChaCha20 alone provides no authentication.

## References
RFC 7539 (ChaCha20); FIPS 180-4 (SHA-256). Expected test values from OpenSSL and Python hashlib.

**Live demo:** https://jpaul7421.github.io/cryptocore/web/
