#include "common.h"

/* declared by functions of L39_0050D5B0.c, which this file was cut from */
extern char *func_L39_004F7510(char *, char *, s32);
extern void func_L39_0050DB08(void *, void *);

/* localdecomp:start func_L39_0050DB08 */
extern void *D_L39_0046F410[];
typedef struct S_0050DB08 { void *buf; s32 len; } S_0050DB08;
typedef struct N_0050DB08 { void **vt; S_0050DB08 *s; } N_0050DB08;
/* byte_sink_init: Initialises a byte sink object: it stores the sink record, clears the record (buffer 0, length 0) and sets the method table D_L39_0046F410.
 * Parameters: a0 the object, a1 the sink record. */
void func_L39_0050DB08(void *sink, void *rec)
{
    N_0050DB08 *a = sink;
    S_0050DB08 *s = rec;
    a->s = s;
    s->buf = 0;
    s->len = 0;
    a->vt = D_L39_0046F410;
}
/* localdecomp:end func_L39_0050DB08 */

/* localdecomp:start func_L39_0050DB28 */
typedef struct S_0050DB28 { char *buf; s32 len; } S_0050DB28;
typedef struct T_0050DB28 { s32 pad0; S_0050DB28 *s; } T_0050DB28;
extern char *func_L39_004F7590(s32);
/* byte_sink_store: Stores a copy of c bytes into the sink record when it is still empty: allocates the buffer and copies. Returns 0, 0x804 when the sink already holds data, or 0x803 when out of memory.
 * Parameters: a the sink, b the bytes, c their count. */
s32 func_L39_0050DB28(T_0050DB28 *sink, char *src, s32 count)
{
    S_0050DB28 *s;
    char *m;
    if (sink->s->buf != 0)
        return 0x804;
    m = func_L39_004F7590(count);
    sink->s->buf = m;
    if (m == 0)
        return 0x803;
    s = sink->s;
    s->len = count;
    func_L39_004F7510(s->buf, src, count);
    return 0;
}
/* localdecomp:end func_L39_0050DB28 */
