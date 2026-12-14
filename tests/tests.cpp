// Test suite: normal and edge cases. Expected values come from RFC 7539, OpenSSL and Python hashlib.
#include <functional>
#include "common.hpp"

static int passed = 0, total = 0;
static void check(const std::string& name, const std::function<bool()>& f) {
    bool ok = false;
    try { ok = f(); } catch (const std::exception& e) { std::printf("  exception: %s\n", e.what()); }
    ++total;
    passed += ok;
    std::printf("%2d. %s  %s\n", total, ok ? "PASS" : "FAIL", name.c_str());
}
static bool throws(const std::function<void()>& f) {
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}
static cc::CPU runAsm(const std::string& src) { cc::CPU c(cc::assemble(src)); c.run(); return c; }

// encrypt both ways and compare with the expected ciphertext
static bool enc(const std::vector<uint8_t>& pt, const std::string& want) {
    for (bool q : {false, true})
        if (hex(prog::chachaEncrypt(rfcKey(), NONCE, 1, pt, q)) != want) return false;
    return true;
}
static bool sha(const std::string& msg, const std::string& want) {
    return prog::sha256(msg, false) == want && prog::sha256(msg, true) == want;
}

int main() {
    const std::string z65 = "224f51f3401bd9e12fde276fb8631ded8c131f823d2c06e27e4fcaec9ef3cf788a3b0aa372600a92b57974cded2b9334794cba40c63e34cdea212c4cf07d41b769";
    const std::string z200 = "224f51f3401bd9e12fde276fb8631ded8c131f823d2c06e27e4fcaec9ef3cf788a3b0aa372600a92b57974cded2b9334794cba40c63e34cdea212c4cf07d41b769a6749f3f630f4122cafe28ec4dc47e26d4346d70b98c73f3e9c53ac40c5945398b6eda1a832c89c167eacd901d7e2bf363740373201aa188fbbce83991c4edc8ed064c6e939d403175eee14750f3e5a9ae8b46c14dad4a9628caaf064a21d00a7253adf8cf8eb0986c3e6872c6de654d8076cb9aa19c17413d86bc0ed56b13aed3f5e7fa8d095c";

    check("ChaCha20: RFC 7539 2.4.2 message (114 bytes, 2 blocks)", [] { return enc(bytes(SUNSCREEN), SUNSCREEN_CT); });
    check("ChaCha20: empty message", [] { return enc({}, ""); });
    check("ChaCha20: 1 byte", [&] { return enc(std::vector<uint8_t>(1, 0), z65.substr(0, 2)); });
    check("ChaCha20: exactly 64 bytes", [&] { return enc(std::vector<uint8_t>(64, 0), z65.substr(0, 128)); });
    check("ChaCha20: 65 bytes (crosses block boundary)", [&] { return enc(std::vector<uint8_t>(65, 0), z65); });
    check("ChaCha20: 200 bytes (4 blocks)", [&] { return enc(std::vector<uint8_t>(200, 0), z200); });
    check("ChaCha20: decrypt(encrypt(x)) == x", [] {
        auto c = prog::chachaEncrypt(rfcKey(), NONCE, 1, bytes(SUNSCREEN), true);
        return prog::chachaEncrypt(rfcKey(), NONCE, 1, c, true) == bytes(SUNSCREEN);
    });
    check("SHA-256: empty string", [] { return sha("", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"); });
    check("SHA-256: \"abc\"", [] { return sha("abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"); });
    check("SHA-256: 55 bytes (largest 1-block message)", [] {
        return sha(std::string(55, 'a'), "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318"); });
    check("SHA-256: 56 bytes (padding forces 2nd block)", [] {
        return sha(std::string(56, 'a'), "b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a"); });
    check("SHA-256: 1000 bytes (16 blocks)", [] {
        return sha(std::string(1000, 'a'), "41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3"); });
    check("CPU: ADD wraps at 32 bits", [] {
        return runAsm("ADDI r1,r0,-1\nADDI r2,r0,1\nADD r3,r1,r2\nHALT").r[3] == 0; });
    check("CPU: r0 stays zero", [] { return runAsm("ADDI r0,r0,7\nHALT").r[0] == 0; });
    check("CPU: ROL amount is taken mod 32", [] { return runAsm("ADDI r1,r0,5\nROL r2,r1,32\nHALT").r[2] == 5; });
    check("Assembler: unknown instruction rejected", [] { return throws([] { cc::assemble("FOO r1,r2,r3"); }); });
    check("Assembler: register r32 rejected", [] { return throws([] { cc::assemble("ADD r32,r1,r2"); }); });
    check("Assembler: missing operand rejected", [] { return throws([] { cc::assemble("ADD r1,r2"); }); });
    check("Assembler: QR with repeated register rejected", [] { return throws([] { cc::assemble("QR r1,r1,r2,r3"); }); });
    check("CPU: bad SIG selector rejected", [] { return throws([] { runAsm("SIG r1,r2,4\nHALT"); }); });
    check("CPU: out-of-range memory access rejected", [] { return throws([] { runAsm("LW r1,5000(r0)\nHALT"); }); });

    std::printf("\n%d/%d tests passed\n", passed, total);
    return passed == total ? 0 : 1;
}
