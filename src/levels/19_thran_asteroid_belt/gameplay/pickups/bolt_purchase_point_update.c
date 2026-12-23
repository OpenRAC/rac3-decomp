#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D3388 */
typedef struct { u8 pad[0x25C0]; u8 *x25C0; } H_3D3388;
typedef struct { u8 pad[0x5C4]; u16 x5C4; u16 x5C6; u32 x5C8; } G_3D3388;
extern H_3D3388 D_001A4BE0;
extern G_3D3388 D_001A7E18;
extern u8 D_00142CC3[];
extern s32 D_00142660[];
extern u8 *D_001A71A0[];
__asm__(".extern D_001D4C38, 4");
extern s32 D_001D4C38;
__asm__(".extern D_001D52FC, 4");
extern u8 *D_001D52FC;
__asm__(".extern D_L19_001DEC60, 4");
extern f32 D_L19_001DEC60;
__asm__(".extern D_L19_001DEC64, 4");
extern f32 D_L19_001DEC64;
extern u8 *D_L19_001DF71C;
extern u8 D_L19_001DEC68[];
extern u8 D_L19_001DEC70[];
extern u8 D_L19_001DEC80[];
extern u8 D_L19_001DEC90[];
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_00452658(s32, s32);
extern s32 func_L19_004438B0(u8 *);
extern void func_L01_004366A0(void *, s32);

/* Update of a purchase point: while the hero stands in front of it, it offers something for
   250,000 bolts and on confirmation triggers the moby named in its pvars. It is switched off
   once item 0x23 is owned. Standing on it for 7,500 and 9,000 frames, holding the cross button
   or in animation 13, also shows extra messages. */
void func_L19_003D3388(u8 *moby) {
    vu0_v4 to_hero;
    f32 facing;
    f32 max_height;
    f32 distance;
    G_3D3388 *help;
    u32 now;
    s32 idle_kind;

    switch (moby[0x20]) {
    case 0:
        if (D_00142CC3[0] != 0)
            *(u16 *)(moby + 0x7C) &= ~1;
        else
            *(u16 *)(moby + 0x7C) |= 1;
        moby[0x95] = 0;
        *(u16 *)(moby + 0x96) = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (D_00142CC3[0] != 0) {
            *(u16 *)(moby + 0x7C) &= ~1;
            break;
        }
        if ((moby[0x7C] ^ 1) & 1) {
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        vec_sub_ab(&to_hero, moby + 0x10, D_001A4BE0.x25C0 + 0x10);
        facing = func_0038CE68(&to_hero, D_001A4BE0.x25C0 + 0xC0);
        max_height = *(f32 *)(moby + 0x18) + D_L19_001DEC60;
        distance = func_0038CF38(moby + 0x10, D_001A4BE0.x25C0 + 0x10);
        if (0.0f < facing && *(f32 *)(D_001A4BE0.x25C0 + 0x18) <= max_height && distance < D_L19_001DEC64) {
            help = &D_001A7E18;
            if (help->x5C4 != 0) {
                now = (D_001D4C38 * 5 + 2) / 6;
                if (help->x5C8 + help->x5C6 >= now - 2) {
                    help->x5C6 = help->x5C6 + 1;
                    if (help->x5C6 >= 3000) {
                        func_L01_0041A5B0(0xCD1, 0x7B);
                        help->x5C6 = 0;
                    }
                } else {
                    if (help->x5C8 < now)
                        help->x5C8 = now;
                    help->x5C6 = 0;
                }
            } else {
                func_L01_0041A5B0(0xCD1, 0x7B);
            }
            if (D_00142660[0] >= 250000) {
                if (func_L01_00452560(0, 0, 0xF02, 1, 0, 0, 0) != 0 && (*(u32 *)(D_001D52FC + 0x1A4) & 0x10)) {
                    func_L01_00456230(D_L19_001DF71C + (**(s32 **)(moby + 0x68) << 8), 1);
                    *(u16 *)(moby + 0x7C) &= ~1;
                    func_L01_00452658(0, 0);
                    func_L01_004450F0(moby, 3, -1);
                    D_00142660[0] -= 250000;
                }
            } else {
                func_L01_00452560(0, 0, 0xF03, 1, 0, 0, 0);
            }
        }
        break;
    case 2:
        break;
    }
    if (func_L19_004438B0(moby) != 0) {
        if (D_001A71A0[0][0x42] == 13)
            idle_kind = 1;
        else
            idle_kind = (*(u32 *)(D_001D52FC + 0x1A0) & 0x40) ? 2 : 0;
        if (idle_kind != moby[0x95]) {
            moby[0x95] = idle_kind;
            *(u16 *)(moby + 0x96) = 0;
        } else if (idle_kind != 0) {
            *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
        }
        if (*(u16 *)(moby + 0x96) == 7500) {
            if (moby[0x95] == 1)
                func_L01_004366A0(D_L19_001DEC68, 100);
            else if (moby[0x95] == 2)
                func_L01_004366A0(D_L19_001DEC70, 100);
        } else if (*(u16 *)(moby + 0x96) == 9000) {
            if (moby[0x95] == 1)
                func_L01_004366A0(D_L19_001DEC80, 100);
            else if (moby[0x95] == 2)
                func_L01_004366A0(D_L19_001DEC90, 100);
            *(u16 *)(moby + 0x96) = 0;
        }
    } else {
        *(u16 *)(moby + 0x96) = 0;
    }
}
/* localdecomp:end func_L19_003D3388 */
