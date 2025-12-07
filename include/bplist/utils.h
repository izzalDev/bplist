#ifndef BPLIST_PARSER_UTILS_H
#define BPLIST_PARSER_UTILS_H

#include <stddef.h>
#include <stdint.h>

uint64_t read_uint64_be(const uint8_t *buffer, size_t length);

#endif // !BPLIST_PARSER_UTILS_H
