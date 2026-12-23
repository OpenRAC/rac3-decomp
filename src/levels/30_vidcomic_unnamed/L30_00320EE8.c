#include "common.h"

/* localdecomp:start func_L30_00320EE8 */
#include "vu0.h"

typedef struct V_00320EE8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00320EE8;

__asm__(".extern D_001DF71C, 16");
extern u8 *D_001DF71C;
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_0044C638(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update of a moby carried by a platform: state 0 sets it up; state 1 finds how far the
   platform's motion would take it sideways, turns that into its animation speed (+0x48) and
   feeds a forward vector of that size to func_003C4DA8 to adjust its rotation. */
void func_L30_00320EE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_00320EE8 carried_move;
    V_00320EE8 side_axis;
    V_00320EE8 forward_move;
    V_00320EE8 d;
    f32 side_move;

    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x6C) |= 4;
        *(s16 *)(moby + 0x7C) = 3;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        func_L01_0044C638(moby, D_001DF71C + (*(s32 *)(pvars + 0xF0) << 8), moby + 0x10, moby + 0xF0,
                          (u8 *)&carried_move, (u8 *)&side_axis);
        carried_move.z = 0.0f;
        vec_sub_ba(&d, &carried_move, moby + 0x10);
        carried_move = d;
        forward_move = d;
        carried_move.z = 0.0f;
        side_axis.x = func_0038D098(*(f32 *)(moby + 0xF8) + 4.712389f);
        side_axis.y = func_0038D0B0(*(f32 *)(moby + 0xF8) + 4.712389f);
        side_axis.z = 0.0f;
        side_move = func_0038CE68(&carried_move, &side_axis);
        forward_move.x = func_0038D098(*(f32 *)(moby + 0xF8)) * (side_move / 10.0f);
        forward_move.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * (side_move / 10.0f);
        forward_move.z = 0.0f;
        func_003C4DA8(pvars + 0x30, &forward_move, moby + 0xF0, moby + 0xF0);
        *(f32 *)(moby + 0x48) = side_move / 0.020000001f;
        break;
    }
}
/* localdecomp:end func_L30_00320EE8 */
