/*
 * request.c
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#define _GNU_SOURCE
#include <sys/mman.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>
#include <stdlib.h>
#include <cmocka.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#include "valiant/kernel.h"
#include "valiant/request.h"
#include "valiant/macros.h"
#include "valiant/diagnostic.h"

#define request(x) \
  x(request, "smtpd_access_policy") \
  x(protocol_state, "RCPT") \
  x(protocol_name, "SMTP") \
  x(helo_name, "some.domain.tld") \
  x(queue_id, "8045F2AB23") \
  x(sender, "foo@bar.tld") \
  x(recipient, "bar@foo.tld") \
  x(recipient_count, "0") \
  x(client_address, "1.2.3.4") \
  x(client_name, "another.domain.tld") \
  x(reverse_client_name, "another.domain.tld") \
  x(instance, "123.456.7") \
  x(sasl_method, "plain") \
  x(sasl_username, "you") \
  x(sasl_sender, "") \
  x(size, "12345") \
  x(ccert_subject, "solaris9.porcupine.org") \
  x(ccert_issuer, "Wietse+20Venema") \
  x(ccert_fingerprint, "C2:9D:F4:87:71:73:73:D9:18:E7:C2:F3:C1:DA:6E:04") \
  x(encryption_protocol, "TLSv1/SSLv3") \
  x(encryption_cipher, "DHE-RSA-AES256-SHA") \
  x(encryption_keysize, "256") \
  x(etrn_domain, "") \
  x(stress, "") \
  x(ccert_pubkey_fingerprint, "68:B3:29:DA:98:93:E3:40:99:C7:D8:AD:5C:B9:C9:40") \
  x(client_port, "1234") \
  x(policy_context, "submission") \
  x(server_address, "10.3.2.1") \
  x(server_port, "54321") \
  x(compatibility_level, "major.minor.patch") \
  x(mail_version, "3.8.0")

#define attribute(_n, _v) #_n "=" _v "\n"
static const char postfix_example[] =
  request(attribute)
  "\n";
#undef attribute

#define attribute(_n, _v) \
  { mf_ ## _n, { sizeof(#_n)-1, #_n }, { sizeof(_v)-1, _v } },
static const struct {
  uint32_t id;
  struct { size_t size; const char *data; } name;
  struct { size_t size; const char *data; } value;
} attributes[] = {
  request(attribute)
};
#undef attribute


mf_diagnostic_push()
mf_gcc_diagnostic_disable(missing-prototypes)

/*!cmocka */
void postfix_example_request(void **state)
{
  (void)state;
  const mf_kernel_t *kernel = mf_select_kernel("haswell");
  assert_non_null(kernel);
  int fd = memfd_create("dummy", 0);
  write(fd, postfix_example, sizeof(postfix_example) - 1);
  lseek(fd, SEEK_SET, 0);

  mf_request_t request = { 0 };
  kernel->parse_request(&request, fd);

  printf("--------\n");
  printf("request:\n");
  printf("--------\n");
  printf("%s", postfix_example);

  printf("-----------\n");
  printf("attributes:\n");
  printf("-----------\n");
  for (size_t i=0, n=sizeof(attributes)/sizeof(attributes[0]); i < n; i++) {
    uint32_t id = attributes[i].id;
    const char *name = attributes[i].name.data;
    const char *value = request.buffer.data + request.attributes[id].offset;

    printf("%s: %.*s\n", name, request.attributes[id].size, value);
    assert_int_equal(
      request.attributes[id].size, attributes[i].value.size);
    assert_memory_equal(
      value, attributes[i].value.data, attributes[i].value.size);
  }
}

mf_diagnostic_pop()
