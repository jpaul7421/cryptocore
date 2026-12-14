// Shared test inputs.
#pragma once
#include <cstdio>
#include <string>
#include <vector>
#include "programs.hpp"

inline std::string hex(const std::vector<uint8_t>& v) {
    std::string s;
    char b[3];
    for (auto c : v) { std::snprintf(b, sizeof b, "%02x", c); s += b; }
    return s;
}
inline std::vector<uint8_t> bytes(const std::string& s) { return {s.begin(), s.end()}; }
inline std::vector<uint8_t> rfcKey() {
    std::vector<uint8_t> k(32);
    for (int i = 0; i < 32; ++i) k[i] = (uint8_t)i;
    return k;
}
const std::vector<uint8_t> NONCE = {0, 0, 0, 0, 0, 0, 0, 0x4a, 0, 0, 0, 0};
const std::string SUNSCREEN = "Ladies and Gentlemen of the class of '99: If I could offer you only one tip "
                              "for the future, sunscreen would be it.";
const std::string SUNSCREEN_CT = "6e2e359a2568f98041ba0728dd0d6981e97e7aec1d4360c20a27afccfd9fae0bf91b65c5524733ab8f593dabcd62b3571639d624e65152ab8f530c359f0861d807ca0dbf500d6a6156a38e088a22b65e52bc514d16ccf806818ce91ab77937365af90bbf74a35be6b40b8eedf2785e42874d";
