/////////////////////////////////////////////////////////////////////////////
// Name:        hmac_sha256.hpp
// Purpose:     HMAC (hash-based message authentication code)
// Author:      Jan Buchholz
// Created:     2025-12-25
// Changed:     2026-12-25
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QVector>
#include <vector>
#include "sha256.hpp"
#include "common.hpp"

// requires C++23
inline std::vector<uint8_t> HmacSha256(const std::vector<uint8_t> &key, const std::vector<uint8_t> &message) {
    std::vector<uint8_t> k;
    k.reserve(SHA256_CHUNK_SIZE);
    if (key.size() > SHA256_CHUNK_SIZE) {
        k = ComputeSha256(key);
    } else {
        k.append_range(key);
    }
    k.resize(SHA256_CHUNK_SIZE, 0x00);
    std::vector<uint8_t> ipad(SHA256_CHUNK_SIZE), opad(SHA256_CHUNK_SIZE);
    for (std::size_t i = 0; i < SHA256_CHUNK_SIZE; ++i) {
        ipad[i] = k[i] ^ 0x36;
        opad[i] = k[i] ^ 0x5C;
    }
    std::vector<uint8_t> inner;
    inner.reserve(SHA256_CHUNK_SIZE + message.size());
    inner.append_range(ipad);
    inner.append_range(message);
    std::vector<uint8_t> inner_hash = ComputeSha256(inner);
    std::vector<uint8_t> outer;
    outer.reserve(SHA256_CHUNK_SIZE + inner_hash.size());
    outer.append_range(opad);
    outer.append_range(inner_hash);
    return ComputeSha256(outer);
}
inline QVector<quint8> HmacSha256(const QVector<quint8> &key, const QVector<quint8> &message) {
    return ToQVector<quint8>(
        HmacSha256(ToStdVector<quint8>(key), ToStdVector<quint8>(message))
    );
}
