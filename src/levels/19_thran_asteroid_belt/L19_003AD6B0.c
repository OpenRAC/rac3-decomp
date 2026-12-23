#include "common.h"

/* localdecomp:start func_L19_003AD6B0 */
typedef struct { u8 pad0[0x80]; u8 x80[0x10]; u8 x90[0x10]; u8 pada0[0x35C - 0xA0]; u8 *x35C; s32 x360; u8 pad364[0x25C0 - 0x364]; u8 *x25C0; } G_3AD6B0;
typedef struct { u8 pad[0x18]; u8 *x18; } H_3AD6B0;
extern G_3AD6B0 D_001A4BE0;
extern H_3AD6B0 D_L19_001E8E40;
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001D5570[8];
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(void *, void *);
extern u8 *func_L01_0045B958(u8 *);

/* Tells whether a floor button counts as pressed: by its saved progress flag or a global flag,
   by the hero standing on it, or by one of a few moby classes using it as its ground. The hero's
   first press sets the flag and saves a checkpoint. */
s32 func_L19_003AD6B0(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    u8 *walker;
    s32 moby_class;
    H_3AD6B0 *hit;

    if (*(s32 *)(pvars + 0x20) != 0) {
        if (D_001BBC40[obj[0xB0] + D_001D545C * 16] & 0x80)
            return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (D_001D5570[*(s32 *)(pvars + 0x30)] != 0)
            return 1;
    }
    if (D_001A4BE0.x35C == obj) {
        if (D_001A4BE0.x360 >= 2)
            return 1;
    }
    if (func_L01_003FB640(obj + 0x10, 1, obj, *(f32 *)(obj + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24)) == 0)
        return 0;
    if (D_L19_001E8E40.x18 == 0)
        return 0;
    if (D_L19_001E8E40.x18 == D_001A4BE0.x25C0 && D_001A4BE0.x35C == obj) {
        if (*(s32 *)(pvars + 0x20) != 0) {
            func_L01_0043B510(obj[0xB0]);
            func_L01_004A3610(D_001A4BE0.x80, D_001A4BE0.x90);
        }
        return 1;
    }
    hit = &D_L19_001E8E40;
    if (*(u16 *)(hit->x18 + 0x34) & 0x20) {
        walker = func_L01_0045B958(hit->x18);
        if (walker != 0 && (*(u8 **)(walker + 0x88) == obj || *(u8 **)(walker + 0x84) == obj)) {
            moby_class = *(s16 *)(hit->x18 + 0xAA);
            if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0)
                return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L19_003AD6B0 */
