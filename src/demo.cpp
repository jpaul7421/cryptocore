// Demo of the two examples (input, expected, actual), then the latency sweep.
#include <fstream>
#include "common.hpp"

static void stats(const char* name, const prog::Stats& s) {
    std::printf("  %-12s program=%4zu words  instructions=%6llu  cycles=%6llu\n", name, s.words,
                (unsigned long long)s.instrs, (unsigned long long)s.cycles);
}

int main() {
    prog::Stats sw, hw;
    std::puts("EXAMPLE 1: ChaCha20 encryption (RFC 7539 section 2.4.2)");
    std::printf("Input:    %s\nExpected: %s\n", SUNSCREEN.c_str(), SUNSCREEN_CT.c_str());
    auto a = prog::chachaEncrypt(rfcKey(), NONCE, 1, bytes(SUNSCREEN), false, &sw);
    auto b = prog::chachaEncrypt(rfcKey(), NONCE, 1, bytes(SUNSCREEN), true, &hw);
    std::printf("Actual:   %s\nMatch: %s\n", hex(b).c_str(),
                hex(a) == SUNSCREEN_CT && hex(b) == SUNSCREEN_CT ? "YES" : "NO");
    stats("base ISA", sw);
    stats("with QR", hw);
    std::printf("  speedup %.2fx\n", (double)sw.cycles / hw.cycles);
    // QR runs once per quarter round, so cycles at latency L = instructions + (L-1) * QR count
    uint64_t qrs = (hw.cycles - hw.instrs) / (cc::QR_LATENCY - 1), swC = sw.cycles, hwI = hw.instrs;

    prog::Stats s2, h2;
    const std::string want = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
    std::puts("\nEXAMPLE 2: SHA-256 hash");
    std::printf("Input:    \"abc\"\nExpected: %s\n", want.c_str());
    auto c = prog::sha256("abc", false, &s2);
    auto d = prog::sha256("abc", true, &h2);
    std::printf("Actual:   %s\nMatch: %s\n", d.c_str(), c == want && d == want ? "YES" : "NO");
    stats("base ISA", s2);
    stats("with SIG", h2);
    std::printf("  speedup %.2fx\n", (double)s2.cycles / h2.cycles);

    std::puts("\nQR latency sweep (ChaCha20, same message)");
    for (int L : {1, 2, 4, 6, 8, 12, 16})
        std::printf("  latency %2d: %.2fx\n", L, (double)swC / (hwI + (L - 1) * qrs));
    std::puts("\nSIG latency sweep (SHA-256 \"abc\")");
    uint64_t sigs = 48 * 2 + 64 * 2;  // 48 schedule steps and 64 rounds, two SIGs each
    for (int L : {1, 2, 4, 6, 8})
        std::printf("  latency %2d: %.2fx\n", L, (double)s2.cycles / (h2.cycles + (L - 1) * sigs));

    std::ofstream("asm/chacha_sw.asm") << prog::chachaAsm(false);
    std::ofstream("asm/chacha_qr.asm") << prog::chachaAsm(true);
    std::ofstream("asm/sha256_sw.asm") << prog::shaAsm(false);
    std::ofstream("asm/sha256_sig.asm") << prog::shaAsm(true);
}
