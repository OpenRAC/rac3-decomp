#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A070(void *, u32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0014A070 */
typedef struct {
    u8 *data;
    s32 size;
} GatherChunk_14A070;

typedef struct {
    GatherChunk_14A070 chunks[8];
    s32 total;
    s32 count;
} GatherList_14A070;

extern void *D_001A1B2C;
extern s32 func_00148030();
extern s32 func_001481C0();
extern void *func_0011D380(void *, const void *, u32);

s32 func_0014A070(void *header, u32 size, void *list) {
    GatherList_14A070 *gather = list;
    u8 *ptr1;
    u32 len1;
    u8 *ptr2;
    u32 len2;
    u8 *dst;
    s32 room;
    s32 i;
    u8 *src;
    s32 len;
    s32 n;

    if (func_00148030(D_001A1B2C, size + gather->total, &ptr1, &len1, &ptr2, &len2) != 0) {
        return -0x222;
    }
    dst = ptr1;
    room = len1;
    func_0011D380(dst, header, size);
    dst += size;
    room -= size;
    for (i = 0; i < gather->count; i++) {
        src = gather->chunks[i].data;
        len = gather->chunks[i].size;
        if (src == 0 || len <= 0) {
            continue;
        }
        n = len < room ? len : room;
        if (n != 0) {
            func_0011D380(dst, src, n);
            dst += n;
            src += n;
            len -= n;
            room -= n;
        }
        if (room == 0) {
            dst = ptr2;
            room = len2;
        }
        if (len != 0) {
            func_0011D380(dst, src, len);
            dst += len;
            room -= len;
        }
    }
    func_001481C0(D_001A1B2C, ptr1, ptr2);
    return 0;
}
/* localdecomp:end func_0014A070 */
