#include "common.h"

/* localdecomp:start func_L09_003E8DF8 */
#include "vu0.h"

extern u8 *D_L09_001E009C;
extern void func_L09_003E91B8(u8 *);
extern void func_L09_003E9298(void *, s32);
extern void func_L01_004450F0(s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00443B88(void *, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C2880(void *);

/* Update for a collapsing platform. After a delay it sets off up to four neighbouring pieces
   (each with 8 frames less delay), shakes for 75 frames, then drops while tilting and is removed
   after 200 frames. A linked moby is carried along. */
void func_L09_003E8DF8(u8 *moby) {
    u8 *pvars;
    vu0_v4 offset;
    u8 *carried;

    pvars = *(u8 **)(moby + 0x68);
    func_L09_003E91B8(moby);
    switch (moby[0x20]) {
    case 0:
        *(s16 *)(moby + 0x32) = 200;
        moby[0x30] = 200;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s32 *)(pvars + 0x70) = 0x7D;
        func_L01_004450F0((s32)moby, 1, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0x68) = *(s32 *)(pvars + 0x70);
        }
        if (func_0038CAD0(pvars + 0x68)) {
            func_L01_004450F0((s32)moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            s32 i;
            for (i = 0; i < 4; i++) {
                s32 neighbour_index = *(s32 *)(pvars + 0x40 + i * 4);
                if (neighbour_index != -1) {
                    func_L09_003E9298(D_L09_001E009C + (neighbour_index << 8), *(s32 *)(pvars + 0x70) - 8);
                }
            }
            if (*(s32 *)(pvars + 0x60) != -1) {
                u8 *e = D_L09_001E009C + (*(s32 *)(pvars + 0x60) << 8);
                u8 *e2 = D_L09_001E009C + (**(s32 **)(e + 0x68) << 8);
                *(s32 *)(*(u8 **)(e2 + 0x68) + 0xDC) = 8;
            }
            *(s32 *)(pvars + 0x68) = 0x4B;
        }
        if (func_0038CAD0(pvars + 0x68)) {
            func_L01_004450F0((s32)moby, 4, -1);
            break;
        }
        if (*(s16 *)(pvars + 0x66) != 0) {
            *(vu0_q *)(pvars + 0x50) = *(vu0_q *)(moby + 0x10);
            func_L01_00443B88(&offset, 0.0f, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            if (*(s32 *)(pvars + 0x60) != -1) {
                carried = D_L09_001E009C + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 0;
        } else {
            vec_sub_ab(&offset, pvars + 0x50, moby + 0x10);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x50);
            if (*(s32 *)(pvars + 0x60) != -1) {
                carried = D_L09_001E009C + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 1;
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            vec_sub_ab(&offset, pvars + 0x50, moby + 0x10);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x50);
            if (*(s32 *)(pvars + 0x60) != -1) {
                u8 *o = D_L09_001E009C + (*(s32 *)(pvars + 0x60) << 8);
                vec_add_ba(o + 0x10, o + 0x10, &offset);
            }
            *(s16 *)(pvars + 0x66) = 1;
            *(f32 *)(pvars + 0x74) = func_L01_00443A18(0.1f, 0.5f) * 0.017453292f;
            *(f32 *)(pvars + 0x78) = func_L01_00443A18(0.1f, 0.5f) * 0.017453292f;
            *(s32 *)(pvars + 0x68) = 200;
        }
        {
            /* The test below sets the vertical speed to this on the first frame, so the piece
               falls at a constant rate. */
            f32 fall_speed = -0.19600002f;
            *(f32 *)(pvars + 0x6C) = *(f32 *)(pvars + 0x6C) + -0.00392f;
            if (fall_speed < *(f32 *)(pvars + 0x6C)) {
                *(f32 *)(pvars + 0x6C) = fall_speed;
            }
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x6C);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x74));
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x78));
        if (*(s32 *)(pvars + 0x60) != -1) {
            u8 *o = D_L09_001E009C + (*(s32 *)(pvars + 0x60) << 8);
            *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + *(f32 *)(pvars + 0x6C);
        }
        if (func_0038CAD0(pvars + 0x68)) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L09_003E8DF8 */
