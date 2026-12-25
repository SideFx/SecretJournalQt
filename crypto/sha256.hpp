/////////////////////////////////////////////////////////////////////////////
// Name:        sha256.hpp
// Purpose:     Sha256 C++ implementation based on Wikipedia's
//              pseudo code at https://en.wikipedia.org/wiki/SHA-2
// Author:      Jan Buchholz
// Created:     2025-??-??
// Changed:     2026-12-25
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <vector>
#include <string>
#include "common.hpp"
#include "endianess.h"

constexpr uint64_t SHA256_DIGEST_SIZE = 32;
constexpr uint64_t SHA256_CHUNK_SIZE = 64;

inline std::vector<uint8_t> ComputeSha256(const std::vector<uint8_t> &payload) {
    constexpr uint64_t rounds = 64;
    uint32_t r_array[] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    uint64_t i, j;
    const size_t msg_len = payload.size();
    uint64_t chunk_count = msg_len / SHA256_CHUNK_SIZE + 1;
    if (msg_len % SHA256_CHUNK_SIZE >= SHA256_CHUNK_SIZE - sizeof(uint64_t)) chunk_count++;
    const uint64_t bits = msg_len << 3;
    uint32_t chunk[64]; // = {};
    uint8_t mc[SHA256_CHUNK_SIZE * chunk_count];
    std::copy_n(payload.data(), msg_len, mc);
    mc[msg_len] = 0x80;
    for (i = msg_len + 1; i < chunk_count * SHA256_CHUNK_SIZE - sizeof(uint64_t); i++) mc[i] = 0x00;
    u64be_bytes_put_at(&mc[0], bits, i);
    uint64_t z = 0;
    for (uint64_t n = 0; n < chunk_count; n++) {
        uint32_t ha = r_array[0];
        uint32_t hb = r_array[1];
        uint32_t hc = r_array[2];
        uint32_t hd = r_array[3];
        uint32_t he = r_array[4];
        uint32_t hf = r_array[5];
        uint32_t hg = r_array[6];
        uint32_t hh = r_array[7];
        for (j = 0; j < 16; j++) {
            chunk[j] = u32be_from_bytes((uint8_t[]){ mc[z], mc[z + 1], mc[z + 2], mc[z + 3] });
            z += sizeof(uint32_t);
        }
        for (j = 16; j < rounds; j++) {
            chunk[j] = chunk[j - 16] + (ror32(chunk[j - 15], 7) ^ ror32(chunk[j - 15], 18) ^ (chunk[j - 15] >> 3)) +
                   chunk[j - 7] + (ror32(chunk[j - 2], 17) ^ ror32(chunk[j - 2], 19) ^ (chunk[j - 2] >> 10));
        }
        for (j = 0; j < rounds; j++) {
            constexpr uint32_t kArray256[] = {
                0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
                0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
                0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
                0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
                0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
                0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
                0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
                0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
            };
            const uint32_t t0 = hh + kArray256[j] + chunk[j] + ((he & hf) ^ (~he & hg)) +
                                (ror32(he, 6) ^ ror32(he, 11) ^ ror32(he, 25));
            const uint32_t t1 = (ror32(ha, 2) ^ ror32(ha, 13) ^ ror32(ha, 22)) +
                                ((ha & hb) ^ (ha & hc) ^ (hb & hc));
            hh = hg;
            hg = hf;
            hf = he;
            he = hd + t0;
            hd = hc;
            hc = hb;
            hb = ha;
            ha = t0 + t1;
        }
        r_array[0] += ha;
        r_array[1] += hb;
        r_array[2] += hc;
        r_array[3] += hd;
        r_array[4] += he;
        r_array[5] += hf;
        r_array[6] += hg;
        r_array[7] += hh;
    }
    i = 0;
    std::vector<uint8_t> result(SHA256_DIGEST_SIZE);
    for (j = 0; j < std::size(r_array); j++) {
        u32be_bytes_put_at(&result[0], r_array[j], i);
        i += sizeof(uint32_t);
    }
    return result;
}
inline std::vector<uint8_t> ComputeSha256(const std::string &payload) {
    return ComputeSha256(std::vector<uint8_t>(payload.begin(), payload.end()));
}
