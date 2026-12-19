#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001EB760[];
extern s32 func_001261D0(s32);

/* localdecomp:start func_00191640 */
s32 func_00191640(void) {
    if (!D_001EB760[12]) {
        return 0x80000000;
    }
    if (func_001261D0(D_001EB760[12]) == D_001EB760[12]) {
        D_001EB760[15] = 1;
        return 0;
    }
    return 0x80000000;
}
/* localdecomp:end func_00191640 */
/* localdecomp:start func_00191698 */
typedef struct {
    s16 words[5];
} KbInfo_00191698;

typedef struct {
    u8 pad00[6];
    KbInfo_00191698 info;
    s32 err;
    s32 handle;
    s32 id;
    s32 state;
    u8 pad20[0xF0];
} KbDev_00191698;

typedef struct {
    u8 pad00[0x2C];
    s32 sema;
    u8 pad30[0x10];
    s32 ndev;
    u8 pad44[4];
    s32 lowest;
    u8 pad4c[0x3C];
    KbDev_00191698 dev[1];
} Kb_00191698;

#define KB_00191698 ((Kb_00191698 *)D_001EB760)

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

s32 func_00191698(s32 id, KbInfo_00191698 *out) {
    KbDev_00191698 *dev;
    s32 i;

    if (id < 0 || out == 0) {
        return 0x80000004;
    }
    if (id < KB_00191698->lowest) {
        KB_00191698->lowest = id;
    }
    for (i = 0; i < KB_00191698->ndev; i++) {
        dev = &KB_00191698->dev[i];
        if (dev->state == 1) {
            func_001262A0(KB_00191698->sema);
            dev->state = 2;
            dev->id = id;
            func_00126280(KB_00191698->sema);
            *out = dev->info;
            return 0;
        }
        if (dev->id == id) {
            if (dev->state == 4) {
                return 0x80000005;
            }
            if (dev->state == 6) {
                return 0x80000006;
            }
            if (dev->state == 2) {
                return 0;
            }
        }
    }
    return 0x80000002;
}
/* localdecomp:end func_00191698 */
