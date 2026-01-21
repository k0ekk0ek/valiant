/*
 * kernel.c
 *
 * Copyright (c) 2026, Jeroen Koekkoek.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <stdint.h>
#include <strings.h>

#include "valiant/kernel.h"
#include "generic/isadetection.h"

extern int32_t mf_parse_request_haswell(struct mf_request *, int);

#if 0
#if HAVE_WESTMERE
extern int32_t mf_parse_request_westmere(struct mf_request *, int);
#endif

extern int32_t mf_parse_request_fallback(struct mf_request *, int);
#endif

static const mf_kernel_t kernels[] = {
  { "haswell", AVX2, mf_parse_request_haswell },
#if 0
#if MF_HAVE_WESTMERE
  { "westmere", SSE42 | PCLMULQDQ, mf_parse_request_westmere },
#endif
  { "fallback", DEFAULT, mf_parse_request_fallback }
#endif
};


const mf_kernel_t *mf_select_kernel(const char *name)
{
  const uint32_t supported = detect_supported_architectures();
  const size_t length = sizeof(kernels) / sizeof(kernels[0]);
  size_t choice = 0;

  for (; name && choice < length; choice++)
    if (strcasecmp(name, kernels[choice].name) == 0)
      break;

  if (choice == length)
    choice = 0;

  for (; choice < length; choice++)
    if ((kernels[choice].instruction_set & supported) == kernels[choice].instruction_set)
      return &kernels[choice];

  return &kernels[length - 1];
}
