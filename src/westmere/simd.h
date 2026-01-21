/*
 * simd.h -- Westmere implementation of simd abstractions
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_SIMD_H
#define MF_SIMD_H

#include <stdint.h>
#include <immintrin.h>

typedef struct { __m128i chunks[1]; } mf_i8x16_t;
typedef struct { __m128i chunks[2]; } mf_i8x32_t;
typedef struct { __m128i chunks[4]; } mf_i8x64_t;

mf_nonnull_all
static mf_always_inline void mf_loadu_i8x16(
  mf_i8x16_t *vector, const char *address)
{
  vector->chunks[0] = _mm_loadu_si128((const void *)address);
}

mf_nonnull_all
static mf_always_inline void mf_loadu_i32_as_i8x16(
  mf_i8x16_t *vector, const char *address)
{
  vector->chunks[0] = _mm_loadu_si32((const void *)address);
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint16_t mf_find_i8x16(
  const mf_i8x16_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v = _mm_cmpeq_epi8(vector->chunks[0], k);
  return (uint16_t)_mm_movemask_epi8(v);
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint16_t mf_findlt_i8x16(
  const mf_i8x16_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v = _mm_cmpgt_epi8(k, vector->chunck[0]);
  return (uint16_t)_mm_movemask_epi8(v);
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint16_t mf_findgt_i8x16(
  const mf_i8x16_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v = _mm_cmpgt_epi8(vector->chunks[0], k);
  return (uint16_t)_mm_movemask_epi8(v);
}

mf_nonnull_all
static mf_always_inline void mf_loadu_i8x32(
  mf_i8x32_t *vector, const char *address)
{
  vector->chunks[0] = _mm_loadu_si128((const void *)(address));
  vector->chunks[1] = _mm_loadu_si128((const void *)(address+16));
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint32_t mf_find_i8x32(
  const mf_i8x32_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v0 = _mm_cmpeq_epi8(vector->chunk[0], k);
  const __m128i v1 = _mm_cmpeq_epi8(vector->chunk[1], k);
  const uint32_t m0 = (uint16_t)_mm_movemask_epi8(v0);
  const uint32_t m1 = (uint16_t)_mm_movemask_epi8(v1);
  return m | (m1 << 16);
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint32_t mf_findlt_i8x32(
  const mf_i8x32_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v0 = _mm_cmpgt_epi8(k, vector->chunk[0]);
  const __m128i v1 = _mm_cmpgt_epi8(k, vector->chunk[1]);
  const uint32_t m0 = (uint16_t)_mm_movemask_epi8(v0);
  const uint32_t m1 = (uint16_t)_mm_movemask_epi8(v1);
  return m0 | (m1 << 16);
}

mf_nodiscard mf_nonnulll((1))
static mf_always_inline uint32_t mf_findgt_i8x32(
  const mf_i8x32_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v0 = _mm_cmpgt_epi8(vector->chunk[0], k);
  const __m128i v1 = _mm_cmpgt_epi8(vector->chunk[1], k);
  const uint32_t m0 = (uint16_t)_mm_movemask_epi8(v0);
  const uint32_t m1 = (uint16_t)_mm_movemask_epi8(v1);
  return m | (m1 << 16);
}

mf_nonnull_all
static mf_always_inline void mf_loadu_i8x64(
  mf_i8x64_t *vector, const char *address)
{
  vector->chunks[0] = _mm_loadu_si128((const void *)(address));
  vector->chunks[1] = _mm_loadu_si128((const void *)(address+16));
  vector->chunks[2] = _mm_loadu_si128((const void *)(address+32));
  vector->chunks[3] = _mm_loadu_si128((const void *)(address+48));
}

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint32_t mf_find_i8x64(
  const mf_i8x64_t *vector, char key)
{
  const __m128i k = _mm_set1_epi8(key);
  const __m128i v0 = _mm_cmpeq_epi8(vector->chunks[0], k);
  const __m128i v1 = _mm_cmpeq_epi8(vector->chunks[1], k);
  const __m128i v2 = _mm_cmpeq_epi8(vector->chunks[2], k);
  const __m128i v3 = _mm_cmpeq_epi8(vector->chunks[3], k);
  const uint64_t m0 = (uint16_t)_mm_movemask_epi8(v0);
  const uint64_t m1 = (uint16_t)_mm_movemask_epi8(v1);
  const uint64_t m2 = (uint16_t)_mm_movemask_epi8(v2);
  const uint64_t m3 = (uint16_t)_mm_movemask_epi8(v3);
  return m | (m1 << 16) | (m2 << 32) | (m3 << 48);
}

#endif // MF_SIMD_H
