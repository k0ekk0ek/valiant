/*
 * bits.h -- Haswell implementation of bit manipulation instructions
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef MF_BITS_H
#define MF_BITS_H

#include <stdbool.h>
#include <stdint.h>
#include <immintrin.h>

static mf_always_inline uint32_t mf_trailing_zeros_u32(uint32_t mask)
{
  return _tzcnt_u32(mask);
}

static mf_always_inline uint64_t mf_trailing_zeros_u64(uint64_t mask)
{
  return _tzcnt_u64(mask);
}

static mf_always_inline uint64_t mf_leading_zeros_u64(uint64_t mask)
{
  return _lzcnt_u64(mask);
}

static mf_always_inline uint32_t mf_clear_lowest_bit_u32(uint32_t mask)
{
  return _blsr_u32(mask);
}

static mf_always_inline uint64_t mf_clear_lowest_bit_u64(uint64_t mask)
{
  return _blsr_u64(mask);
}

#endif // MF_BITS_H
