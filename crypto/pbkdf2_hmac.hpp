/////////////////////////////////////////////////////////////////////////////
// Name:        pbkdf2_hmac.hpp
// Purpose:     PBKDF2 (Password-Based Key Derivation Function "2")
// Author:      Jan Buchholz
// Created:     2025-12-25
// Changed:     2026-12-26
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QVector>
#include <vector>
#include "endianess.h"
#include "hmac_sha256.hpp"

// requires C++23
inline std::vector<uint8_t> Pbkdf2Hmac(const std::vector<uint8_t> &passphrase, const std::vector<uint8_t> &salt,
    const int iterations, const int dklen) {
    const size_t blocks = (dklen + SHA256_DIGEST_SIZE - 1) / SHA256_DIGEST_SIZE;
    std::vector<uint8_t> result;
    result.reserve(blocks * SHA256_DIGEST_SIZE);
    std::vector<uint8_t> salt_block;
    salt_block.reserve(salt.size() + sizeof(int));
    for (uint32_t block_index = 1; block_index <= blocks; block_index++) {
        salt_block = salt;
        uint8_t be[sizeof(uint32_t)];
        u32be_bytes_put(be, block_index);
        salt_block.append_range(be);
        std::vector<uint8_t> u = HmacSha256(passphrase, salt_block);
        std::vector<uint8_t> t = u;
        for (int i = 1; i < iterations; i++) {
            u = HmacSha256(passphrase, u);
            for (int j = 0; j < SHA256_DIGEST_SIZE; j++) {
                t[j] ^= u[j];
            }
        }
        result.append_range(t);
    }
    result.resize(dklen);
    return result;
}
inline QVector<quint8> Pbkdf2Hmac(const QVector<quint8> &passphrase, const QVector<quint8> &salt,
                                  const int iterations, const int dklen) {
    return ToQVector(
        Pbkdf2Hmac(ToStdVector<uint8_t>(passphrase), ToStdVector<uint8_t>(salt), iterations, dklen)
    );
}

