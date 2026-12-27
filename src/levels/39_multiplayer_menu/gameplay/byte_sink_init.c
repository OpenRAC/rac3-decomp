#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0050D5B0.c, which this file was cut from */
extern char *mem_copy_checked(char *, char *, s32);
extern void byte_sink_init(void *, void *);

/* localdecomp:start func_L39_0050DB08 */
extern void *byte_sink_methods[];
typedef struct ByteSinkRecord {
    /* 0x00 */ void *buf;
    /* 0x04 */ s32 len;
} ByteSinkRecord;
typedef struct ByteSink {
    /* 0x00 */ void **vt;
    /* 0x04 */ ByteSinkRecord *s;
} ByteSink;
/*
 * Initialises a byte sink object: it stores the sink record, clears the record (buffer 0, length
 * 0) and sets the method table `byte_sink_methods`. Parameters: a0 the object, a1 the sink record.
 */
void byte_sink_init(void *sink, void *rec)
{
    ByteSink *a = sink;
    ByteSinkRecord *s = rec;
    a->s = s;
    s->buf = 0;
    s->len = 0;
    a->vt = byte_sink_methods;
}
/* localdecomp:end func_L39_0050DB08 */

/* localdecomp:start func_L39_0050DB28 */
typedef struct S_0050DB28 {
    /* 0x00 */ char *buf;
    /* 0x04 */ s32 len;
} S_0050DB28;
typedef struct T_0050DB28 {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ S_0050DB28 *s;
} T_0050DB28;
extern char *lib_malloc(s32);
/*
 * Stores a copy of c bytes into the sink record when it is still empty: allocates the buffer and
 * copies. Returns 0, 0x804 when the sink already holds data, or 0x803 when out of memory.
 * Parameters: a the sink, b the bytes, c their count.
 */
s32 byte_sink_store(T_0050DB28 *sink, char *src, s32 count)
{
    S_0050DB28 *s;
    char *m;
    if (sink->s->buf != 0)
        return 0x804;
    m = lib_malloc(count);
    sink->s->buf = m;
    if (m == 0)
        return 0x803;
    s = sink->s;
    s->len = count;
    mem_copy_checked(s->buf, src, count);
    return 0;
}
/* localdecomp:end func_L39_0050DB28 */
