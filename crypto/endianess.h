/////////////////////////////////////////////////////////////////////////////
// Name:        endianess.h
// Purpose:     Endianess aware uintXX_t <-> byte[] conversions (C & C++)
// Author:      Jan Buchholz
// Created:     2025-12-22
// Changed:     2026-12-23
/////////////////////////////////////////////////////////////////////////////

#ifndef ENDIANESS_ENDIANESS_H
#define ENDIANESS_ENDIANESS_H

#include <stdint.h>

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#  define IS_BIG_ENDIAN 1
#else
#  define IS_BIG_ENDIAN 0
#endif

union U16 { uint8_t b[2]; uint16_t u; };
union U32 { uint8_t b[4]; uint32_t u; };
union U64 { uint8_t b[8]; uint64_t u; };

/* ---Little Endian--- */
static uint16_t u16le_from_bytes(const uint8_t *b) {
    U16 u{};
    u.b[0] = b[0];
    u.b[1] = b[1];
#if IS_BIG_ENDIAN
    u.b[0] = b[1];
    u.b[1] = b[0];
#endif
    return u.u;
}
static uint16_t u16le_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U16 u{};
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
#if IS_BIG_ENDIAN
    u.b[0] = b[o + 1];
    u.b[1] = b[o];
#endif
    return u.u;
}
static void u16le_bytes_put(uint8_t *b, const uint16_t z) {
    U16 u{};
    u.u = z;
    b[0] = u.b[0];
    b[1] = u.b[1];
#if IS_BIG_ENDIAN
    b[0] = u.b[1];
    b[1] = u.b[0];
#endif
}
static void u16le_bytes_put_at(uint8_t *b, const uint16_t z, const uint32_t o) {
    U16 u{};
    u.u = z;
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
#if IS_BIG_ENDIAN
    b[o] = u.b[1];
    b[o + 1] = u.b[0];
#endif
}
static uint32_t u32le_from_bytes(const uint8_t *b) {
    U32 u{};
    u.b[0] = b[0];
    u.b[1] = b[1];
    u.b[2] = b[2];
    u.b[3] = b[3];
#if IS_BIG_ENDIAN
    u.b[0] = b[3];
    u.b[1] = b[2];
    u.b[2] = b[1];
    u.b[3] = b[0];
#endif
    return u.u;
}
static uint32_t u32le_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U32 u{};
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
    u.b[2] = b[o + 2];
    u.b[3] = b[o + 3];
#if IS_BIG_ENDIAN
    u.b[0] = b[o + 3];
    u.b[1] = b[o + 2];
    u.b[2] = b[o + 1];
    u.b[3] = b[o];
#endif
    return u.u;
}
static void u32le_bytes_put(uint8_t *b, const uint32_t z) {
    U32 u{};
    u.u = z;
    b[0] = u.b[0];
    b[1] = u.b[1];
    b[2] = u.b[2];
    b[3] = u.b[3];
#if IS_BIG_ENDIAN
    b[0] = u.b[3];
    b[1] = u.b[2];
    b[2] = u.b[1];
    b[3] = u.b[0];
#endif
}
static void u32le_bytes_put_at(uint8_t *b, const uint32_t z, const uint32_t o) {
    U32 u{};
    u.u = z;
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
    b[o + 2] = u.b[2];
    b[o + 3] = u.b[3];
#if IS_BIG_ENDIAN
    b[o] = u.b[3];
    b[o + 1] = u.b[2];
    b[o + 2] = u.b[1];
    b[o + 3] = u.b[0];
#endif
}
static uint64_t u64le_from_bytes(const uint8_t *b) {
    U64 u{};
    u.b[0] = b[0];
    u.b[1] = b[1];
    u.b[2] = b[2];
    u.b[3] = b[3];
    u.b[4] = b[4];
    u.b[5] = b[5];
    u.b[6] = b[6];
    u.b[7] = b[7];
#if IS_BIG_ENDIAN
    u.b[0] = b[7];
    u.b[1] = b[6];
    u.b[2] = b[5];
    u.b[3] = b[4];
    u.b[4] = b[3];
    u.b[5] = b[2];
    u.b[6] = b[1];
    u.b[7] = b[0];
#endif
    return u.u;
}
static uint64_t u64le_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U64 u{};
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
    u.b[2] = b[o + 2];
    u.b[3] = b[o + 3];
    u.b[4] = b[o + 4];
    u.b[5] = b[o + 5];
    u.b[6] = b[o + 6];
    u.b[7] = b[o + 7];
#if IS_BIG_ENDIAN
    u.b[0] = b[o + 7];
    u.b[1] = b[o + 6];
    u.b[2] = b[o + 5];
    u.b[3] = b[o + 4];
    u.b[4] = b[o + 3];
    u.b[5] = b[o + 2];
    u.b[6] = b[o + 1];
    u.b[7] = b[o];
#endif
    return u.u;
}
static void u64le_bytes_put(uint8_t *b, const uint64_t z) {
    U64 u{};
    u.u = z;
    b[0] = u.b[0];
    b[1] = u.b[1];
    b[2] = u.b[2];
    b[3] = u.b[3];
    b[4] = u.b[4];
    b[5] = u.b[5];
    b[6] = u.b[6];
    b[7] = u.b[7];
#if IS_BIG_ENDIAN
    b[0] = u.b[7];
    b[1] = u.b[6];
    b[2] = u.b[5];
    b[3] = u.b[4];
    b[4] = u.b[3];
    b[5] = u.b[2];
    b[6] = u.b[1];
    b[7] = u.b[0];
#endif
}
static void u64le_bytes_put_at(uint8_t *b, const uint64_t z, const uint32_t o) {
    U64 u{};
    u.u = z;
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
    b[o + 2] = u.b[2];
    b[o + 3] = u.b[3];
    b[o + 4] = u.b[4];
    b[o + 5] = u.b[5];
    b[o + 6] = u.b[6];
    b[o + 7] = u.b[7];
#if IS_BIG_ENDIAN
    b[o] = u.b[7];
    b[o + 1] = u.b[6];
    b[o + 2] = u.b[5];
    b[o + 3] = u.b[4];
    b[o + 4] = u.b[3];
    b[o + 5] = u.b[2];
    b[o + 6] = u.b[1];
    b[o + 7] = u.b[0];
#endif
}
/* ---Big Endian--- */
static uint16_t u16be_from_bytes(const uint8_t *b) {
    U16 u{};
    u.b[0] = b[1];
    u.b[1] = b[0];
#if IS_BIG_ENDIAN
    u.b[0] = b[0];
    u.b[1] = b[1];
#endif
    return u.u;
}
static uint16_t u16be_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U16 u{};
    u.b[0] = b[o + 1];
    u.b[1] = b[o];
#if IS_BIG_ENDIAN
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
#endif
    return u.u;
}
static void u16be_bytes_put(uint8_t *b, const uint16_t z) {
    U16 u{};
    u.u = z;
    b[0] = u.b[1];
    b[1] = u.b[0];
#if IS_BIG_ENDIAN
    b[0] = u.b[0];
    b[1] = u.b[1];
#endif
}
static void u16be_bytes_put_at(uint8_t *b, const uint16_t z, const uint32_t o) {
    U16 u{};
    u.u = z;
    b[o] = u.b[1];
    b[o + 1] = u.b[0];
#if IS_BIG_ENDIAN
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
#endif
}
static uint32_t u32be_from_bytes(const uint8_t *b) {
    U32 u{};
    u.b[0] = b[3];
    u.b[1] = b[2];
    u.b[2] = b[1];
    u.b[3] = b[0];
#if IS_BIG_ENDIAN
    u.b[0] = b[0];
    u.b[1] = b[1];
    u.b[2] = b[2];
    u.b[3] = b[3];
#endif
    return u.u;
}
static uint32_t u32be_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U32 u{};
    u.b[0] = b[o + 3];
    u.b[1] = b[o + 2];
    u.b[2] = b[o + 1];
    u.b[3] = b[o];
#if IS_BIG_ENDIAN
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
    u.b[2] = b[o + 2];
    u.b[3] = b[o + 3];
#endif
    return u.u;
}
static void u32be_bytes_put(uint8_t *b, const uint32_t z) {
    U32 u{};
    u.u = z;
    b[0] = u.b[3];
    b[1] = u.b[2];
    b[2] = u.b[1];
    b[3] = u.b[0];
#if IS_BIG_ENDIAN
    b[0] = u.b[0];
    b[1] = u.b[1];
    b[2] = u.b[2];
    b[3] = u.b[3];
#endif
}
static void u32be_bytes_put_at(uint8_t *b, const uint32_t z, const uint32_t o) {
    U32 u{};
    u.u = z;
    b[o] = u.b[3];
    b[o + 1] = u.b[2];
    b[o + 2] = u.b[1];
    b[o + 3] = u.b[0];
#if IS_BIG_ENDIAN
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
    b[o + 2] = u.b[2];
    b[o + 3] = u.b[3];
#endif
}
static uint64_t u64be_from_bytes(const uint8_t *b) {
    U64 u{};
    u.b[0] = b[7];
    u.b[1] = b[6];
    u.b[2] = b[5];
    u.b[3] = b[4];
    u.b[4] = b[3];
    u.b[5] = b[2];
    u.b[6] = b[1];
    u.b[7] = b[0];
#if IS_BIG_ENDIAN
    u.b[0] = b[0];
    u.b[1] = b[1];
    u.b[2] = b[2];
    u.b[3] = b[3];
    u.b[4] = b[4];
    u.b[5] = b[5];
    u.b[6] = b[6];
    u.b[7] = b[7];
#endif
    return u.u;
}
static uint64_t u64be_from_bytes_at(const uint8_t *b, const uint32_t o) {
    U64 u{};
    u.b[0] = b[o + 7];
    u.b[1] = b[o + 6];
    u.b[2] = b[o + 5];
    u.b[3] = b[o + 4];
    u.b[4] = b[o + 3];
    u.b[5] = b[o + 2];
    u.b[6] = b[o + 1];
    u.b[7] = b[o];
#if IS_BIG_ENDIAN
    u.b[0] = b[o];
    u.b[1] = b[o + 1];
    u.b[2] = b[o + 2];
    u.b[3] = b[o + 3];
    u.b[4] = b[o + 4];
    u.b[5] = b[o + 5];
    u.b[6] = b[o + 6];
    u.b[7] = b[o + 7];
#endif
    return u.u;
}
static void u64be_bytes_put(uint8_t *b, const uint64_t z) {
    U64 u{};
    u.u = z;
    b[0] = u.b[7];
    b[1] = u.b[6];
    b[2] = u.b[5];
    b[3] = u.b[4];
    b[4] = u.b[3];
    b[5] = u.b[2];
    b[6] = u.b[1];
    b[7] = u.b[0];
#if IS_BIG_ENDIAN
    b[0] = u.b[0];
    b[1] = u.b[1];
    b[2] = u.b[2];
    b[3] = u.b[3];
    b[4] = u.b[4];
    b[5] = u.b[5];
    b[6] = u.b[6];
    b[7] = u.b[7];
#endif
}
static void u64be_bytes_put_at(uint8_t *b, const uint64_t z, const uint32_t o) {
    U64 u{};
    u.u = z;
    b[o] = u.b[7];
    b[o + 1] = u.b[6];
    b[o + 2] = u.b[5];
    b[o + 3] = u.b[4];
    b[o + 4] = u.b[3];
    b[o + 5] = u.b[2];
    b[o + 6] = u.b[1];
    b[o + 7] = u.b[0];
#if IS_BIG_ENDIAN
    b[o] = u.b[0];
    b[o + 1] = u.b[1];
    b[o + 2] = u.b[2];
    b[o + 3] = u.b[3];
    b[o + 4] = u.b[4];
    b[o + 5] = u.b[5];
    b[o + 6] = u.b[6];
    b[o + 7] = u.b[7];
#endif
}
#endif //ENDIANESS_ENDIANESS_H