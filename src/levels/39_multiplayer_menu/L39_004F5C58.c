#include "common.h"

/* localdecomp:start func_L39_004F5C58 */
typedef struct S_004F5C58 { void *buf; u32 n; } S_004F5C58;
extern void func_L39_004F74E8(void *, s32, u32);
extern void func_L39_004F7620(void *);

/* buffer_wipe_and_free: Wipes (func_L39_004F74E8) and frees the buffer of a pointer and length pair. A null record or null buffer is ignored. Returns 0. */
s32 func_L39_004F5C58(S_004F5C58 *rec) {
    if (rec == 0) {
        return 0;
    }
    if (rec->buf != 0) {
        func_L39_004F74E8(rec->buf, 0, rec->n);
        func_L39_004F7620(rec->buf);
    }
    return 0;
}
/* localdecomp:end func_L39_004F5C58 */
