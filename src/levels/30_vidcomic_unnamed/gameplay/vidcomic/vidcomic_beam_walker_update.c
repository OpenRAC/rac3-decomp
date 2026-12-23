#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_003417B8 */
extern s32 func_L01_0045BD10(u8 *, f32);
extern void func_L30_00341E38(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_0045A9F0(u8 *);
extern void func_L01_0045A748(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);
extern void func_L30_00341D88(u8 *);
extern void func_L30_00342030(u8 *);
extern void func_L30_00341BA0(u8 *);
extern u8 D_L30_001E9018[];
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003417B8;
extern s32 D_001A71A0[];

/* Update of a vid-comic enemy that patrols back and forth along x: after waiting in state 1 it
   walks, turning round at walls and ledges. State 3 is dying, 0x42 the explosion, after which it
   is hidden and its beam removed. */
void func_L30_003417B8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_L01_0045BD10(moby, 3.1415927f);
    switch (moby[0x20]) {
    case 0:
        func_L30_00341E38(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (*(s16 *)(pvars + 0x130) != 0 && *(s16 *)(pvars + 0x234) == 1) {
            func_L01_004450F0(moby, 2, -1);
            break;
        }
        func_L01_0045A9F0(moby);
        break;
    case 2: {
        f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        f32 direction;
        f32 step;
        s32 turn = 0;
        V4_003417B8 wall_from, wall_to, drop_from, drop_to;

        direction = -1.0f;
        if (*(s32 *)(pvars + 0x298) != 0) {
            direction = 1.0f;
        }
        step = size_scale * direction;
        wall_to = *(V4_003417B8 *)(moby + 0x10);
        drop_to = drop_from = wall_from = wall_to;
        wall_from.z += size_scale * 0.7f;
        wall_to.z += size_scale * 0.7f;
        wall_to.x += step;
        drop_from.z += size_scale * 0.7f;
        drop_from.x += size_scale * 0.8f * direction;
        drop_to.z += size_scale * -0.15f;
        drop_to.x += size_scale * 0.8f * direction;
        if (func_003D3CB0(&wall_from, &wall_to, 0x10, moby, 0) != 0) {
            turn = *(s32 *)D_L30_001E9018 != D_001A71A0[0];
        }
        if (func_003D3CB0(&drop_from, &drop_to, 0x12, moby, 0) == 0) {
            turn = 1;
        }
        if (turn) {
            s32 facing_positive = *(s32 *)(pvars + 0x298) == 0;
            *(s32 *)(pvars + 0x298) = facing_positive;
            if (facing_positive) {
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 8);
                }
            } else {
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
            }
        } else {
            V4_003417B8 goal = *(V4_003417B8 *)(moby + 0x10);
            goal.x += step;
            func_L01_0045A748(moby, &goal);
        }
        break;
    }
    case 3:
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 0);
        }
        func_L01_004450F0(moby, 0x42, -1);
        break;
    case 0x42:
        if (func_L01_004561B8(moby)) {
            func_L01_003303B8(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))func_003A52A0)(1, 0, moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            if (*(void **)(pvars + 0x2A0) != 0) {
                func_003C2880(*(void **)(pvars + 0x2A0));
            }
            *(void **)(pvars + 0x2A0) = 0;
            return;
        }
        break;
    }
    func_L30_00341D88(moby);
    func_L30_00342030(moby);
    func_L30_00341BA0(moby);
}
/* localdecomp:end func_L30_003417B8 */

/* localdecomp:start func_L30_00341BA0 */
#include "vu0.h"
extern void func_003C2F58(u8 *, s32, u8 *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L30_00342090(u8 *, s32, u8 *);
extern void func_003C2880(void *);
extern s32 func_L30_00340E18(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);
__asm__(".extern D_L30_001DCE20, 4");
extern s32 D_L30_001DCE20;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00341BA0;
typedef struct { u8 pad[0x20]; s32 flags; u8 pad2[0xC]; } S_00341BA0;

/* Runs the enemy's beam: damages along the line between joints 2 and 3 and in a small ball at
   joint 4, and recreates the beam moby when D_L30_001DCE20 is set. */
void func_L30_00341BA0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    V4_00341BA0 tip_pos;
    V4_00341BA0 beam_dir;
    S_00341BA0 damage;

    if (*(s32 *)(pvars + 0x2A0) != 0) {
        func_003C2F58(moby, 2, pvars + 0x2B0);
        func_003C2F58(moby, 3, pvars + 0x2C0);
        func_003C2F58(moby, 4, (u8 *)&tip_pos);
        vec_sub_ab(&beam_dir, pvars + 0x2C0, pvars + 0x2B0);
        func_L01_00446760(&damage, moby, 1, 1.0f, &beam_dir);
        damage.flags |= 1;
        if (func_003D3CB0(pvars + 0x2B0, pvars + 0x2C0, 9, moby, 0) != 0) {
            func_L30_00342090(moby, (s32)&damage, (u8 *)&tip_pos);
        }
        if (func_003D4D00(&tip_pos, 0x10, moby, 0, size_scale * 0.3f) != 0) {
            func_L30_00342090(moby, (s32)&damage, (u8 *)&tip_pos);
        }
    }
    if (D_L30_001DCE20 != 0) {
        if (*(void **)(pvars + 0x2A0) != 0) {
            func_003C2880(*(void **)(pvars + 0x2A0));
        }
        *(s32 *)(pvars + 0x2A0) = func_L30_00340E18(pvars + 0x2B0, moby, pvars + 0x2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                                0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
        D_L30_001DCE20 = 0;
    }
}
/* localdecomp:end func_L30_00341BA0 */
