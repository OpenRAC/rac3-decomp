#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_00191DB8();
extern void func_00191BE0(void *, s32, s32);
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00191A78);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00191BE0);
/* localdecomp:start func_00191DB8 */
typedef struct {
    u32 shift : 1;
    u32 caps : 1;
    u32 num : 1;
    u32 alt : 1;
} KeyMods_00191DB8;

typedef struct {
    u8 pad0[4];
    u8 key;
    u8 pad5[3];
    u16 led;
    u16 mod;
    u16 type;
} KeyEvent_00191DB8;

extern u32 func_00191A78(u8 key, KeyMods_00191DB8 mods, void *tbl, s32 n);

u32 func_00191DB8(KeyEvent_00191DB8 *ev, void *tbl, s32 n) {
    KeyMods_00191DB8 mods;
    u8 key;
    u32 flag = 0;
    u32 c;

    mods.shift = (ev->mod & 0x22) != 0;
    mods.caps = (ev->led >> 1) & 1;
    mods.alt = (ev->mod >> 6) & 1;
    mods.num = ev->led & 1;
    key = ev->key;
    if (ev->type == 3) {
        flag = 0x20000000;
    }
    if (ev->mod & 4) {
        return key | flag | 0x80000000;
    }
    c = func_00191A78(key, mods, tbl, n);
    if (c == 0) {
        c = key;
        flag |= 0x80000000;
    }
    return c | flag;
}
/* localdecomp:end func_00191DB8 */
