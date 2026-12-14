// Two complete programs for CryptoCore-32: ChaCha20 encryption and SHA-256.
// Each can be generated with plain base instructions or with the crypto instruction.
#pragma once
#include <string>
#include <cstdio>
#include <vector>
#include "chacha.hpp"

namespace prog {

struct Stats { uint64_t instrs, cycles; size_t words; };

inline std::string n(int v) { return std::to_string(v); }
inline std::string ins(const std::string& s) { return "    " + s + "\n"; }

// ---- ChaCha20 encryption ----
// Memory: 0..15 state (word 12 = counter), 16 = block count, 64.. plaintext, 1088.. ciphertext.
// r1..r16 working state, r17 round counter, r19 temp, r20 blocks left, r21 data offset.
constexpr int PT = 64, CT = 1088, MAX_BYTES = 4096;

inline std::string chachaAsm(bool useQr) {
    std::string s = "# ChaCha20 encrypt\n" + ins("LW r20, 16(r0)") + ins("BEQ r20, r0, done") + "block:\n";
    for (int i = 0; i < 16; ++i) s += ins("LW " + chacha::R(i) + ", " + n(i) + "(r0)");
    s += ins("ADDI r17, r0, 10") + "rounds:\n";
    for (auto* set : {chacha::COLS, chacha::DIAG})
        for (int q = 0; q < 4; ++q) s += useQr ? chacha::qrHw(set[q]) : chacha::qrSw(set[q]);
    s += ins("ADDI r17, r17, -1") + ins("BNE r17, r0, rounds");
    for (int i = 0; i < 16; ++i) {
        s += ins("LW r19, " + n(i) + "(r0)") + ins("ADD " + chacha::R(i) + ", " + chacha::R(i) + ", r19");
        s += ins("LW r19, " + n(PT + i) + "(r21)") + ins("XOR r19, r19, " + chacha::R(i));
        s += ins("SW r19, " + n(CT + i) + "(r21)");
    }
    s += ins("LW r19, 12(r0)") + ins("ADDI r19, r19, 1") + ins("SW r19, 12(r0)");  // counter++
    s += ins("ADDI r21, r21, 16") + ins("ADDI r20, r20, -1") + ins("BNE r20, r0, block");
    return s + "done:\n" + ins("HALT");
}

inline uint32_t le32(const uint8_t* p) {
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

inline std::vector<uint8_t> chachaEncrypt(const std::vector<uint8_t>& key, const std::vector<uint8_t>& nonce,
                                          uint32_t counter, const std::vector<uint8_t>& data, bool useQr,
                                          Stats* st = nullptr) {
    if (key.size() != 32 || nonce.size() != 12) throw std::runtime_error("need 32-byte key, 12-byte nonce");
    if (data.size() > MAX_BYTES) throw std::runtime_error("message too long");
    cc::CPU cpu(cc::assemble(chachaAsm(useQr)), 2112);
    const uint32_t c[4] = {0x61707865, 0x3320646e, 0x79622d32, 0x6b206574};
    for (int i = 0; i < 4; ++i) cpu.mem[i] = c[i];
    for (int i = 0; i < 8; ++i) cpu.mem[4 + i] = le32(&key[4 * i]);
    cpu.mem[12] = counter;
    for (int i = 0; i < 3; ++i) cpu.mem[13 + i] = le32(&nonce[4 * i]);
    cpu.mem[16] = (uint32_t)((data.size() + 63) / 64);
    for (size_t i = 0; i < data.size(); ++i) cpu.mem[PT + i / 4] |= (uint32_t)data[i] << (8 * (i % 4));
    cpu.run();
    std::vector<uint8_t> out(data.size());
    for (size_t i = 0; i < out.size(); ++i) out[i] = (uint8_t)(cpu.mem[CT + i / 4] >> (8 * (i % 4)));
    if (st) *st = {cpu.instrs, cpu.cycles, cpu.prog.size()};
    return out;
}

// ---- SHA-256 ----
// Memory: 0..63 schedule W, 64..127 constants K, 128..135 hash H, 136 = block count, 200.. padded message.
// r1..r8 = a..h, r9 message pointer, r10 blocks left, r11 t, r12..r18 temps.
inline std::string sigAsm(const std::string& rd, const std::string& rs, int sel, bool useSig) {
    if (useSig) return ins("SIG " + rd + ", " + rs + ", " + n(sel));
    static const int amt[4][3] = {{2, 13, 22}, {6, 11, 25}, {7, 18, 3}, {17, 19, 10}};
    std::string s = ins("ROL " + rd + ", " + rs + ", " + n(32 - amt[sel][0]));
    s += ins("ROL r18, " + rs + ", " + n(32 - amt[sel][1])) + ins("XOR " + rd + ", " + rd + ", r18");
    s += ins("ROL r18, " + rs + ", " + n(32 - amt[sel][2]));
    if (sel >= 2) {  // third term is a shift, not a rotate: rotate then mask off the top bits
        uint32_t mask = 0xFFFFFFFFu >> amt[sel][2];
        s += ins("LUI r17, " + n(mask >> 16)) + ins("ORI r17, r17, " + n(mask & 0xFFFF)) + ins("AND r18, r18, r17");
    }
    return s + ins("XOR " + rd + ", " + rd + ", r18");
}

inline std::string shaAsm(bool useSig) {
    std::string s = "# SHA-256\n" + ins("ADDI r9, r0, 200") + ins("LW r10, 136(r0)") + "block:\n";
    for (int i = 0; i < 16; ++i) s += ins("LW r12, " + n(i) + "(r9)") + ins("SW r12, " + n(i) + "(r0)");
    s += ins("ADDI r11, r0, 16") + ins("ADDI r16, r0, 64") + "sched:\n";
    s += ins("LW r12, -2(r11)") + sigAsm("r13", "r12", 3, useSig);
    s += ins("LW r12, -15(r11)") + sigAsm("r14", "r12", 2, useSig);
    s += ins("ADD r13, r13, r14") + ins("LW r12, -7(r11)") + ins("ADD r13, r13, r12");
    s += ins("LW r12, -16(r11)") + ins("ADD r13, r13, r12") + ins("SW r13, 0(r11)");
    s += ins("ADDI r11, r11, 1") + ins("BNE r11, r16, sched");
    for (int i = 0; i < 8; ++i) s += ins("LW r" + n(i + 1) + ", " + n(128 + i) + "(r0)");
    s += ins("ADDI r11, r0, 0") + "round:\n";
    s += sigAsm("r12", "r5", 1, useSig);                                                  // T1 = Sigma1(e)
    s += ins("XOR r13, r6, r7") + ins("AND r13, r13, r5") + ins("XOR r13, r13, r7");      // Ch(e,f,g)
    s += ins("ADD r12, r12, r13") + ins("ADD r12, r12, r8");
    s += ins("LW r13, 64(r11)") + ins("ADD r12, r12, r13") + ins("LW r13, 0(r11)") + ins("ADD r12, r12, r13");
    s += sigAsm("r14", "r1", 0, useSig);                                                  // T2 = Sigma0(a)
    s += ins("AND r13, r1, r2") + ins("OR r15, r1, r2") + ins("AND r15, r15, r3") + ins("OR r13, r13, r15");
    s += ins("ADD r14, r14, r13");                                                        // + Maj(a,b,c)
    s += ins("ADD r8, r7, r0") + ins("ADD r7, r6, r0") + ins("ADD r6, r5, r0") + ins("ADD r5, r4, r12");
    s += ins("ADD r4, r3, r0") + ins("ADD r3, r2, r0") + ins("ADD r2, r1, r0") + ins("ADD r1, r12, r14");
    s += ins("ADDI r11, r11, 1") + ins("BNE r11, r16, round");
    for (int i = 0; i < 8; ++i) {
        s += ins("LW r12, " + n(128 + i) + "(r0)") + ins("ADD r12, r12, r" + n(i + 1));
        s += ins("SW r12, " + n(128 + i) + "(r0)");
    }
    s += ins("ADDI r9, r9, 16") + ins("ADDI r10, r10, -1") + ins("BNE r10, r0, block");
    return s + ins("HALT");
}

inline std::string sha256(const std::string& msg, bool useSig, Stats* st = nullptr) {
    if (msg.size() > MAX_BYTES) throw std::runtime_error("message too long");
    std::vector<uint8_t> m(msg.begin(), msg.end());
    m.push_back(0x80);
    while (m.size() % 64 != 56) m.push_back(0);
    uint64_t bits = (uint64_t)msg.size() * 8;
    for (int i = 7; i >= 0; --i) m.push_back((uint8_t)(bits >> (8 * i)));
    cc::CPU cpu(cc::assemble(shaAsm(useSig)), 2112);
    static const uint32_t K[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    static const uint32_t H0[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                                   0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    for (int i = 0; i < 64; ++i) cpu.mem[64 + i] = K[i];
    for (int i = 0; i < 8; ++i) cpu.mem[128 + i] = H0[i];
    cpu.mem[136] = (uint32_t)(m.size() / 64);
    for (size_t i = 0; i < m.size(); ++i) cpu.mem[200 + i / 4] |= (uint32_t)m[i] << (24 - 8 * (i % 4));
    cpu.run();
    std::string out;
    char buf[9];
    for (int i = 0; i < 8; ++i) { std::snprintf(buf, sizeof buf, "%08x", cpu.mem[128 + i]); out += buf; }
    if (st) *st = {cpu.instrs, cpu.cycles, cpu.prog.size()};
    return out;
}

}  // namespace prog
