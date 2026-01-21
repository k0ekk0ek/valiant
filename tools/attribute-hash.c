/*
 * attribute-hash.c -- Perfect hash generator for Postfix policy attributes
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ATTRIBUTE(name) { sizeof(name) - 1, name }

// FIXME: Might not be interested in all attributes?

// Attributes as listed at https://www.postfix.org/SMTPD_POLICY_README.html.
static const struct {
  size_t size;
  const char data[32];
} attributes[] = {
  // Postfix version 2.1 and later:
  ATTRIBUTE("request"),
  ATTRIBUTE("protocol_state"),
  ATTRIBUTE("protocol_name"),
  ATTRIBUTE("helo_name"),
  ATTRIBUTE("queue_id"),
  ATTRIBUTE("sender"),
  ATTRIBUTE("recipient"),
  ATTRIBUTE("recipient_count"),
  ATTRIBUTE("client_address"),
  ATTRIBUTE("client_name"),
  ATTRIBUTE("reverse_client_name"),
  ATTRIBUTE("instance"),
  // Postfix version 2.2 and later:
  ATTRIBUTE("sasl_method"),
  ATTRIBUTE("sasl_username"),
  ATTRIBUTE("sasl_sender"),
  ATTRIBUTE("size"),
  ATTRIBUTE("ccert_subject"),
  ATTRIBUTE("ccert_issuer"),
  ATTRIBUTE("ccert_fingerprint"),
  // Postfix version 2.3 and later:
  ATTRIBUTE("encryption_protocol"),
  ATTRIBUTE("encryption_cipher"),
  ATTRIBUTE("encryption_keysize"),
  ATTRIBUTE("etrn_domain"),
  // Postfix version 2.5 and later:
  ATTRIBUTE("stress"),
  // Postfix version 2.9 and later:
  ATTRIBUTE("ccert_pubkey_fingerprint"),
  // Postfix version 3.0 and later:
  ATTRIBUTE("client_port"),
  // Postfix version 3.1 and later:
  ATTRIBUTE("policy_context"),
  // Postfix version 3.2 and later:
  ATTRIBUTE("server_address"),
  ATTRIBUTE("server_port"),
  // Postfix version 3.8 and later:
  ATTRIBUTE("compatibility_level"),
  ATTRIBUTE("mail_version")
};

static const uint32_t attribute_count =
  sizeof(attributes) / sizeof(attributes[0]);

struct key {
  uint32_t used, index;
};

struct table {
  struct key keys[];
};

static void error(const char *message)
{
  fprintf(stderr, "%s\n", message);
  exit(EXIT_FAILURE);
}

static void usage(const char *name)
{
  fprintf(stderr, "Usage: %s SHIFT_BITS MASK_BITS\n", name);
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{

  if (argc != 3)
    usage(argv[0]);

  char *end;

  errno = 0;
  const uint64_t shift_bits = strtoul(argv[1], &end, 10);
  if (end == argv[1] || *end != '\0' || errno != 0)
    usage(argv[0]);

  errno = 0;
  const uint64_t mask_bits = strtoul(argv[2], &end, 10);
  if (end == argv[2] || *end != '\0' || errno != 0)
    usage(argv[0]);

  if (shift_bits >= 32 || mask_bits >= 32)
    error("please select lower bit counts");

  const size_t key_count = 1llu << mask_bits;
  const uint64_t mask = (1llu << mask_bits) - 1u;
  if (key_count < attribute_count)
    error("please increase number of mask bits");
  const size_t size = sizeof(struct table) + key_count * sizeof(struct key);

  struct table *table = malloc(size);
  if (!table)
    return EXIT_FAILURE;

  printf("attributes: %"PRIu32"\n", attribute_count);
  printf("shift_bits: %zu, mask_bits: %zu (table entries: %zu)\n",
    shift_bits, mask_bits, key_count);

  for (uint64_t magic = 5865u; magic > 0; magic--) {
    memset(table, 0, size);
    for (uint32_t i = 0; i < attribute_count; i++) {
      uint64_t key;
      memcpy(&key, attributes[i].data, sizeof(key));
      // many (almost) identical prefixes
      key = __builtin_bswap64(key);
      key += attributes[i].size;
      uint64_t hash = ((key * (magic)) >> shift_bits) & mask;
      if (table->keys[hash].used)
        goto next;
      table->keys[hash].used = 1;
      table->keys[hash].index = i;
    }

    printf("magic: %"PRIu64"\n", magic);
    printf("table:\n");
    for (size_t i = 0; i < key_count; i++) {
      printf("  %zu: ", i);
      if (table->keys[i].used)
        printf("%s\n", attributes[ table->keys[i].index ].data);
      else
        printf("unused\n");
    }
    return EXIT_SUCCESS;
next:
  }

  printf("no magic hash found\n");
  return EXIT_SUCCESS;
}
