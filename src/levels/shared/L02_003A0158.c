#include "common.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} C39E3B8;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} V39E3B8;
typedef struct {
    u8 pad0[36];
    C39E3B8 *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    V39E3B8 *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} M39E3B8;

typedef struct {
    s32 item_index;
    s32 alt_item_index;
    s32 progress;
    s32 helix_tighten;
    s32 helix_angle;
} V_003A0200;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} C_003A0200;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    C_003A0200 *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    V_003A0200 *f68;
} O_003A0200;

/* localdecomp:start func_L02_003A0158 */



extern M39E3B8 *D_L02_001DE99C[];
extern void func_L01_0033D0E8(M39E3B8 *);

/* Changes the state of an item moby of the machine: mode 0 brings it into play, mode 2 puts it
   away, and mode 1 calls func_L01_0033D0E8 on it first and then puts it away. */
void func_L02_003A0158(s32 item_index, s32 mode) {
    M39E3B8 *item = &D_L02_001DE99C[0][item_index];

    switch (mode) {
    case 0:
        item->unk34 &= ~0x100;
        item->unk98 = item->unk24->unk10;
        item->pVars->unkDC = 8;
        break;
    case 1:
        /* Falls through to case 2. */
        func_L01_0033D0E8(item);
    case 2:
        item->unk34 |= 0x100;
        item->unk98 = 0;
        item->pVars->unkDC = 2;
        break;
    }
}
/* localdecomp:end func_L02_003A0158 */

/* localdecomp:start func_L02_003A0200 */
extern M39E3B8 *D_L02_001DE99C[];
extern void func_L02_003A0158(s32, s32);
extern void func_003C3A10(O_003A0200 *, s32, s32, s32);
extern void func_L01_004450F0(O_003A0200 *, s32, s32);

/* Initializes the item machine: resets its effect values, scales it from its class, puts away
   both item mobys, rewinds the animation and enters state 1. */
void func_L02_003A0200(O_003A0200 *moby) {
    M39E3B8 *mobys = D_L02_001DE99C[0];
    V_003A0200 *pvars = moby->f68;
    s32 alt_index;

    pvars->progress = 0;
    pvars->helix_tighten = 0;
    pvars->helix_angle = 0;
    moby->f2C = moby->f24->f24 * 2.5f;
    *(s16 *)((u8 *)mobys + (pvars->item_index << 8) + 0x36) = 0x7F80;
    func_L02_003A0158(pvars->item_index, 1);
    alt_index = pvars->alt_item_index;
    if (alt_index != -1) {
        extern M39E3B8 *D_L02_001DE99C_g;
        *(s16 *)((u8 *)D_L02_001DE99C_g + (alt_index << 8) + 0x36) = 0x7F80;
        func_L02_003A0158(pvars->alt_item_index, 1);
    }
    if (moby->f43 != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    func_L01_004450F0(moby, 1, 1);
}
/* localdecomp:end func_L02_003A0200 */
