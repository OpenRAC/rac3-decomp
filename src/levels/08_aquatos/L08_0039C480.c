#include "common.h"

/* types of func_L08_0039C480, from upstream's L08_0039B088.c */
typedef int s128_0039AA50 __attribute__((mode(TI)));

/* declared by functions of L08_0039B088.c, which this file was cut from */
extern void func_L08_0039C480(u8 *self);
extern s32 D_001D545C;
extern void func_L01_004450F0(void *, s32, s32);

/* declarations func_L08_0039C480's C had before it in L08_0039B088.c */
extern void func_0038CF68(f32, void *, void *);
/* localdecomp:start func_L08_0039C480 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_0039AA50.c */
#include "vu0.h"

extern s32 D_001D545C;
extern f32 D_L08_001DA8B8;
extern u8 D_1426E0[];
extern f32 D_L08_002F0F30[];
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_L01_0044A7D0(void *);
extern s32 func_L01_0041A4F0(void);
extern void func_L08_0039E658(void *);
extern void func_003C3938(void *, s32, s32);
extern void func_L01_004443E8(void *, s32, s32);

/* Splits the large enemy: plays two sounds and spawns two mobys of class 0x1968 to either side,
   passing on its target settings, then counts the kill. */
void func_L08_0039C480(u8 *moby) {
    vu0_v4 side_offset;
    u8 *pvars;
    u8 *child_pvars;
    u8 *child;
    f32 f;
    f32 g;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    func_003A52A0(0, 0, moby);
    func_003A52A0(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = func_003C24B0(0x1968, 0x260);
        if (child != 0) {
            *(s128_0039AA50 *)(child + 0xF0) = *(s128_0039AA50 *)(moby + 0xF0);
            func_L01_00456160(child, moby);
            *(u16 *)(child + 0x34) = *(u16 *)(child + 0x34) | 0x20;
            func_L01_0044A7D0(child);
            child[0xB0] = moby[0xB0];
            child_pvars = *(u8 **)(child + 0x68);
            *(s32 *)(child_pvars + 0x180) = *(s32 *)(pvars + 0x2C0);
            *(s32 *)(child_pvars + 0x188) = *(s32 *)(pvars + 0x2C8);
            *(f32 *)(child_pvars + 0x18C) = *(f32 *)(pvars + 0x2CC);
            *(f32 *)(child_pvars + 0x184) = *(f32 *)(pvars + 0x2C4);
            *(u8 **)(child_pvars + 0x1C) = child_pvars + 0x70;
            *(u8 **)(child_pvars + 0xC) = child_pvars + 0x160;
            *(u8 **)(child_pvars + 0x0) = child_pvars + 0x30;
            *(s16 *)(child_pvars + 0x36) = 25;
            f = (f32)child_pvars[0x44];
            if (func_L01_0041A4F0() != 0) {
                if (D_001D545C != 7 || D_1426E0[0x7B] == 0) {
                    g = f * D_L08_002F0F30[D_001D545C];
                } else {
                    g = f * D_L08_001DA8B8;
                }
            } else {
                g = f;
            }
            child_pvars[0x44] = (s32)g;
            f = (f32)child_pvars[0x45];
            if (func_L01_0041A4F0() != 0) {
                if (D_001D545C != 7 || D_1426E0[0x7B] == 0) {
                    g = f * D_L08_002F0F30[D_001D545C];
                } else {
                    g = f * D_L08_001DA8B8;
                }
            } else {
                g = f;
            }
            child_pvars[0x45] = (s32)g;
            func_L08_0039E658(child);
            *(f32 *)(child + 0x18) = *(f32 *)(child + 0x18) + 0.5f;
            func_L01_004450F0(child, 2, 1);
            *(s128_0039AA50 *)(child_pvars + 0x1E0) = *(s128_0039AA50 *)(pvars + 0x330);
            func_003C3938(child, 6, 0);
            *(s32 *)(child_pvars + 0x1DC) = i;
            *(s32 *)(child_pvars + 0x190) = 500;
            if (i == 0) {
                if (D_001D545C == 0x1C) {
                    func_0038CF68(1.0f, &side_offset, moby + 0xD0);
                } else {
                    func_0038CF68(0.57f, &side_offset, moby + 0xD0);
                }
            } else {
                if (D_001D545C == 0x1C) {
                    func_0038CF68(-1.0f, &side_offset, moby + 0xD0);
                } else {
                    func_0038CF68(-0.57f, &side_offset, moby + 0xD0);
                }
            }
            vec_add_ab(child + 0x10, &side_offset, moby + 0x10);
            *(s16 *)(child + 0xB6) = 0x14;
        }
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L08_0039C480 */
