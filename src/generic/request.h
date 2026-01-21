/*
 * request.h
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <unistd.h>

mf_nodiscard mf_nonnull_all
static mf_always_inline int32_t read_request(
  mf_request_t *request, int fd)
{
  request->buffer.size = 0u;

  for (;;) {
    if (request->buffer.capacity == request->buffer.size) {
      if (request->buffer.capacity == UINT16_MAX)
        return MF_NO_MEMORY;
      // Example policy request on postfix.org  805 bytes
      // allocate 1024 bytes (+64 padding) and go with that initially
      // we also grow with 1024 bytes at once!
      uint32_t capacity = request->buffer.capacity + 1024u;
      char *data = request->buffer.data;
      if (!(data = realloc(data, capacity + MF_BLOCK_SIZE)))
        return MF_NO_MEMORY;
      request->buffer.capacity = capacity;
      request->buffer.data = data;
    }

    size_t capacity = request->buffer.capacity - request->buffer.size;
    char *data = request->buffer.data + request->buffer.size;
#if 0
    ssize_t size = recv(fd, data, capacity, 0);
#endif
    ssize_t size = read(fd, data, capacity);
    if (size < 0)
      switch (errno) {
        case EAGAIN:
#if defined(EWOULDBLOCK) && EWOULDBLOCK != EAGAIN
        case EWOULDBLOCK:
#endif
          return MF_WOULD_BLOCK;
        case EINTR:
          continue;
        default:
          // FIXME: Not connected seems the best way to handle all other
          //        errors too (ENOTSOCK, EBADF, ...)?
          //assert(errno == ENOTCONN);
          return MF_NOT_CONNECTED;
      }

    request->buffer.size += (uint32_t)size;
    if ((size_t)size != capacity)
      break;
  }

  return 0;
}

mf_nonnull_all
static mf_always_inline void parse_attributes(mf_request_t *request)
{
  uint64_t block_offset = 0u, name_offset = 0u, value_offset = 0u;
  uint64_t block_size = 64u;

  while (block_offset < request->buffer.size) {
    mf_i8x64_t input;
    mf_loadu_i8x64(&input, request->buffer.data + block_offset);

    uint64_t line_feeds = mf_find_i8x64(&input, '\n');
    uint64_t equal_signs = mf_find_i8x64(&input, '=');
    uint64_t mask = (request->buffer.size - block_offset) < 64llu;
    if (mask)
      block_size = request->buffer.size - block_offset;
    mask = (mask << block_size) - 1llu;

    line_feeds &= mask;
    equal_signs &= mask;

    while (line_feeds) {
      uint64_t count = mf_trailing_zeros_u64(line_feeds);
      uint64_t equal_sign = equal_signs & (line_feeds - 1);
      equal_signs ^= equal_sign;
      line_feeds = mf_clear_lowest_bit_u64(line_feeds);

      if (equal_sign && value_offset <= name_offset)
        value_offset = block_offset + mf_trailing_zeros_u64(equal_sign) + 1u;

      if (value_offset > name_offset) {
        const size_t name_size = (value_offset - name_offset) - 1u;
        const char *name = request->buffer.data + name_offset;
        const uint64_t value_size = (block_offset + count) - value_offset;
        const uint32_t id = find_attribute_id(name, name_size);
        request->attributes[id].offset = (uint16_t)value_offset;
        request->attributes[id].size = (uint16_t)value_size;
      }

      name_offset = block_offset + count + 1u;
    }

    if (equal_signs && value_offset <= name_offset)
      value_offset = block_offset + mf_trailing_zeros_u64(equal_signs) + 1u;

    block_offset += block_size;
  }
}

mf_nodiscard mf_nonnull_all
static mf_always_inline int32_t parse_request(mf_request_t *request, int fd)
{
  int32_t error;
  if ((error = read_request(request, fd)) < 0)
    return error;
  // Client request is terminated by an empty line.
  if (!(request->buffer.size >= 2 &&
        request->buffer.data[request->buffer.size - 1] == '\n' &&
        request->buffer.data[request->buffer.size - 2] == '\n'))
    return 0;

  memset(&request->attributes, 0, sizeof(request->attributes));
  parse_attributes(request);
  return (int32_t)request->buffer.size;
}
