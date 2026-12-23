#include "common.h"

/* localdecomp:start func_L19_003CFC58 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} Path_003CFC58;

typedef struct {
    s32 w0;
    u8 pad4[0x1C];
    s32 w20;
    f32 f24;
    f32 f28;
    u8 b2C;
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 pad30[0x24];
    Path_003CFC58 *w54;
    f32 f58;
    s32 w5c;
    s32 w60;
    s32 w64;
    u8 pad68[8];
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 va0;
    s32 wb0;
    s32 wb4;
    s32 wb8;
    s32 wbc;
} V_003CFC58;

extern Path_003CFC58 *D_L19_0021D500[];
extern u8 D_001A30B0[];
extern u8 D_L19_001D66F0[8];
extern s32 D_00142668[];
extern u8 *D_L19_001E8E58[];
extern char D_L19_001D64E0[] __attribute__((section(".sdata")));
extern void func_003C2880(void *);
extern void func_003C7DD8(void *);
extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_0040C8A0(void *, void *);
extern s32 func_L01_0040E050(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void func_L01_00404A10(void *, void *);
extern void func_L19_003D0108(void *arg0);
extern s32 func_L19_003D0130(s32 a);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a laser beam that steps along the point path in pvars+0: it spans one pair of
   consecutive points while on, for pvars+0x24 seconds each, and after the last pair goes off for
   pvars+0x28 seconds. While on it damages what it crosses and plays a sound. */
void func_L19_003CFC58(u8 *moby) {
    V_003CFC58 *pvars = *(V_003CFC58 **)(moby + 0x68);
    u8 *sound_slot;
    s32 point_offset;

    switch (moby[0x20]) {
    case 0:
        if (pvars->w0 == -1) {
            func_003C2880(moby);
            return;
        }
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        pvars->w5c = 0;
        pvars->w54 = D_L19_0021D500[pvars->w0];
        pvars->v90 = pvars->v70 = pvars->w54->pts[0];
        pvars->va0 = pvars->v80 = pvars->w54->pts[1];
        pvars->wb0 = -1;
        pvars->wb4 = -1;
        pvars->wb8 = (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C;
        pvars->wbc = (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C;
        func_L01_0040C7A0(&pvars->v90, D_L19_001D64E0);
        if (pvars->w20 == 0) {
            pvars->f58 = (pvars->f28 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(moby, 2, -1);
        } else {
            pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        return;
    case 2:
        if (pvars->w60 != -1) {
            sound_slot = D_001A30B0 + (pvars->w60 << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                func_003A4F28(pvars->w60);
            }
        }
        pvars->w60 = -1;
        if (func_L01_0040E050(&pvars->f58) != 0) {
            pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        return;
    case 1:
        if (func_L01_0040E050(&pvars->f58) != 0) {
            pvars->w5c = pvars->w5c + 1;
            if (pvars->w5c >= pvars->w54->count - 1) {
                pvars->w5c = 0;
                pvars->f58 = (pvars->f28 * 5.0f + 2.0f) / 6.0f;
                func_L01_004450F0(moby, 2, -1);
            } else {
                pvars->f58 = (pvars->f24 * 5.0f + 2.0f) / 6.0f;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            point_offset = (pvars->w5c << 4) + 0x10;
            pvars->v90 = pvars->v70 = *(vu0_v4 *)((u8 *)pvars->w54 + point_offset);
            point_offset += 0x10;
            pvars->va0 = pvars->v80 = *(vu0_v4 *)((u8 *)pvars->w54 + point_offset);
            *(vu0_v4 *)(moby + 0x10) = pvars->v80;
            func_003C7DD8(moby);
            if (moby[0x20] == 2) {
                return;
            }
        }
        if (pvars->w60 == -1 || (sound_slot = D_001A30B0 + (pvars->w60 << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            pvars->w60 = func_003A52A0(0, 4, moby);
        }
        func_L01_0046B458((u8 *)&pvars->v70, 1, 1.0f, 1.0f, (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0046B458((u8 *)&pvars->v80, 1, 1.0f, 1.0f, (pvars->b2F << 24) | (pvars->b2E << 16) | (pvars->b2D << 8) | pvars->b2C,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0040C8A0(&pvars->v90, D_L19_001D64E0);
        func_L01_00404A10(func_L19_003D0108, moby);
        if (func_L03_00433C70(moby, &pvars->v70, &pvars->v80, 0x410001, 0, 1, 0,
                              (f32)func_L19_003D0130(D_00142668[0] / 5 + 1), 1.0f) != 0
            && D_L19_001E8E58[0] != 0 && pvars->w64 <= 0) {
            func_003A52A0(1, 0, moby);
            pvars->w64 = 0x11;
        }
        break;
    }
}
/* localdecomp:end func_L19_003CFC58 */

/* localdecomp:start func_L19_003D0108 */
/* m2c3 */
void func_L01_0040C948(s32, s32 *);              /* extern */
extern s32 D_001D64E0;

/* Draw callback of the path laser: draws its jagged beam. */
void func_L19_003D0108(void *moby) {
    func_L01_0040C948((*(s32 *)((u8 *)(moby) + 0x68)) + 0x90, &D_001D64E0);
}
/* localdecomp:end func_L19_003D0108 */

/* localdecomp:start func_L19_003D0130 */
extern s16 D_001426A0[];

/* Divides an amount of damage by a factor picked by the armor worn (0.33, 0.5, 0.67 or 0.8;
   unchanged without armor), probably so that armor does not reduce it. */
s32 func_L19_003D0130(s32 damage) {
    f32 armor_factor = 0.0f;

    switch (D_001426A0[0]) {
    case 0:
        armor_factor = 0.0f;
        break;
    case 1:
        armor_factor = 0.33f;
        break;
    case 2:
        armor_factor = 0.5f;
        break;
    case 3:
        armor_factor = 0.67f;
        break;
    case 4:
        armor_factor = 0.8f;
        break;
    }
    if (armor_factor <= 0.0f) {
        return damage;
    }
    return (s32)((f32)damage / armor_factor);
}
/* localdecomp:end func_L19_003D0130 */
