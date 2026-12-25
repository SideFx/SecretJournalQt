/////////////////////////////////////////////////////////////////////////////
// Name:        common.cpp
// Purpose:     Utility functions
// Author:      Jan Buchholz
// Created:     2025-??-??
// Changed:     2026-12-25
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <cstdint>
#include <QVector>

#define BITS(x) sizeof(x) * 8

inline uint32_t rol32(const uint32_t a, const uint8_t n) {
    return (a << n) | (a >> (BITS(a) - n));
}
inline uint32_t ror32(const uint32_t a, const uint8_t n) {
    return (a >> n) | (a << (BITS(a) - n));
}
inline uint64_t ror64(const uint64_t x, const uint8_t n) {
    return (x >> n) | (x << (BITS(x) - n));
}
template<typename T>
inline QVector<T> ToQVector(const std::vector<T>& v) {
    return QVector<T>(v.begin(), v.end());
}
template<typename T>
inline std::vector<T> ToStdVector(const QVector<T>& v) {
    return std::vector<T>(v.begin(), v.end());
}
inline std::vector<uint8_t> QStringToStdVector(QString s) {
    QByteArray utf8 = s.toUtf8();
    return std::vector<uint8_t> (utf8.begin(), utf8.end());
}
inline constexpr size_t SALT_SIZE = 32;
inline constexpr size_t HMAC_KEYSIZE = 32;
inline constexpr size_t HMAC_DIGEST_SIZE = 32;
inline constexpr size_t PBKDF2_ITERATIONS = 250000;
