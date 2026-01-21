/*
 * request.c
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <immintrin.h>

#include "valiant/error.h"
#include "valiant/macros.h"
#include "valiant/diagnostic.h"
#include "valiant/request.h"
#include "haswell/bits.h"
#include "haswell/simd.h"

extern const uint8_t *const mf_attribute_ids;
extern const mf_attribute_name_t *const mf_attribute_names;

static const int8_t masks[64] = {
  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

mf_nodiscard mf_nonnull((1))
static mf_always_inline uint32_t find_attribute_id(const char *name, size_t size)
{
  __m256i key = _mm256_loadu_si256((const void*)name);
  if (size > 32)
    size = 31;
  // mask off unwanted bytes
  __m256i mask = _mm256_loadu_si256((const void*)(&masks[32u - size]));
  key = _mm256_and_si256(key, mask);

  uint64_t hash = (uint64_t)_mm256_extract_epi64(key, 0);
  // bswap to make prefix more unique, use size to discriminate between keys
  // with identical prefix
  hash = htobe64(hash) + size;
  hash = ((hash * 5865u /* magic */) >> 12u) & 63u;

  const uint32_t id = mf_attribute_ids[hash];
  __m256i attribute = _mm256_loadu_si256((const void*)mf_attribute_names[id].data);

  if (_mm256_testc_si256(key, attribute))
    return id;
  return 0u;
}

#include "generic/request.h"

mf_diagnostic_push()
mf_gcc_diagnostic_disable(missing-prototypes)

mf_nodiscard mf_nonnull((1))
int32_t mf_parse_request_haswell(mf_request_t *request, int fd)
{
  return parse_request(request, fd);
}

mf_diagnostic_pop()
