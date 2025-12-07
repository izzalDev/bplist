#include "bplist/parser.h"
#include "bplist/utils.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

bplist_node_t *bplist_parse_buffer(uint8_t *buffer, size_t size) {
  /* Check header */
  if (size < 40 || memcmp(buffer, "bplist", 6) != 0) {
    fprintf(stderr, "Invalid binary plist header or size\n");
    return NULL;
  }

  /* Parse trailer (last 32 bytes) */
  const uint8_t *trailer = buffer + size - 32;
  uint8_t offset_size = trailer[6];
  uint8_t object_ref_size = trailer[7];
  uint64_t num_objects = read_uint64_be(trailer, 8);
  uint64_t top_object = read_uint64_be(trailer, 16);
  uint64_t offset_table_offset = read_uint64_be(trailer, 24);

  if (num_objects > MAX_OBJECT_COUNT) {
    fprintf(stderr, "Too many objects: %lu\n", num_objects);
  }

  return NULL;
}
