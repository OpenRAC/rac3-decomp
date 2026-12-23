#include "common.h"

/* declared by functions of L08_0039D188.c, which this file was cut from */
extern s32 func_L08_0039E658(u8 *);
extern void func_L08_0039E8C8(u8 *);
extern void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L08_0039E8C8 */
#include "vu0.h"
typedef int q_0039E8C8 __attribute__((mode(TI)));
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_0044A7D0(u8 *);
extern s32 func_L01_0041A4F0(void);
extern s32 func_L08_0039E658(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3938(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern f32 D_001DA8B8_sda;
__asm__(".extern D_001DA8B8_sda, 4");
extern u8 D_001426E0[];
extern f32 D_L08_002F0F30[];

/* Scales a damage byte by the level's factor while challenge mode is on. */
static __inline__ u8 scale_0039E8C8(u8 value) {
    f32 base = value;
    f32 scaled;
    if (func_L01_0041A4F0() != 0) {
        if (D_001D545C_sda != 7 || D_001426E0[0x7B] == 0) {
            scaled = base * D_L08_002F0F30[D_001D545C_sda];
        } else {
            scaled = base * D_001DA8B8_sda;
        }
    } else {
        scaled = base;
    }
    return scaled;
}

/* Splits the medium enemy: spawns two mobys of class 0x1969 to either side, passing on its
   target settings, then counts the kill and clears flag 0x20. */
void func_L08_0039E8C8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *child;
    u8 *child_pvars;
    s32 i;
    vu0_v4 side_offset;

    func_003A52A0(0, 0, moby);
    func_003A52A0(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = func_003C24B0(0x1969, 0x260);
        if (child == 0) continue;
        *(q_0039E8C8 *)(child + 0xF0) = *(q_0039E8C8 *)(moby + 0xF0);
        func_L01_00456160(child, moby);
        *(u16 *)(child + 0x34) |= 0x20;
        func_L01_0044A7D0(child);
        child[0xB0] = moby[0xB0];
        child_pvars = *(u8 **)(child + 0x68);
        *(s32 *)(child_pvars + 0x180) = *(s32 *)(pvars + 0x180);
        *(s32 *)(child_pvars + 0x188) = *(s32 *)(pvars + 0x188);
        *(f32 *)(child_pvars + 0x18C) = *(f32 *)(pvars + 0x18C);
        *(f32 *)(child_pvars + 0x184) = *(f32 *)(pvars + 0x184);
        *(void **)(child_pvars + 0x1C) = child_pvars + 0x70;
        *(void **)(child_pvars + 0xC) = child_pvars + 0x160;
        *(void **)(child_pvars + 0x0) = child_pvars + 0x30;
        *(s16 *)(child_pvars + 0x36) = 0x19;
        child_pvars[0x44] = scale_0039E8C8(child_pvars[0x44]);
        child_pvars[0x45] = scale_0039E8C8(child_pvars[0x45]);
        func_L08_0039E658(child);
        *(f32 *)(child + 0x18) += 0.3f;
        func_L01_004450F0(child, 2, 1);
        func_003C3938(child, 6, 0);
        *(q_0039E8C8 *)(child_pvars + 0x1E0) = *(q_0039E8C8 *)(pvars + 0x1E0);
        child_pvars[0x3F] = 1;
        *(s32 *)(child_pvars + 0x190) = 500;
        *(s32 *)(child_pvars + 0x1DC) = i;
        if (i == 0) {
            if (D_001D545C == 0x1C) func_0038CF68(&side_offset, moby + 0xD0, 1.0f);
            else func_0038CF68(&side_offset, moby + 0xD0, 0.4f);
        } else {
            if (D_001D545C == 0x1C) func_0038CF68(&side_offset, moby + 0xD0, -1.0f);
            else func_0038CF68(&side_offset, moby + 0xD0, -0.4f);
        }
        vec_add_ab(child + 0x10, &side_offset, moby + 0x10);
        *(s16 *)(child + 0xB6) = 10;
    }
    func_L01_004443E8(moby, 0, 3);
    *(u16 *)(moby + 0x34) &= ~0x20;
}
/* localdecomp:end func_L08_0039E8C8 */
