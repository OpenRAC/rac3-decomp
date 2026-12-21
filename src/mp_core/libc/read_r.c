#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start read_r */
extern s32 mp_system_errno[];
extern s32 console_read();

/* read_r: Read up to bytes from descriptor into buffer. Return the count or -1 and copy any
 * system error to context. */
long read_r(void *context, s32 descriptor, void *buffer, s32 bytes)
{
    long result;

    mp_system_errno[0] = 0;
    if ((result = console_read(descriptor, buffer, bytes)) == -1 && mp_system_errno[0] != 0) {
        *(s32 *)context = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end read_r */

extern void *mp_libc_context[];
extern void heap_lock(void *);
extern void *realloc_r(void *, void *, u32);
extern void heap_unlock(void *);

/* localdecomp:start func_0011F1D8 */
/* realloc: Resize memory to bytes under the heap lock. Return the new pointer or null on
 * failure. */
void *func_0011F1D8(void *memory, u32 bytes) {
    void *result;

    heap_lock(mp_libc_context[0]);
    result = realloc_r(mp_libc_context[0], memory, bytes);
    heap_unlock(mp_libc_context[0]);
    return result;
}
/* localdecomp:end func_0011F1D8 */
TEXT_FILL(1);
