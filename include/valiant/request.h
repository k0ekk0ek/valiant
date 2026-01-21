/*
 * request.h
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_REQUEST_H
#define MF_REQUEST_H

enum mf_attribute_id {
  // Postfix version 2.1 and later:
  mf_request = 1u,
  mf_protocol_state,
  mf_protocol_name,
  mf_helo_name,
  mf_queue_id,
  mf_sender,
  mf_recipient,
  mf_recipient_count,
  mf_client_address,
  mf_client_name,
  mf_reverse_client_name,
  mf_instance,
  // Postfix version 2.2 and later:
  mf_sasl_method,
  mf_sasl_username,
  mf_sasl_sender,
  mf_size,
  mf_ccert_subject,
  mf_ccert_issuer,
  mf_ccert_fingerprint,
  // Postfix version 2.3 and later:
  mf_encryption_protocol,
  mf_encryption_cipher,
  mf_encryption_keysize,
  mf_etrn_domain,
  // Postfix version 2.5 and later:
  mf_stress,
  // Postfix version 2.9 and later:
  mf_ccert_pubkey_fingerprint,
  // Postfix version 3.0 and later:
  mf_client_port,
  // Postfix version 3.1 and later:
  mf_policy_context,
  // Postfix version 3.2 and later:
  mf_server_address,
  mf_server_port,
  // Postfix version 3.8 and later:
  mf_compatibility_level,
  mf_mail_version
};

typedef struct mf_attribute_name mf_attribute_name_t;
struct mf_attribute_name {
  char data[32];
};

extern const mf_attribute_name_t *const mf_attribute_names;

typedef struct mf_request mf_request_t;
struct mf_request {
  // Reference by attribute id to avoid massive switch statements.
  // Discard requests that execeed 65k in size.
  struct {
    uint16_t size, offset;
  } attributes[32];
  struct {
    uint32_t size, capacity;
    char *data;
  } buffer;
};

#endif // MF_REQUEST_H
