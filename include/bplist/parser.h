#ifndef BPLIST_PARSER_H
#define BPLIST_PARSER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>

/* Configuration */
#define MAX_OBJECT_SIZE (100 * 1000 * 1000) /* 100MB */
#define MAX_OBJECT_COUNT 32768
#define BPLIST_EPOCH 978307200 /* 2001-01-01 00:00:00 GMT in Unix timestamp */

/* Object Types */
typedef enum {
  BPLIST_NULL,
  BPLIST_BOOL,
  BPLIST_INT,
  BPLIST_UINT,
  BPLIST_REAL,
  BPLIST_DATE,
  BPLIST_DATA,
  BPLIST_STRING,
  BPLIST_UID,
  BPLIST_ARRAY,
  BPLIST_DICT
} bplist_type_t;

/* Forward declarations */
typedef struct bplist_node bplist_node_t;
typedef struct bplist_dict_entry bplist_dict_entry_t;

/* Generic value container */
typedef union {
  bool bool_val;
  int64_t int_val;
  uint64_t uint_val;
  double real_val;
  time_t date_val;
  struct {
    uint8_t *data;
    size_t length;
  } data_val;
  char *string_val;
  uint64_t uid_val;
  struct {
    bplist_node_t **elements;
    size_t count;
  } array_val;
  struct {
    bplist_dict_entry_t *entries;
    size_t count;
  } dict_val;
} bplist_value_t;

/* Node structure */
struct bplist_node {
  bplist_type_t type;
  bplist_value_t *value;
};

/* Dictionary entry */
struct bplist_dict_entry {
  char *key;
  bplist_node_t *value;
};

/* Public API */

/**
 * Parse a binary plist from a file.
 * @param filename Path to the plist file
 * @return Parsed root node, or NULL on error. Must be freed with
 * bplist_free_node()
 */
bplist_node_t *bplist_parse_file(const char *filename);

/**
 * Parse a binary plist from a memory buffer.
 * @param buffer Pointer to plist data
 * @param size Size of the buffer in bytes
 * @return Parsed root node, or NULL on error. Must be freed with
 * bplist_free_node()
 */
bplist_node_t *bplist_parse_buffer(uint8_t *buffer, size_t size);

/**
 * Free a parsed plist node and all its children.
 * @param node Node to free
 */
void bplist_free_node(bplist_node_t *node);

/**
 * Print a plist node to stdout (for debugging).
 * @param node Node to print
 * @param indent Indentation level
 */
void bplist_print_node(bplist_node_t *node, int indent);

/**
 * Get a value from a dictionary by key.
 * @param node Dictionary node
 * @param key Key to search for
 * @return Value node, or NULL if not found
 */
bplist_node_t *bplist_dict_get(bplist_node_t *node, const char *key);

/**
 * Get an element from an array by index.
 * @param node Array node
 * @param index Index of the element
 * @return Element node, or NULL if index out of bounds
 */
bplist_node_t *bplist_array_get(bplist_node_t *node, size_t index);

#endif // !BPLIST_PARSER_H
