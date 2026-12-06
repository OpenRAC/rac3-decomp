#ifndef STRUCTS_TYHRRANOSIS_PATH_H
#define STRUCTS_TYHRRANOSIS_PATH_H

#include "common.h"

/* An entry ID is copied byte-for-byte into a child's parent link. Walking the
 * route interprets that byte as a signed index, with -1 marking a root. */
typedef union {
    s8 index;
    u8 encoded;
} PathSearchId;

typedef struct {
    PathSearchId id;
    s8 node;
    s8 entry;
    s8 exit;
    PathSearchId parent;
    u8 f, g, h;
} PathSearchEntry;

#endif
