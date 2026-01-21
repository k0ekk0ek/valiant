/*
 * kernel.h
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_KERNEL_H
#define MF_KERNEL_H

#include <stdint.h>

#include "macros.h"

struct mf_request;

typedef struct mf_kernel mf_kernel_t;
struct mf_kernel {
  const char *name;
  uint32_t instruction_set;
  int32_t (*parse_request)(struct mf_request *, int fd);
};

mf_nodiscard mf_returns_nonnull
const mf_kernel_t *mf_select_kernel(const char *name);

#endif // MF_KERNEL_H
