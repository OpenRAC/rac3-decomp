#include "common.h"

/* localdecomp:start func_L13_003B2D80 */
#include "vu0.h"

typedef int u128_003B2D80 __attribute__((mode(TI)));
typedef union { f32 f[0xA80]; u8 b[0x2A00]; } Hero_003B2D80;
extern Hero_003B2D80 D_001A4BE0;
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern f32 D_L13_001DE860;
__asm__(".extern D_L13_001DE860, 4");
extern f32 D_L13_001DE85C;
__asm__(".extern D_L13_001DE85C, 4");
extern f32 D_L13_001DE864;
__asm__(".extern D_L13_001DE864, 4");
extern f32 D_L13_001DE868;
__asm__(".extern D_L13_001DE868, 4");
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(void *);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003C41A0(f32 *, f32, void *, f32, f32, f32);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update of a lift between its starting height and the ground below. It goes to whichever end
   the hero is nearer, or leaves after a delay while he stands close; going down, it stops short
   of a hero underneath. */
void func_L13_003B2D80(u8 *moby) {
    u8 *pvars;
    vu0_v4 old_pos;
    vu0_v4 movement;
    s32 slot_index;
    s32 slot_index_2;
    u8 *slot;
    f32 distance;
    f32 t;
    f32 radius;
    f32 stop_z;
    f32 target_z;
    f32 radius_scale;
    f32 scale;
    u8 *hero_pos;

    pvars = *(u8 **)(moby + 0x68);
    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    if (moby[0x20] != 0 && *(s32 *)(pvars + 0xA0) != 0) {
        if (func_L01_00456250(moby) == 0) {
            return;
        }
    }
    *(u128_003B2D80 *)&old_pos = *(u128_003B2D80 *)(moby + 0x10);
    switch (moby[0x20]) {
    /* State 0: set up. 1: rising. 2: at the top. 3: going down. 4: at the bottom. */
    case 0:
        *(s32 *)(pvars + 0x7C) = -1;
        *(s32 *)(pvars + 0x70) = 1;
        *(s32 *)(pvars + 0x78) = 0;
        *(f32 *)(pvars + 0x74) = *(f32 *)(pvars + 0x74) * *(f32 *)(pvars + 0x74);
        *(u128_003B2D80 *)(pvars + 0x80) = *(u128_003B2D80 *)(moby + 0x10);
        *(u128_003B2D80 *)(pvars + 0x90) = *(u128_003B2D80 *)(moby + 0x10);
        *(f32 *)(pvars + 0x98) = func_003C3D30(pvars + 0x90, 2, moby, -0.5f);
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(u128_003B2D80 *)(moby + 0x10) = *(u128_003B2D80 *)(pvars + 0x80);
            slot_index = *(s32 *)(pvars + 0x7C);
            if (slot_index != -1) {
                slot = D_001A30B0 + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(slot_index);
                }
            }
            *(s32 *)(pvars + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(pvars + 0x98) - D_001A4BE0.f[0x88 / 4]) < fabs_asm(*(f32 *)(pvars + 0x88) - D_001A4BE0.f[0x88 / 4])) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            distance = func_L01_0040E570(moby + 0x10, (u8 *)&D_001A4BE0 + 0x80);
            if (distance < *(f32 *)(pvars + 0x74)) {
                func_0038CAD0(pvars + 0xA8);
                if (*(s32 *)(pvars + 0x70) != 0 && *(s32 *)(pvars + 0xA8) == 0) {
                    func_L01_004450F0(moby, 3, -1);
                }
            } else {
                *(s32 *)(pvars + 0x70) = 1;
                *(s32 *)(pvars + 0xA8) = (*(s32 *)(pvars + 0xA4) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(u128_003B2D80 *)(moby + 0x10) = *(u128_003B2D80 *)(pvars + 0x90);
            slot_index = *(s32 *)(pvars + 0x7C);
            if (slot_index != -1) {
                slot = D_001A30B0 + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(slot_index);
                }
            }
            *(s32 *)(pvars + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(pvars + 0x88) - D_001A4BE0.f[0x88 / 4]) < fabs_asm(*(f32 *)(pvars + 0x98) - D_001A4BE0.f[0x88 / 4])) {
            func_L01_004450F0(moby, 1, -1);
        } else {
            distance = func_L01_0040E570(moby + 0x10, (u8 *)&D_001A4BE0 + 0x80);
            if (distance < *(f32 *)(pvars + 0x74)) {
                func_0038CAD0(pvars + 0xA8);
                if (*(s32 *)(pvars + 0x70) != 0 && *(s32 *)(pvars + 0xA8) == 0) {
                    func_L01_004450F0(moby, 1, -1);
                }
            } else {
                *(s32 *)(pvars + 0x70) = 1;
                *(s32 *)(pvars + 0xA8) = (*(s32 *)(pvars + 0xA4) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            slot_index_2 = *(s32 *)(pvars + 0x7C);
            if (slot_index_2 == -1 || (slot = D_001A30B0 + (slot_index_2 << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x7C) = func_003A52A0(0, 4, moby);
            }
            *(s32 *)(pvars + 0x70) = 0;
        }
        target_z = *(f32 *)(pvars + 0x98);
        hero_pos = D_001A4C60;
        distance = func_L01_0040E570(hero_pos, moby + 0x10);
        scale = *(f32 *)(moby + 0x2C);
        radius_scale = D_L13_001DE860;
        radius = radius_scale * scale / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) + 1.0f;
        if (distance < radius * radius) {
            if (*(f32 *)(hero_pos + 8) < *(f32 *)(moby + 0x18) - 0.1f) {
                stop_z = *(f32 *)(hero_pos + 8) + D_L13_001DE85C;
                if (*(f32 *)(pvars + 0x88) < stop_z) {
                    target_z = *(f32 *)(pvars + 0x88);
                } else {
                    target_z = stop_z;
                }
            }
        }
        func_003C41A0((f32 *)(moby + 0x18), target_z, pvars + 0x78, D_L13_001DE864, D_L13_001DE864, D_L13_001DE868);
        if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x98)) < 0.001f) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby)) {
            slot_index_2 = *(s32 *)(pvars + 0x7C);
            if (slot_index_2 == -1 || (slot = D_001A30B0 + (slot_index_2 << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x7C) = func_003A52A0(0, 4, moby);
            }
            *(s32 *)(pvars + 0x70) = 0;
        }
        func_003C41A0((f32 *)(moby + 0x18), *(f32 *)(pvars + 0x88), pvars + 0x78, D_L13_001DE864, D_L13_001DE864, D_L13_001DE868);
        if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x88)) < 0.001f) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    vec_sub_ba(&movement, moby + 0x10, &old_pos);
    func_003C4DA8(pvars + 0x30, &movement, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L13_003B2D80 */
