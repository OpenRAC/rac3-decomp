#include "common.h"

/* localdecomp:start func_L39_00620AF8 */
typedef struct { u8 pad0[0x1A14]; u8 f1A14; } O_00620AF8;
extern s32 func_L39_006626C8_00620AF8(void *, s32);
extern s32 func_L39_006625A8(void *, s32, s32, s32);
extern void func_L39_00662AA0(s32, void *, s32);

/* For a local hero, queues an end-of-effect event (type 8 when `alternate` is set, else 6)
   carrying two bytes, unless one of that type is already queued. */
void func_L39_00620AF8(O_00620AF8 *hero, s32 result_a, s32 alternate, s32 result_b) {
    u8 byte;
    s32 event;
    if (hero->f1A14 != 0) {
        if (alternate != 0) {
            if (func_L39_006626C8_00620AF8(hero, 8) == 0) {
                event = func_L39_006625A8(hero, 8, 0, 0);
                byte = result_a;
                func_L39_00662AA0(event, &byte, 1);
                byte = result_b;
                func_L39_00662AA0(event, &byte, 1);
            }
        } else {
            if (func_L39_006626C8_00620AF8(hero, 6) == 0) {
                event = func_L39_006625A8(hero, 6, 0, 0);
                byte = result_a;
                func_L39_00662AA0(event, &byte, 1);
                byte = result_b;
                func_L39_00662AA0(event, &byte, 1);
            }
        }
    }
}
/* localdecomp:end func_L39_00620AF8 */

/* localdecomp:start func_L39_00620BE8 */
void func_L01_00443EA0(s32, s32);

/* Gives 21 moby classes the interface data of class 0x171C (func_L01_00443EA0). */
void func_L39_00620BE8(void) {
    func_L01_00443EA0(0x18CB, 0x171C);
    func_L01_00443EA0(0x18CC, 0x171C);
    func_L01_00443EA0(0x18CF, 0x171C);
    func_L01_00443EA0(0x18CD, 0x171C);
    func_L01_00443EA0(0x1ADC, 0x171C);
    func_L01_00443EA0(0x16DB, 0x171C);
    func_L01_00443EA0(0x1CFC, 0x171C);
    func_L01_00443EA0(0x1E68, 0x171C);
    func_L01_00443EA0(0x1E07, 0x171C);
    func_L01_00443EA0(0x1CFB, 0x171C);
    func_L01_00443EA0(0x1E77, 0x171C);
    func_L01_00443EA0(0x1E78, 0x171C);
    func_L01_00443EA0(0x1CFD, 0x171C);
    func_L01_00443EA0(0x1CFE, 0x171C);
    func_L01_00443EA0(0x1E4C, 0x171C);
    func_L01_00443EA0(0x1E65, 0x171C);
    func_L01_00443EA0(0x1E4D, 0x171C);
    func_L01_00443EA0(0x1E69, 0x171C);
    func_L01_00443EA0(0x1E59, 0x171C);
    func_L01_00443EA0(0x1E7A, 0x171C);
    func_L01_00443EA0(0x1E83, 0x171C);
}
/* localdecomp:end func_L39_00620BE8 */

/* localdecomp:start func_L39_00620CF8 */
typedef struct {
    u8 pad0[30];
    s16 h30;
    u8 pad32[33 - 32];
    s8 b33;
    u8 pad34[128 - 34];
} Ent_00620CF8;
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00620CF8;
extern Ent_00620CF8 D_L39_0049C890[];
extern u8 D_L39_00483A00[];
extern s32 func_L39_00648AE0(u8 *, s32);

/* Returns the ammo a hero has for item `item` (-1 means the held item), read from its protected
   slot; 1 when the item's table row (the upgraded one if owned) has no ammo limit. */
s16 func_L39_00620CF8(u8 *hero, s32 item) {
    Ent_00620CF8 *row;
    Buf_00620CF8 raw;
    u8 *ammo_slot;
    u8 *slot;
    u8 *dst;
    u16 ammo;
    u32 a;
    u32 b;
    s32 index, phase, column, j;

    if (item == -1) {
        item = *(s32 *)(hero + 0x478);
    }
    if (func_L39_00648AE0(hero, item)) {
        row = &D_L39_0049C890[D_L39_0049C890[item].b33];
    } else {
        row = &D_L39_0049C890[item];
    }
    if (row->h30 == 0) {
        return 1;
    }
    ammo_slot = (u8 *)(item + (u32)hero);
    ammo_slot += 0x1A52;
    slot = ammo_slot;
    if (*slot == 0) {
        ammo = 0;
    } else {
        index = *slot;
        phase = ((u32)slot - index) & 7;
        column = index + 1;
        dst = raw.b;
        for (j = 0; j < 24; j += 3) {
            *dst++ = D_L39_00483A00[((phase + j) & 7) * 209 + column];
        }
        a = raw.w[0] ^ (u32)slot;
        b = raw.w[1] ^ a;
        raw.w[0] = a;
        raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        ammo = raw.h[2];
    }
    return ammo;
}
/* localdecomp:end func_L39_00620CF8 */
