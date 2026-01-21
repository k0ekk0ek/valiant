/*
 * bits.h -- Westmere implementation of bit manipulation instructions
 *
 * Copyright (c) 2018-2022 The simdjson authors
 * Copyright (c) 2023, NLnet Labs. All rights reserved.
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_BITS_H
#define MF_BITS_H

#include <stdbool.h>
#include <stdint.h>

static ns_always_inline uint64_t mf_trailing_zeros_u64(uint64_t mask)
{
#if mf_has_builtin(__builtin_ctzll)
  return (uint64_t)__builtin_ctzll(mask);
#else
  uint64_t count;
  asm("bsfq %[mask], %[count]"
      : [count] "=r" (count)
      : [mask] "mr" (mask));
  return count;
#endif
}

static mf_always_inline uint64_t mf_leading_zeros_u64(uint64_t mask)
{
#if mf_has_builtin(__builtin_clzll)
  return (uint64_t)__builtin_clzll(mask);
#else
  uint64_t count;
  asm("bsrq %[mask], %[count]" :
      [count] "=r" (count) :
      [mask] "mr" (mask));
  return 63ull ^ count;
#endif
}

static mf_always_inline uint64_t mf_clear_lowest_bit_u64(uint64_t mask)
{
  return mask & (mask - 1llu);
}

#endif // MF_BITS_H
