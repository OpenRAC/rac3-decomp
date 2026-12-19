#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
typedef struct File_00118720 {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
    void *seek;
    void *close;
    u8 pad30[0x24];
    Reent_00118720 *data;
} File_00118720;
/* --- end of declarations from other files --- */

extern s32 func_0011A8A0(File_00118720 *);

/* localdecomp:start func_0011F7E0 */
s32 func_0011F7E0(File_00118720 *file) {
    if ((file->flags & 9) == 9) {
        return func_0011A8A0(file);
    }
    return 0;
}
/* localdecomp:end func_0011F7E0 */
