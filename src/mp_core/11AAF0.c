#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011AAF0 */
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
extern s32 func_00120188();
extern s32 func_001201F0();
extern long func_00120270();
extern s32 func_001202D8();
void func_0011AAF0(F_118838 *ptr, s32 flags, s32 file, void *data) {
    ptr->p = 0;
    ptr->r = 0;
    ptr->w = 0;
    ptr->flags = flags;
    ptr->file = file;
    ptr->base = 0;
    ptr->size = 0;
    ptr->lbfsize = 0;
    ptr->cookie = ptr;
    ptr->read = func_00120188;
    ptr->write = func_001201F0;
    ptr->seek = func_00120270;
    ptr->close = func_001202D8;
    ptr->data = data;
}
/* localdecomp:end func_0011AAF0 */
