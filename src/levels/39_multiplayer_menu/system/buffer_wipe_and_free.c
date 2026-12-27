#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5C58 */
typedef struct WipedBuffer {
    /* 0x00 */ void *buf;
    /* 0x04 */ u32 count;
} WipedBuffer;
extern void mem_set_checked(void *, s32, u32);
extern void lib_free(void *);

/*
 * Wipes (`mem_set_checked`) and frees the buffer of a pointer and length pair. A null record or
 * null buffer is ignored. Returns 0.
 */
s32 buffer_wipe_and_free(WipedBuffer *rec) {
    if (rec == 0) {
        return 0;
    }
    if (rec->buf != 0) {
        mem_set_checked(rec->buf, 0, rec->count);
        lib_free(rec->buf);
    }
    return 0;
}
/* localdecomp:end func_L39_004F5C58 */
