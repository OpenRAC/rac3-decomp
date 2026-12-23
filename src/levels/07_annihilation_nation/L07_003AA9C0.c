#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AA9C0 */
void func_L07_00334740(void *);
void func_L07_003AAA50(void *, s32);

/* Reset callback of the beam enemy: clears its turning flag and wheel angle, resets the shared
   enemy data and returns it to state 1. */
void func_L07_003AA9C0(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    *(s32 *)(pvars + 0x188) &= -0x11;
    *(s32 *)(pvars + 0x53C) = 0;
    func_L07_00334740(moby);
    func_L07_003AAA50(moby, 1);
}
/* localdecomp:end func_L07_003AA9C0 */

/* localdecomp:start func_L07_003AAA08 */
void func_L07_00334800();
void func_L07_003AAA50(void *, s32);

/* Activate callback of the beam enemy: sets its scale to three quarters of its class's, switches
   it on and puts it in state 2. */
void func_L07_003AAA08(void *moby) {
    *(f32 *)((u8 *)moby + 0x2C) = (f32) ((*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x24))) + 0x24)) * 0.75f);
    func_L07_00334800();
    func_L07_003AAA50(moby, 2);
}
/* localdecomp:end func_L07_003AAA08 */

/* localdecomp:start func_L07_003AAA50 */
typedef struct {
    u8 pad_000[0x170];
    f32 accel;
    f32 decel;
    f32 top_speed;
    u8 pad_17C[0xC];
    s32 walk_flags;
    u8 pad_18C[0x3A4];
    s16 attack_timer;
    u8 beam_hit_hero;
    u8 firing_arm;
    s32 beam_scroll;
    s32 beam_extent;
} Sub_003AAA50;

/* Puts the beam enemy into a state: picks the animation, walking speed and timers that go with
   it. State 9 chooses at random which of the two arms fires. */
void func_L07_003AAA50(void *moby_ptr, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern s32 func_00382468(s32);
    extern void func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_L07_003AAF98(u8 *);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *moby = moby_ptr;
    Sub_003AAA50 *pvars = *(Sub_003AAA50 **)(moby + 0x68);

    switch (state) {
    case 1:
        break;
    case 2:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        break;
    case 4:
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 4);
        }
        pvars->accel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->top_speed = 6.5f * 0.016666668f * 1.2f;
        pvars->decel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        break;
    case 6:
        pvars->walk_flags &= ~0x10;
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 4);
        }
        break;
    case 7:
        pvars->walk_flags &= ~0x10;
        pvars->accel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->decel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->top_speed = 6.5f * 0.016666668f * 1.2f;
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 4);
        }
        break;
    case 8:
        pvars->walk_flags |= 0x10;
        pvars->accel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->decel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->top_speed = 3.5f * 0.016666668f * 1.2f;
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 4);
        }
        break;
    case 9:
        pvars->beam_hit_hero = 0;
        pvars->beam_extent = 0;
        pvars->beam_scroll = 0;
        if (func_00382468(2) != 0) {
            pvars->firing_arm = 0;
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 2);
            }
        } else {
            pvars->firing_arm = 1;
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, 2);
            }
        }
        break;
    case 10:
        func_L01_004AAC98(2, 0, moby, 0x19BD);
        pvars->attack_timer = 0x25;
        if (pvars->firing_arm == 0) {
            if (moby[0x43] != 6) {
                func_003C3A10(moby, 6, 0, 2);
            }
        } else {
            if (moby[0x43] != 0xA) {
                func_003C3A10(moby, 0xA, 0, 2);
            }
        }
        break;
    case 11:
        func_L07_003AAF98(moby);
        pvars->attack_timer = 0x25;
        if (pvars->firing_arm == 0) {
            if (moby[0x43] != 7) {
                func_003C3A10(moby, 7, 0, 2);
            }
        } else {
            if (moby[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 0, 2);
            }
        }
        break;
    case 12:
        pvars->walk_flags |= 0x10;
        if (pvars->firing_arm == 0) {
            if (moby[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 2);
            }
        } else {
            if (moby[0x43] != 0xC) {
                func_003C3A10(moby, 0xC, 0, 2);
            }
        }
        break;
    case 13:
        if (moby[0x43] != 0xE) {
            func_003C3A10(moby, 0xE, 0, 2);
        }
        break;
    case 14:
        pvars->walk_flags |= 0x10;
        pvars->accel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->decel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->top_speed = 3.5f * 0.016666668f * 1.2f;
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 4);
        }
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003AAA50 */

/* localdecomp:start func_L07_003AADB0 */
extern s32 D_L07_001DEF40;
/* Walks the beam enemy towards the point the given radius from its target at its assigned
   bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way
   it moves or the reverse, whichever keeps it towards the target. */
void func_L07_003AADB0(u8 *moby, f32 radius) {
    extern void func_L03_0032FAF0(void *, void *, f32, f32);
    extern void func_L07_00333DB8(s32, void *, s32, s32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_L07_00332CF0(s32, void *, void *, f32);
    extern void func_L01_0045A7A8(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_0038DBA0(f32, f32);
    extern f32 func_0038D160(f32 x, f32 y);
    extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
    vu0_v4 goal;
    vu0_v4 old_position;
    vu0_v4 movement;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *position;
    f32 angle;

    func_L03_0032FAF0(&goal, pvars + 0x130, *(f32 *)(pvars + 0x254), radius);
    if ((D_L07_001DEF40 & 7) == (((s32)moby >> 8) & 7)) {
        func_L07_00333DB8(*(s32 *)(pvars + 0x240), moby, 0, 0, radius);
        *(f32 *)(pvars + 0x258) = func_L07_00332CF0(*(s32 *)(pvars + 0x240), moby, &goal,
            func_0038DB00(*(f32 *)(pvars + 0x250), *(f32 *)(pvars + 0x254)) * 0.15f);
    }
    position = moby + 0x10;
    *(vu0_q *)&old_position = *(vu0_q *)(moby + 0x10);
    func_L01_0045A7A8(moby, &goal, *(f32 *)(pvars + 0x258));
    vec_sub_ba(&movement, moby + 0x10, &old_position);
    *(f32 *)(pvars + 0x53C) = func_0038DAB8(*(f32 *)(pvars + 0x53C), func_0038CE68(&movement, moby + 0xC0) / 0.3f);
    if ((*(s32 *)(pvars + 0x188) & 0x10) && func_L01_0040E570(&old_position, position) > 0.0001f) {
        angle = func_0038D160(*(f32 *)(moby + 0x10) - old_position.x, *(f32 *)(moby + 0x14) - old_position.y);
        if (func_0038DBA0(func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10),
                                        *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14)), angle) > 1.5707964f) {
            angle = func_0038DAB8(angle, 3.1415927f);
        }
        func_L01_00448890(moby + 0xF8, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    }
}
/* localdecomp:end func_L07_003AADB0 */

/* localdecomp:start func_L07_003AAF98 */
/* Chooses where the beam will end: 4 to 12 units from the firing arm towards the target, within
   15 degrees of the torso's facing, pulled back inside 24.8 units of the controller and dropped
   to ground height. Stores it at pvars +0x520. */
void func_L07_003AAF98(u8 *moby) {
    extern void func_003C2EC0(u8 *, s32, void *);
    extern f32 func_0038CF38(void *a, void *b);
    extern f32 func_0038D160(f32 x, f32 y);
    extern f32 func_0038DB48(f32 a);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern void func_L05_0043F7E0(void *, void *, f32 *, f32 *, void *, void *, void *, f32);
    extern f32 func_003C3D30(void *, s32, s32, f32);
    vu0_v4 joint[4];
    vu0_v4 muzzle;
    vu0_v4 offset;
    vu0_v4 aim_point;
    f32 crossing_t[4];
    vu0_v4 crossings[2];
    vu0_v4 center;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 distance, angle;
    s32 i, best;

    func_003C2EC0(moby, pvars[0x533] + 3, joint);
    *(vu0_q *)&muzzle = *(vu0_q *)&joint[3];
    distance = func_0038CF38(&muzzle, pvars + 0x130);
    if (distance > 12.0f) {
        distance = 12.0f;
    } else if (distance < 4.0f) {
        distance = 4.0f;
    }
    angle = func_0038D160(*(f32 *)(pvars + 0x130) - muzzle.x, *(f32 *)(pvars + 0x134) - muzzle.y);
    angle = func_0038DB48(angle - *(f32 *)(pvars + 0x2A8) - *(f32 *)(moby + 0xF8));
    if (angle > 0.2617994f) {
        angle = 0.2617994f;
    } else if (angle < -0.2617994f) {
        angle = -0.2617994f;
    }
    angle = func_0038DB48(angle + *(f32 *)(pvars + 0x2A8) + *(f32 *)(moby + 0xF8));
    offset.x = func_0038D098(angle) * (distance + 1.0f);
    offset.y = func_0038D0B0(angle) * (distance + 1.0f);
    offset.z = 0.0f;
    vec_add_ab(&aim_point, &muzzle, &offset);
    if (func_L01_0040E570(*(u8 **)(pvars + 0x240) + 0x10, &aim_point) > 615.04f) {
        *(vu0_q *)&center = *(vu0_q *)(*(u8 **)(pvars + 0x240) + 0x10);
        func_L05_0043F7E0(&crossings[0], &crossings[1], &crossing_t[0], &crossing_t[1], &muzzle, &aim_point, &center, 24.8f);
        best = -1;
        for (i = 0; i < 2; i++) {
            if (crossing_t[i] > 0.0f) {
                best = i;
            }
        }
        if (best != -1) {
            *(vu0_q *)&aim_point = *(vu0_q *)&crossings[best];
        }
    }
    aim_point.z = func_003C3D30(&aim_point, 0, 0, 0.5f);
    *(vu0_q *)(pvars + 0x520) = *(vu0_q *)&aim_point;
}
/* localdecomp:end func_L07_003AAF98 */

/* localdecomp:start func_L07_003AB200 */
extern void func_003C2F58(u8 *a, s32 b, f32 *out);
extern f32 func_0038CF38(void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_0038DB48(f32 a);

/* Points the firing arm's joint layer at the beam's end point, setting its yaw relative to the
   torso and its pitch. */
void func_L07_003AB200(u8 *moby) {
    u8 *pvars;
    u8 *arm_layer;
    f32 muzzle[3];
    f32 d;

    pvars = *(u8 **)(moby + 0x68);
    func_003C2F58(moby, pvars[0x533] + 3, muzzle);
    d = func_0038D160(*(f32 *)(pvars + 0x520) - muzzle[0], *(f32 *)(pvars + 0x524) - muzzle[1]);
    d = func_0038DB48((d - *(f32 *)(pvars + 0x2A8)) - *(f32 *)(moby + 0xF8));
    arm_layer = pvars + pvars[0x533] * 128;
    *(f32 *)(arm_layer + 0x3C8) = d;
    d = func_0038CF38(muzzle, pvars + 0x520);
    d = func_0038D160(d, *(f32 *)(pvars + 0x528) - muzzle[2]);
    pvars = pvars + pvars[0x533] * 128;
    *(f32 *)(pvars + 0x3C4) = -d;
}
/* localdecomp:end func_L07_003AB200 */
