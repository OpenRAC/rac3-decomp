#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L06_0034A2B8 */
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
extern u32 D_L24_001DD598;
extern f32 D_L24_001DD59C;
extern f32 D_L24_001DD5A0;
extern u32 D_L24_001DD5A4;
extern f32 D_L24_001DD5A8;
extern f32 D_L24_001DD5AC;
extern u32 D_L24_001DD5B0;
extern f32 D_L24_001DD5B4;
extern void func_L01_0040A8C0(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void func_L01_00408C98(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L06_001DD294, 4");
extern u32 D_L06_001DD294;
extern void func_003C2EC0(void *, s32, void *);
__asm__(".extern D_L06_001DD298, 4");
extern s32 D_L06_001DD298;
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *D_L24_001DF51C;
extern void func_L06_0034A2B8(u8 *);

/* Draw callback for the Ninjabot's weapon effects: two camera-facing beams between pairs of the
   moby's points 0-3, each drawn wide and then narrow with a scrolling texture, and a ribbon
   trail through the places recorded in the pvars. */
void func_L06_0034A2B8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 first_beam_start[4];
    f32 second_beam_start[4];
    f32 first_beam_end[4];
    f32 second_beam_end[4];
    f32 joint_matrix[16];
    f32 offset[4];
    f32 scroll;
    u8 *trail_offsets;
    scroll = *(f32 *)(pvars + 2276) - 0.1f;
    *(f32 *)(pvars + 2276) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 2276) = scroll + 8.0f;
    }
    func_003C2F58(moby, 0, first_beam_start);
    func_003C2F58(moby, 2, second_beam_start);
    func_003C2F58(moby, 1, first_beam_end);
    func_003C2F58(moby, 3, second_beam_end);
    trail_offsets = pvars + 1728;
    func_003C2EC0(moby, 1, joint_matrix);
    *(vu0_q *)offset = *(vu0_q *)joint_matrix;
    func_0038CF68(offset, offset, -2.25f);
    *(vu0_q *)(pvars + 1744) = *(vu0_q *)offset;
    *(f32 *)(pvars + 1756) = 1.0f;
    *(vu0_q *)offset = *(vu0_q *)joint_matrix;
    func_0038CF68(offset, offset, 0.45f);
    *(vu0_q *)(pvars + 1728) = *(vu0_q *)offset;
    *(f32 *)(pvars + 1740) = 1.0f;
    func_L01_0040A8C0(first_beam_start, first_beam_end, D_L06_001DD294, 1, *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), 0.08f, 0.75f, *(f32 *)(pvars + 2276));
    func_L01_0040A8C0(second_beam_start, second_beam_end, D_L06_001DD294, 1, *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), *(u32 *)(pvars + 2288), 0.08f, 0.75f, *(f32 *)(pvars + 2276));
    func_L01_0040A8C0(first_beam_start, first_beam_end, D_L06_001DD294, 1, *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), 0.035f, 0.75f, *(f32 *)(pvars + 2276));
    func_L01_0040A8C0(second_beam_start, second_beam_end, D_L06_001DD294, 1, *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), *(u32 *)(pvars + 2292), 0.035f, 0.75f, *(f32 *)(pvars + 2276));
    func_L01_00408C98(trail_offsets, D_L06_001DD298, pvars + 704, pvars + 1216, *(s32 *)(pvars + 2268), *(s32 *)(pvars + 2284), *(f32 *)(pvars + 2304), *(s32 *)(pvars + 2296), *(s32 *)(pvars + 2300), 5);
}
/* localdecomp:end func_L06_0034A2B8 */

/* localdecomp:start func_L06_0034A538 */
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
extern u32 D_L24_001DD598;
extern f32 D_L24_001DD59C;
extern f32 D_L24_001DD5A0;
extern u32 D_L24_001DD5A4;
extern f32 D_L24_001DD5A8;
extern f32 D_L24_001DD5AC;
extern u32 D_L24_001DD5B0;
extern f32 D_L24_001DD5B4;
__asm__(".extern D_L24_001DD590, 4");
extern u32 D_L24_001DD590;
extern void func_003C2EC0(void *, s32, void *);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern void func_003C3FC0(void *, void *);
__asm__(".extern D_L06_001DD298, 4");
extern s32 D_L06_001DD298;
extern void func_003C2F58(void *, s32, void *);
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *D_L24_001DF51C;
extern void func_L06_0034A538(void *);

/* Records the moby's point 1 into the ring of trail places in the pvars. When +0x8E8 is 2 or
   more it first adds an in-between place, turned halfway from the previous one about the moby's
   position, so that a fast swing draws as a curve. */
void func_L06_0034A538(void *self) {
    u8 *moby = self;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 blade_point[4];
    f32 joint_matrix[16];
    s32 zero_angles[4];
    f32 new_offset[4];
    f32 last_offset[4];
    f32 mid_offset[4];
    s32 last_index;
    s32 capacity;
    s32 one_back;
    *(f32 *)(pvars + 2304) = 0.0f;
    func_003C2F58(moby, 1, blade_point);
    func_003C2EC0(moby, 1, joint_matrix);
    if (*(f32 *)(pvars + 2304) == 0.0f) {
        s32 capacity = D_L06_001DD298;
        *(s32 *)(pvars + 2268) = (*(s32 *)(pvars + 2268) + 1) % capacity;
        if (*(s32 *)(pvars + 2284) < capacity) {
            *(s32 *)(pvars + 2284) = *(s32 *)(pvars + 2284) + 1;
        }
    }
    zero_angles[0] = 0;
    zero_angles[1] = 0;
    zero_angles[2] = 0;
    zero_angles[3] = 0;
    if (*(s32 *)(pvars + 2280) >= 2) {
        capacity = D_L06_001DD298;
        one_back = capacity - 1;
        last_index = (*(s32 *)(pvars + 2268) + one_back) % capacity;
        vec_sub_ab(new_offset, blade_point, moby + 0x10);
        vec_sub_ba(last_offset, pvars + 704 + last_index * 16, moby + 0x10);
        func_L01_0044C280(mid_offset, last_offset, new_offset, 0, 0.5f);
        func_003C3FC0(pvars + 1216 + *(s32 *)(pvars + 2268) * 16, zero_angles);
        vec_add_ba(pvars + 704 + *(s32 *)(pvars + 2268) * 16, mid_offset, moby + 0x10);
        *(s32 *)(pvars + 2268) = (*(s32 *)(pvars + 2268) + 1) % D_L06_001DD298;
    }
    func_003C3FC0(pvars + 1216 + *(s32 *)(pvars + 2268) * 16, zero_angles);
    *(vu0_q *)(pvars + 704 + *(s32 *)(pvars + 2268) * 16) = *(vu0_q *)blade_point;
}
/* localdecomp:end func_L06_0034A538 */

/* localdecomp:start func_L06_0034A6C8 */
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Tests for collision 3 units to either side of the moby (along its matrix axis at +0xD0), from
   2 units above its position. Returns 1 if the positive side is blocked, else 2 if the negative
   side is blocked, else 0. */
s32 func_L06_0034A6C8(u8 *moby) {
    vu0_v4 start;
    vu0_v4 end;

    *(vu0_q *)&start = *(vu0_q *)(moby + 0x10);
    start.z += 2.0f;
    func_0038CF68(&end, moby + 0xD0, 3.0f);
    vec_add_ab(&end, &start, &end);
    if (func_003D3CB0(&start, &end, 0, moby, 0) != 0) {
        return 1;
    }
    func_0038CF68(&end, moby + 0xD0, -3.0f);
    vec_add_ab(&end, &start, &end);
    if (func_003D3CB0(&start, &end, 0, moby, 0) != 0) {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L06_0034A6C8 */

/* localdecomp:start func_L06_0034A7A8 */
typedef int u128_0034A7A8 __attribute__((mode(TI)));
typedef union Mo_0034A7A8_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; long d[0x20]; u128_0034A7A8 q[0x10]; } Mo_0034A7A8;
typedef union Pv_0034A7A8_ { u8 b[0x1000]; s8 c[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 u[0x400]; f32 f[0x400]; void *p[0x400]; long d[0x200]; u128_0034A7A8 q[0x100]; } Pv_0034A7A8;
typedef union G_0034A7A8_ { u8 b[0x4000]; s8 c[0x4000]; s16 h[0x2000]; u16 uh[0x2000]; s32 i[0x1000]; u32 u[0x1000]; f32 f[0x1000]; void *p[0x1000]; long d[0x800]; u128_0034A7A8 q[0x400]; } G_0034A7A8;
typedef union { f32 f[4]; s32 i[4]; s8 c[16]; u8 b[16]; s16 h[8]; u16 uh[8]; u128_0034A7A8 q; } __attribute__((aligned(16))) U16_0034A7A8;
extern char D_001A4BE0[];
typedef struct { u8 pad0[2]; s16 cnt; u8 pad4[0xC]; s32 *list; u8 pad14[0x1C]; } E30_0034A7A8;
typedef struct { u8 hdr[0x30]; E30_0034A7A8 e[1]; } H30_0034A7A8;
extern H30_0034A7A8 *D_L06_001DEA4C;
typedef struct { u8 pad0[0x30]; u128_0034A7A8 pos; u8 pad40[0x40]; } E80_0034A7A8;
extern E80_0034A7A8 *D_L06_001DEE80;
extern s32 D_L06_001E8458 __attribute__((section(".data")));
extern u128_0034A7A8 D_L06_001E8460;
extern void *D_L06_0021CB00[];
extern s32 D_L06_001DD298;
extern f32 D_L06_001DD290;
__asm__(".extern D_L06_001DD298, 4");
__asm__(".extern D_L06_001DD290, 4");
extern void func_L06_0034FDA8_0034A7A8(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2880(void *);
extern f32 func_L01_004395E0(void *);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern void func_L01_00445BE0(s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern f32 func_003C4138(void *, f32, f32);
extern void func_003C41A0(void *, f32, void *, f32, f32, f32);
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern void func_L01_00459188(void *, void *, void *);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L01_0045AA30(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_0045D218(void *, void *);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L06_0034A6C8(u8 *);
extern s32 func_L06_0034F670(u8 *);
extern void func_L06_0034FCC8(u8 *, s32);
extern void func_L06_003584D0(void *, void *, void *, void *, s32, s32, f32);
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L06_0042B660(void *, void *, f32);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00458F78(void *, void *, s32, s32);
#include "vu0.h"

/* Per-frame update of the Ninjabot. After the shared checks (which may remove it) it reacts to
   hits, then picks the next state and animation from its AI mode (+0x95), and runs the current
   state (+0x20): walking, jumping between points, attacking and throwing. */
void func_L06_0034A7A8(Mo_0034A7A8 *moby) {
    U16_0034A7A8 sp90;
    U16_0034A7A8 spA0;
    U16_0034A7A8 spB0;
    U16_0034A7A8 spC0;
    U16_0034A7A8 spD0;
    U16_0034A7A8 spE0;
    U16_0034A7A8 spF0;
    U16_0034A7A8 sp100;
    U16_0034A7A8 sp110;
    f32 attack_frame;
    f32 drop_step_after_turn;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 rise_frame;
    f32 rise_step;
    f32 rise_step_after_turn;
    f32 drop_frame;
    f32 drop_step;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 wander_angle;
    f32 first_point_distance;
    f32 temp_f20_3;
    f32 wander_distance;
    f32 var_f0;
    f32 drop_speed;
    s32 *path;
    s32 temp_a0_10;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 dodge_side;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 trail_capacity;
    s32 temp_a1_4;
    s32 trail_slots;
    s32 temp_a3;
    s32 prev_trail_offset;
    s32 start_keyframe;
    s32 trail_offset;
    s32 damage_flags;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_10;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a1_8;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_condition_bit;
    s32 var_condition_bit_2;
    s32 var_condition_bit_3;
    s32 var_condition_bit_4;
    s32 var_condition_bit_5;
    s32 var_condition_bit_6;
    s32 var_condition_bit_7;
    s32 var_condition_bit_8;
    s32 var_condition_bit_9;
    s32 var_s2;
    u8 temp_a0;
    u8 temp_v0_2;
    u8 temp_v1;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 sequence;
    void *temp_a1_2;
    void *target_moby;
    void *moby_position;
    void *cuboid_position;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1_2;
    void *target_position;
    void *temp_s1_4;
    void *throw_target;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s3;
    void *temp_s4;
    Pv_0034A7A8 *pvars;
    void *temp_s7_2;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1_6;
    void *var_a0_2;
    void *var_a0_3;
    void *goal;
    void *var_s0;
    void *var_s1;

    pvars = moby->p[0x68/4];
    if (func_L01_0044C108((u8 *)moby + 0x10) == 0) {
        return;
    }
    if ((pvars->i[0x958/4] != 0) && (moby->b[0x20] == 0x25)) {
        return;
    }
    if ((func_L06_0034F670((u8 *)moby) != 0) || (pvars->d[0x908/8] != 0)) {
        func_003C2880(moby);
        return;
    }
    if ((pvars->f[0x30/4] > 0.0f) && (((G_0034A7A8 *)D_001A4BE0)->i[0x2850/4] <= 0) && (moby->b[0x60] & 2) && (moby->b[0x95] != 4)) {
        if (moby->b[0x43] != 0x12) {
            func_003C3A10(moby, 0x12, 0, 8);
        }
        func_L01_004450F0(moby, 0x18, 4);
        if (((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] == moby) {
            if (moby->b[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
            func_L01_004450F0(moby, 0x19, -1);
        }
    }
    if ((pvars->b[0x176] == 0xFF) && (pvars->f[0x30/4] <= 0.0f)) {
        if ((moby->b[0x21] != 0xFF) && (moby->b[0xBC] == 0)) {
            func_L01_00445BE0(moby->b[0x21], 0);
            moby->b[0xBC] = 0;
        }
        func_L06_0034FCC8(moby->b, 0);
        func_L01_003303B8((u8 *)moby + 0x10, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    damage_flags = (pvars->b[0x5F] != 0) ? 0x10001 : 1;
    /* First switch: choose the next state from the AI mode. */
    switch (moby->b[0x95]) {
    case 0:
        if ((pvars->i[0x948/4] != -1) && (func_L01_00445AD0(pvars->i[0x948/4], -1, 1) != 0)) {
            break;
        }
        if ((pvars->h[0x234/2] == 1) && (((s32 (*)(void *))func_0038CB00)(pvars->b + 0x8D6) != 0)) {
            func_L01_004450F0(moby, 0xB, 2);
            if (moby->b[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 0, (s32)(((func_003824E0(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
            }
            if ((pvars->i[0x930/4] != 0) && (pvars->i[0x944/4] == -1)) {
                func_L01_004450F0(moby, 0xA, 2);
                if (moby->b[0x43] != 0xE) {
                    func_003C3A10(moby, 0xE, 0, 8);
                }
            }
            if (pvars->i[0x908/4] != 0) {
                s32 r = func_L06_0034A6C8((u8 *)moby);
                if (r == 1) {
                    if (moby->b[0x43] != 4) {
                        func_003C3A10(moby, 4, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x1D, 2);
                    pvars->i[0x908/4] = 2;
                } else if (r == 2) {
                    if (moby->b[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x1E, 2);
                    pvars->i[0x908/4] = 1;
                }
            }
            if (pvars->i[0x95C/4] != -1) {
                func_L01_004450F0(moby, 0x11, 2);
                if (moby->b[0x43] != 7) {
                    func_003C3A10(moby, 7, 0, 8);
                }
            }
            {
            s32 n = pvars->i[0x974/4];
            if ((n != -1) && (D_L06_001DEA4C->e[n].cnt != 0)) {
                func_L01_004450F0(moby, 0xB, 2);
                if (moby->b[0x43] != 0xB) {
                    func_003C3A10(moby, 0xB, 0, (s32)(((func_003824E0(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
                }
            }
            }
            if (pvars->i[0x90C/4] != 0) {
                if (moby->b[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 0x1F, 2);
            }
            if (pvars->i[0x94C/4] != 0) {
                if (moby->b[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 0x20, 2);
            }
        } else if ((pvars->i[0x8D8/4] != 0) && (((s32 (*)(void *))func_0038CB00)(pvars->b + 0x8D6) != 0)) {
            if (moby->b[0x20] == 2) {
                if (moby->b[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 0x20, 2);
            } else {
                func_L01_004450F0(moby, 8, 1);
            }
            pvars->i[0x8D8/4] = 0;
            if (pvars->i[0x8D0/4] < 0xFA) {
                pvars->i[0x8D0/4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234/2] == 1) {
            func_L01_004450F0(moby, 0xB, 2);
            if (moby->b[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 0, 8);
            }
            if (moby->b[0x20] == 2) {
                if (moby->b[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 0x20, 2);
            }
        }
        break;
    case 2:
        if ((pvars->h[0x234/2] != 1) && (func_L01_004561E0(moby) == 0) && (moby->b[0x20] != 0x20)) {
            if (moby->b[0x43] != 0x11) {
                func_003C3A10(moby, 0x11, 0, 8);
            }
            func_L01_004450F0(moby, 8, 1);
            pvars->i[0x8D0/4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
        s32 r = func_L01_00454370(moby, pvars->b + 0x160);
        if (r & 1) {
            if ((moby->b[0x21] != 0xFF) && (moby->b[0xBC] == 0)) {
                func_L01_00445BE0(moby->b[0x21], 0);
                moby->b[0xBC] = 0;
            }
            func_L06_0034FCC8(moby->b, 0);
            func_L01_003303B8((u8 *)moby + 0x10, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234/2] == 1) {
                if (pvars->i[0x95C/4] != -1) {
                    func_L01_004450F0(moby, 0x11, 2);
                    if (moby->b[0x43] != 7) {
                        func_003C3A10(moby, 7, 0, 7);
                    }
                } else {
                    func_L01_004450F0(moby, 0xE, 2);
                    if (moby->b[0x43] != 6) {
                        func_003C3A10(moby, 6, 0, 7);
                    }
                }
            } else {
                if (moby->b[0x43] != 0x11) {
                    func_003C3A10(moby, 0x11, 0, 8);
                }
                func_L01_004450F0(moby, 8, 1);
                pvars->i[0x8D0/4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        if ((pvars->b[0x176] == 0xFF) && (pvars->f[0x30/4] <= 0.0f)) {
            if ((moby->b[0x21] != 0xFF) && (moby->b[0xBC] == 0)) {
                func_L01_00445BE0(moby->b[0x21], 0);
                moby->b[0xBC] = 0;
            }
            func_L06_0034FCC8(moby->b, 0);
            func_L01_003303B8((u8 *)moby + 0x10, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
            return;
        }
        }
        break;
    }
    /* Second switch: run the current state. */
    switch (moby->b[0x20]) {
                        case 1:
                        case 2:
                            break;
                        case 3:                     /* switch 2 */
                            if (moby->b[0x60] & 2) {
                                if (moby->b[0x43] != 9) {
                                    func_003C3A10(moby, 9, 0, 0);
                                }
                                func_L01_004450F0(moby, 4, -1);
                            }
                            break;
                        case 4:                     /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                wander_angle = func_00382538();
                                wander_distance = func_003824E0(7.0f, 8.0f);
                                qzero(pvars->b + 0x960);
                                pvars->f[0x960/4] = func_0038D098(wander_angle) * wander_distance;
                                pvars->f[0x964/4] = func_0038D0B0(wander_angle) * wander_distance;
                                vec_add_ab(pvars->b + 0x960, pvars->b + 0x910, pvars->b + 0x960);
                            }
                            func_0038CF68(&sp90, (u8 *)moby + 0xC0, 3.0f);
                            vec_add_ab(&sp90, &sp90, moby->b + 0x10);
                            func_L01_0045A748(moby, &sp90);
                            func_L01_0045BD10(moby, func_0038D160(pvars->f[0x960/4] - moby->f[0x10/4], pvars->f[0x964/4] - moby->f[0x14/4]));
                            if (func_0038CF38((u8 *)moby + 0x10, (u8 *)pvars + 0x960) < 0.5f) {
                                func_L01_004450F0(moby, 7, -1);
                                if (moby->b[0x43] != 1) {
                                    func_003C3A10(moby, 1, 1, 0xA);
                                }
                            }
                            break;
                        case 5:                     /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                moby_position = (u8 *)moby + 0x10;
                                func_L01_0045BD78(moby, 0.0032000002f, 0.040000003f, 0.0050265486f, 0.25132743f);
                                path = D_L06_0021CB00[pvars->i[0x950/4]];
                                first_point_distance = func_0038CF38(moby_position, (u8 *)path + 0x10);
                                if (func_0038CF38(moby_position, (u8 *)path + (*path * 0x10)) < first_point_distance) {
                                    func_L01_0045C150(moby, path, 0, *path - 1);
                                } else {
                                    func_L01_0045C150(moby, path, *path - 1, 0);
                                }
                            }
                            if (func_L01_0045BDE8(moby, pvars->i[0x950/4]) != 0) {
                                func_L01_004450F0(moby, 7, -1);
                                if (moby->b[0x43] != 1) {
                                    func_003C3A10(moby, 1, 6, 3);
                                }
                            }
                            break;
                        case 6:                     /* switch 2 */
                            func_L01_004561B8(moby);
                            if ((func_L01_0044E1B8(moby, 8.0f) != 0) && (moby->b[0x42] == 0xA)) {
                                if (moby->b[0x43] != 1) {
                                    func_003C3A10(moby, 1, 6, 3);
                                }
                                func_L01_004450F0(moby, 7, -1);
                                break;
                            }
                            break;
                        case 7:                     /* switch 2 */
                            if ((func_L01_0044E1B8(moby, 61.0f) != 0) && (moby->b[0x42] == 1)) {
                                if (moby->b[0x43] != 6) {
                                    func_003C3A10(moby, 6, 0, 0xA);
                                }
                                func_L01_004450F0(moby, 4, -1);
                                if (pvars->i[0x950/4] != -1) {
                                    func_L01_004450F0(moby, 5, -1);
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 0xA);
                                    }
                                }
                            }
                            break;
                        case 8:                     /* switch 2 */
                            if (moby->b[0x60] & 2) {
                                if (moby->b[0x43] != 6) {
                                    func_003C3A10(moby, 6, 0, 5);
                                }
                                func_L01_004450F0(moby, 4, -1);
                                break;
                            }
                            break;
                        case 36:                    /* switch 2 */
                            if (moby->b[0x42] == 0x1B) {
                                attack_frame = func_L01_004395E0(moby);
                                if ((attack_frame > 8.0f) && (attack_frame < 24.0f)) {
                                    f32 d = func_0038CF38((u8 *)moby + 0x10, (u8 *)pvars + 0x220);
                                    func_0038CF68(&spB0, (u8 *)moby + 0xC0, (d - 1.25f) * 0.0625f);
                                    vec_add_ba(&sp90, moby->b + 0x10, &spB0);
                                    if (attack_frame < 20.0f) {
                                        func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                    }
                                }
                                if (attack_frame > 16.0f) {
                                    func_003C2F58(moby, 0, &spB0);
                                    func_003C2F58(moby, 1, &spC0);
                                    trail_capacity = D_L06_001DD298;
                                    prev_trail_offset = ((pvars->i[0x8DC/4] - 2 + trail_capacity) % trail_capacity) * 0x10;
                                    vec_sub_ab(&spD0, pvars->b + 0x2C0 + pvars->i[0x8DC/4] * 0x10, pvars->b + 0x2C0 + prev_trail_offset);
                                    func_0038CF68(&spD0, &spD0, 1.1f);
                                    spD0.f[2] = 1.0f;
                                    spD0.f[3] = 5627.925f;
                                    func_L01_00446760(&spE0, moby, damage_flags, (f32) pvars->b[0x44], &spD0);
                                    spF0.c[9] = 1;
                                    spF0.uh[5] = moby->uh[0xAA/2];
                                    spF0.c[8] = 0;
                                    ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&spB0, &spC0, 9, moby, &spE0);
                                    ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&spB0, pvars->b + 0x2C0 + prev_trail_offset, 9, moby, &spE0);
                                }
                                if ((attack_frame > 8.0f) && (attack_frame < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30((u8 *)moby + 0x10, 0, 0, 0.5f) + 3.5f, (u8 *)pvars + 0x8E0, 1.09375f, 0.175f, 0.74375004f);
                                }
                                if (attack_frame == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((attack_frame > 16.0f) && (attack_frame < 24.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30((u8 *)moby + 0x10, 0, 0, 0.5f), (u8 *)pvars + 0x8E0, 0.036458332f, 0.21875f, 0.65625f);
                                }
                                if ((attack_frame > 8.0f) && (attack_frame < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if ((func_L01_0044E1B8(moby, 28.0f) != 0) && (((G_0034A7A8 *)D_001A4BE0)->i[0x2850/4] > 0)) {
                                    if ((moby->b[0x21] != 0xFF) && (pvars->b[0x5F] == 0)) {
                                        func_L01_00445BE0((s32) moby->b[0x21], 0);
                                        moby->b[0xBC] = 0U;
                                    }
                                    if (func_00382468(2) != 0) {
                                        if (moby->b[0x43] != 4) {
                                            func_003C3A10(moby, 4, 0, 6);
                                        }
                                        func_L01_004450F0(moby, 0x1B, -1);
                                    } else {
                                        if (moby->b[0x43] != 3) {
                                            func_003C3A10(moby, 3, 0, 6);
                                        }
                                        func_L01_004450F0(moby, 0x1C, -1);
                                    }
                                    break;
                                }
                            }
                            break;
                        case 26:                    /* switch 2 */
                            if (moby->b[0x42] == 5) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    func_0038CF68(&spB0, moby->b + 0xC0, -0.09375f);
                                    vec_add_ba(&sp90, moby->b + 0x10, &spB0);
                                    func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                }
                                if ((t > 8.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, 0.5f) + D_L06_001DD290, pvars->b + 0x8E0, (D_L06_001DD290 * 0.125f) / 1.05f, (D_L06_001DD290 * 0.125f) / 2.1f, D_L06_001DD290 * 0.125f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 24.0f)) {
                                    f32 h = 0.5f;
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, h), pvars->b + 0x8E0, (D_L06_001DD290 * 0.125f) / 12.0f, (D_L06_001DD290 * 0.125f) * h, D_L06_001DD290 * 0.125f);
                                }
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if (func_L01_0044E1B8(moby, 34.0f) != 0) {
                                    if (moby->b[0x43] != 0x1B) {
                                        func_003C3A10(moby, 0x1B, 6, 4);
                                    }
                                    func_L01_004450F0(moby, 0x24, -1);
                                }
                            }
                            break;
                        case 27:                    /* switch 2 */
                            if (moby->b[0x42] == 4) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_0038CF68(&spB0, moby->b + 0xD0, 0.1125f);
                                    vec_add_ba(&sp90, moby->b + 0x10, &spB0);
                                    func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, 0.5f) + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, 0.5f), pvars->b + 0x8E0, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if (func_L01_0044E1B8(moby, 36.0f) != 0) {
                                    if (moby->b[0x43] != 0x10) {
                                        func_003C3A10(moby, 0x10, 0, 6);
                                    }
                                    func_L01_004450F0(moby, 0x17, -1);
                                    if ((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) <= 4.2f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0xF) {
                                            func_003C3A10(moby, 0xF, 0xA, 5);
                                        }
                                        func_L01_004450F0(moby, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 28:                    /* switch 2 */
                            if (moby->b[0x42] == 3) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_0038CF68(&spB0, moby->b + 0xD0, -0.1125f);
                                    vec_add_ba(&sp90, moby->b + 0x10, &spB0);
                                    func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, 0.5f) + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&sp90.f[2], func_003C3D30(moby->b + 0x10, 0, 0, 0.5f), pvars->b + 0x8E0, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if (func_L01_0044E1B8(moby, 36.0f) != 0) {
                                    if (moby->b[0x43] != 0x10) {
                                        func_003C3A10(moby, 0x10, 0, 6);
                                    }
                                    func_L01_004450F0(moby, 0x17, -1);
                                    if ((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) <= 4.2f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0xF) {
                                            func_003C3A10(moby, 0xF, 0xA, 5);
                                        }
                                        func_L01_004450F0(moby, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 31:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->f[0x92C/4] = (f32) moby->f[0xF8/4];
                                pvars->f[0x918/4] = (f32) moby->f[0x18/4];
                            }
                            if (moby->b[0x42] == 5) {
                                sp90.q = moby->q[0x10/16];
                                spA0.q = moby->q[0x10/16];
                                spA0.f[2] -= 1.0f;
                                sp90.f[2] += 15.0f;
                                if (func_003D3CB0(&spA0, &sp90, 0, moby, 0) != 0) {
                                    sp90.q = D_L06_001E8460;
                                }
                                rise_frame = func_L01_004395E0(moby);
                                if ((rise_frame > 8.0f) && (rise_frame < 24.0f)) {
                                    spB0.q = moby->q[0x10/16];
                                }
                                if ((rise_frame > 8.0f) && (rise_frame < 16.0f)) {
                                    rise_step = D_L06_001DD290 * 0.125f;
                                    func_003C41A0(&spB0.f[2], sp90.f[2], (u8 *)pvars + 0x8E0, rise_step / 1.05f, rise_step / 2.1f, rise_step * 1.3f);
                                }
                                if (rise_frame == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                    moby->f[0xF8/4] = func_0038DAB8(moby->f[0xF8/4], 3.1415927f);
                                }
                                if ((rise_frame > 16.0f) && (rise_frame < 24.0f)) {
                                    rise_step_after_turn = D_L06_001DD290 * 0.125f;
                                    func_003C41A0(&spB0.f[2], sp90.f[2], (u8 *)pvars + 0x8E0, rise_step_after_turn / 1.05f, rise_step_after_turn / 2.1f, rise_step_after_turn * 1.3f);
                                }
                                if (rise_frame > 8.0f) {
                                    if (rise_frame < 24.0f) {
                                        func_003C4138((u8 *)moby + 0xF4, 3.1415927f, 0.16755162f);
                                    }
                                }
                                if ((rise_frame > 24.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4] = (s32) (pvars->i[0x8E8/4] + 1);
                                }
                                if ((rise_frame > 8.0f) && (rise_frame < 24.0f)) {
                                    vec_sub_ba(&spC0, &spB0, moby->b + 0x10);
                                    vec_add_ab(moby->b + 0x10, moby->b + 0x10, &spC0);
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    if (moby->b[0x43] != 8) {
                                        func_003C3A10(moby, 8, 3, 6);
                                    }
                                    func_L01_004450F0(moby, 0x26, -1);
                                    if ((pvars->i[0x94C/4] != 0) && (pvars->h[0x234/2] != 1)) {
                                        func_L01_004450F0(moby, 2, 0);
                                        if (moby->b[0x43] != 0) {
                                            func_003C3A10(moby, 0, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 32:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->f[0x92C/4] = (f32) moby->f[0xF8/4];
                                pvars->f[0x918/4] = (f32) moby->f[0x18/4];
                            }
                            if (moby->b[0x42] == 5) {
                                drop_speed = D_L06_001DD290;
                                                                if (fabs_asm(pvars->f[0x918/4] - func_003C3D30(((u8 *)moby + 0x10), 0, 0, 0.1f)) > 16.0f) {
                                    drop_speed = 6.0f;
                                }
                                sp90.q = moby->q[0x10/16];
                                spA0.q = moby->q[0x10/16];
                                spA0.f[2] += 1.0f;
                                sp90.f[2] -= 5.0f;
                                if (func_003D3CB0(&spA0, &sp90, 2, moby, 0) != 0) {
                                    sp90.q = D_L06_001E8460;
                                }
                                drop_frame = func_L01_004395E0(moby);
                                if ((drop_frame > 8.0f) && (drop_frame < 24.0f)) {
                                    spB0.q = moby->q[0x10/16];
                                }
                                if ((drop_frame > 8.0f) && (drop_frame < 16.0f)) {
                                    drop_step = drop_speed * 0.125f;
                                    func_003C41A0(&spB0.f[2], sp90.f[2], (u8 *)pvars + 0x8E0, drop_step / 1.05f, drop_step / 2.1f, drop_step * 1.4f);
                                }
                                if (drop_frame == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                    moby->f[0xF8/4] = func_0038DAB8(moby->f[0xF8/4], 3.1415927f);
                                }
                                if ((drop_frame > 16.0f) && (drop_frame < 24.0f)) {
                                    func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                    drop_step_after_turn = drop_speed * 0.125f;
                                    func_003C41A0(&spB0.f[2], sp90.f[2], (u8 *)pvars + 0x8E0, drop_step_after_turn / 1.05f, drop_step_after_turn / 2.1f, drop_step_after_turn * 1.4f);
                                }
                                if (drop_frame > 8.0f) {
                                    if (drop_frame < 24.0f) {
                                        func_003C4138((u8 *)moby + 0xF4, 0.0f, 0.16755162f);
                                    }
                                }
                                if ((drop_frame > 24.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4] = (s32) (pvars->i[0x8E8/4] + 1);
                                }
                                if ((drop_frame > 8.0f) && (drop_frame < 24.0f)) {
                                    vec_sub_ab(&spC0, &spB0, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spC0);
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    if (moby->b[0x43] != 0xF) {
                                        func_003C3A10(moby, 0xF, 0xA, 7);
                                    }
                                    func_L01_004450F0(moby, 0x12, -1);
                                    if (func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) > 3.0f) {
                                        if (moby->b[0x43] != 0x1B) {
                                            func_003C3A10(moby, 0x1B, 6, 4);
                                        }
                                        func_L01_004450F0(moby, 0x24, -1);
                                    }
                                    if (func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) > 6.0f) {
                                        func_L01_004450F0(moby, 0xB, 2);
                                        if (moby->b[0x43] != 0xB) {
                                            func_003C3A10(moby, 0xB, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 29:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->q[0x920/16] = moby->q[0xD0/16];
                            }
                            if (moby->b[0x42] == 4) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    spA0.q = moby->q[0x10/16];
                                    func_0038CF68(&spB0, pvars->b + 0x920, 3.0f);
                                    vec_add_ba(&spB0, moby->b + 0x10, &spB0);
                                    if (func_003D3CB0(moby->b + 0x10, &spB0, 0, moby, 0) != 0) {
                                        spB0.q = D_L06_001E8460;
                                    } else {
                                        spB0.q = moby->q[0x10/16];
                                    }
                                    func_L06_0042B660(&spA0, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&spA0.f[2], pvars->f[0x918/4] + 2.0f + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&spA0.f[2], pvars->f[0x918/4] + 2.0f + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_003C4138(moby->b + 0xF0, 1.5707964f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4]++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ba(&sp90, &spA0, moby->b + 0x10);
                                    vec_add_ab(moby->b + 0x10, moby->b + 0x10, &sp90);
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    if (moby->b[0x43] != 8) {
                                        func_003C3A10(moby, 8, 3, 6);
                                    }
                                    func_L01_004450F0(moby, 0x26, -1);
                                }
                            }
                            break;
                        case 33:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->q[0x920/16] = moby->q[0xE0/16];
                            }
                            if (moby->b[0x42] == 4) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    U16_0034A7A8 *a = &sp90;
                                    U16_0034A7A8 *b = &spB0;
                                    u8 *p = moby->b + 0x10;
                                    a->q = *(u128_0034A7A8 *)p;
                                    func_0038CF68(b, pvars->b + 0x920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (func_003D3CB0(p, b, 0, moby, 0) != 0) {
                                        b->q = D_L06_001E8460;
                                    }
                                    func_L06_0042B660(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4] + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4], pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_003C4138(moby->b + 0xF0, 0.0f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4]++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    func_L01_004450F0(moby, 0xB, 2);
                                    if (moby->b[0x43] != 0xB) {
                                        func_003C3A10(moby, 0xB, 0, 8);
                                    }
                                    if (pvars->i[0x930/4] != 0) {
                                        func_L01_004450F0(moby, 0xA, -1);
                                        if (moby->b[0x43] != 0xE) {
                                            func_003C3A10(moby, 0xE, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 30:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->q[0x920/16] = moby->q[0xD0/16];
                            }
                            if (moby->b[0x42] == 3) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    sp90.q = moby->q[0x10/16];
                                    func_0038CF68(&spB0, pvars->b + 0x920, -3.0f);
                                    vec_add_ba(&spB0, moby->b + 0x10, &spB0);
                                    if (func_003D3CB0(moby->b + 0x10, &spB0, 0, moby, 0) != 0) {
                                        spB0.q = D_L06_001E8460;
                                    } else {
                                        spB0.q = moby->q[0x10/16];
                                    }
                                    func_L06_0042B660(&sp90, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4] + 2.0f + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4] + 2.0f + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_003C4138(moby->b + 0xF0, -1.5707964f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4]++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vu0_q a, b, c, d, e, f, g;
                                    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(moby->b + 0x10)));
                                    __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&sp90));
                                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(b), "j"(a));
                                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&spA0) : "j"(c));
                                    __asm__("lqc2 %0, %1" : "=j"(d) : "m"(*(vu0_v4 *)(moby->b + 0x10)));
                                    __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)&spA0));
                                    __asm__("vadd.xyz %0, %1, %2" : "=j"(g) : "j"(e), "j"(d));
                                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby->b + 0x10)) : "j"(g));
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    if (moby->b[0x43] != 8) {
                                        func_003C3A10(moby, 8, 3, 6);
                                    }
                                    func_L01_004450F0(moby, 0x26, -1);
                                }
                            }
                            break;
                        case 34:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                pvars->q[0x920/16] = moby->q[0xE0/16];
                            }
                            if (moby->b[0x42] == 3) {
                                f32 t = func_L01_004395E0(moby);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    U16_0034A7A8 *a = &sp90;
                                    U16_0034A7A8 *b = &spB0;
                                    u8 *p = moby->b + 0x10;
                                    a->q = *(u128_0034A7A8 *)p;
                                    func_0038CF68(b, pvars->b + 0x920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (func_003D3CB0(p, b, 0, moby, 0) != 0) {
                                        b->q = D_L06_001E8460;
                                    }
                                    func_L06_0042B660(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4] + 2.0f, pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pvars->i[0x8E0/4] = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    func_003C41A0(&sp90.f[2], pvars->f[0x918/4], pvars->b + 0x8E0, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    func_003C4138(moby->b + 0xF0, 0.0f, 0.08377581f);
                                }
                                if ((t > 23.0f) && (pvars->i[0x930/4] == 0)) {
                                    pvars->i[0x8E8/4]++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, moby->b + 0x10);
                                    func_L01_0045AA30(moby, &spA0);
                                }
                                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                                    func_L01_004450F0(moby, 0xB, 2);
                                    if (moby->b[0x43] != 0xB) {
                                        func_003C3A10(moby, 0xB, 0, 8);
                                    }
                                    if (pvars->i[0x930/4] != 0) {
                                        func_L01_004450F0(moby, 0xA, -1);
                                        if (moby->b[0x43] != 0xE) {
                                            func_003C3A10(moby, 0xE, 0, 8);
                                        }
                                    }
                                }
                            }
                            break;
                        case 38:                    /* switch 2 */
                            if (moby->b[0x60] & 2) {
                                if (moby->b[0x43] != 9) {
                                    func_003C3A10(moby, 9, 0, 5);
                                }
                                func_L01_004450F0(moby, 0x27, -1);
                                break;
                            }
                            break;
                        case 39:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                                pvars->i[0xA8/4] = (s32) (pvars->i[0xA8/4] | 4);
                                pvars->f[0x78/4] = 0.7f;
                                pvars->f[0x7C/4] = 0.7f;
                                moby->uh[0x34/2] = (u16) (moby->uh[0x34/2] | 0x100);
                                pvars->f[0x80/4] = 12.566371f;
                                pvars->i[0xA8/4] = (s32) (pvars->i[0xA8/4] | 1);
                            }
                            func_0038CF68(&sp90, (u8 *)moby + 0xC0, 7.0f);
                            vec_add_ba(&sp90, moby->b + 0x10, &sp90);
                            func_L01_0045D218(moby, (u8 *)pvars + 0x220);
                            if ((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < 13.0f) && (pvars->i[0x90C/4] == 0)) {
                                if (moby->b[0x43] != 0xA) {
                                    func_003C3A10(moby, 0xA, 2, 2);
                                }
                                func_L01_004450F0(moby, 0x28, -1);
                            }
                            if (pvars->i[0x90C/4] != 0) {
                                if (func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < 2.5f) {
                                    if (moby->b[0x43] != 0xA) {
                                        func_003C3A10(moby, 0xA, 2, 2);
                                    }
                                    func_L01_004450F0(moby, 0x28, -1);
                                    break;
                                }
                            }
                            break;
                        case 40:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                moby->uh[0x34/2] = (u16) (moby->uh[0x34/2] & 0xFEFF);
                                pvars->f[0x74/4] = 0.5f;
                                pvars->f[0x70/4] = 0.7f;
                                pvars->f[0x78/4] = 0.5f;
                                pvars->f[0x7C/4] = 1.0f;
                                pvars->f[0x80/4] = 0.7853982f;
                                pvars->f[0xA0/4] = 0.34906584f;
                                pvars->f[0x9C/4] = 0.00392f;
                                pvars->i[0xA8/4] &= ~4;
                                pvars->i[0xA8/4] &= ~1;
                            }
                            if ((func_L01_0044E1B8(moby, 8.0f) != 0) && (moby->b[0x42] == 0xA)) {
                                if (moby->b[0x43] != 0) {
                                    func_003C3A10(moby, 0, 0, 8);
                                }
                                func_L01_004450F0(moby, 0x23, -1);
                                if (pvars->i[0x90C/4] != 0) {
                                    sp90.q = moby->q[0x10/16];
                                    spA0.q = moby->q[0x10/16];
                                    spA0.f[2] += 1.0f;
                                    sp90.f[2] -= 5.0f;
                                    if (func_003D3CB0(&spA0, &sp90, 0, moby, 0) != 0) {
                                        if (D_L06_001E8458 == 0) {
                                            func_L01_004450F0(moby, 0x20, -1);
                                            if (moby->b[0x43] != 5) {
                                                func_003C3A10(moby, 5, 5, 3);
                                            }
                                        }
                                    } else {
                                        func_L01_004450F0(moby, 0x20, -1);
                                        if (moby->b[0x43] != 5) {
                                            func_003C3A10(moby, 5, 5, 3);
                                        }
                                    }
                                }
                                dodge_side = pvars->i[0x908/4];
                                if (dodge_side == 1) {
                                    func_L01_004450F0(moby, 0x21, -1);
                                    if (moby->b[0x43] != 4) {
                                        func_003C3A10(moby, 4, 0, 5);
                                    }
                                } else if (dodge_side == 2) {
                                    func_L01_004450F0(moby, 0x22, -1);
                                    if (moby->b[0x43] != 3) {
                                        func_003C3A10(moby, 3, 0, 5);
                                    }
                                }
                            }
                            break;
                        case 35:                    /* switch 2 */
                            sp90.q = moby->q[0x10/16];
                            spA0.q = moby->q[0x10/16];
                            spA0.f[2] += 1.0f;
                            sp90.f[2] -= 5.0f;
                            if (func_003D3CB0(&spA0, &sp90, 0, moby, 0) != 0) {
                                if (D_L06_001E8458 == 0) {
                                    func_L01_004450F0(moby, 0x20, -1);
                                    if (moby->b[0x43] != 5) {
                                        func_003C3A10(moby, 5, 5, 3);
                                    }
                                }
                            } else {
                                func_L01_004450F0(moby, 0x20, -1);
                                if (moby->b[0x43] != 5) {
                                    func_003C3A10(moby, 5, 5, 3);
                                }
                            }
                            break;
                        case 10:                    /* switch 2 */
                            if ((func_L01_004395E0(moby) > 12.0f) && (moby->b[0x42] == 0xE)) {
                                pvars->i[0x8E8/4] = (s32) (pvars->i[0x8E8/4] + 1);
                            }
                            if ((func_L01_0044E1B8(moby, 25.0f) != 0) && (moby->b[0x42] == 0xE)) {
                                pvars->i[0x8E8/4] = (s32) (pvars->i[0x8E8/4] + 1);
                                func_L01_004450F0(moby, 0xB, -1);
                                if (moby->b[0x43] != 0xB) {
                                    func_003C3A10(moby, 0xB, 0, 5);
                                }
                            }
                            break;
                        case 11:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
                                pvars->f[0xA4/4] = 2.5f;
                            }
                            if (moby->b[0x60] & 2) {
                                func_L01_004450F0(moby, 0xC, -1);
                                if (moby->b[0x43] != 0xC) {
                                    start_keyframe = func_00382468(3);
                                    func_003C3A10(moby, 0xC, start_keyframe, (s32) ((func_00382468(4) * 5) + 2) / 6);
                                }
                                temp_v1_2 = pvars->i[0x944/4];
                                if (temp_v1_2 != -1) {
                                    func_L01_004450F0(moby, 0x10, -1);
                                    break;
                                }
                                temp_a0_5 = pvars->i[0x974/4];
                                if ((temp_a0_5 != temp_v1_2) && (D_L06_001DEA4C->e[temp_a0_5].cnt != 0)) {
                                    func_L01_004450F0(moby, 0x16, -1);
                                    break;
                                }
                            }
                            break;
                        case 12:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                if ((moby->b[0x21] != 0xFF) && (pvars->b[0x5F] == 0)) {
                                    func_L01_00445BE0(moby->b[0x21], 1);
                                    moby->b[0xBC] = 0;
                                }
                                func_L01_00459188(moby, pvars->p[0x230/4], pvars->b + 0x9A0);
                            }
                            func_L01_00458F78(moby, pvars->b + 0x9A0, 0, 0);
                            func_L01_0045A748(moby, pvars->b + 0x9A0);
                            if (pvars->p[0x230/4] != pvars->p[0x9F0/4]) {
                                func_L01_00459188(moby, pvars->p[0x230/4], pvars->b + 0x9A0);
                            }
                            if (func_0038CF38(pvars->b + 0x9A0, pvars->b + 0x220) < 1.0f) {
                                pvars->f[0xA4/4] = 2.5f;
                            } else {
                                pvars->f[0xA4/4] = 0.5f;
                            }
                            if (((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < 3.5f) && (func_L01_0044E1B8(moby, 14.0f) != 0)) || (moby->b[0xBC] != 0)) {
                                pvars->f[0xA4/4] = 1.5f;
                                func_L01_004450F0(moby, 0xD, -1);
                                if (moby->b[0x43] != 0xD) {
                                    func_003C3A10(moby, 0xD, 0, 4);
                                }
                            }
                            break;
                        case 13:                    /* switch 2 */
                            if (pvars->i[0x930/4] == 0) {
                                pvars->i[0x8E8/4] = (s32) (pvars->i[0x8E8/4] + 1);
                            }
                            if ((func_L01_0044E1B8(moby, 3.0f) != 0) && (moby->b[0x42] == 0xD)) {
                                if (moby->b[0x43] != 0x1C) {
                                    func_003C3A10(moby, 0x1C, 0, 5);
                                }
                                func_L01_004450F0(moby, 0x14, -1);
                                if ((pvars->i[0x930/4] != 0) && (pvars->i[0x8E8/4] == 0)) {
                                    func_L01_004450F0(moby, 0xA, 2);
                                    if (moby->b[0x43] != 0xE) {
                                        func_003C3A10(moby, 0xE, 0, 8);
                                    }
                                }
                                if (moby->b[0xBC] != 0) {
                                    if (moby->b[0x43] != 0) {
                                        func_003C3A10(moby, 0, 0, 7);
                                    }
                                    func_L01_004450F0(moby, 9, -1);
                                }
                                temp_a0_6 = pvars->i[0x974/4];
                                if ((temp_a0_6 != -1) && (D_L06_001DEA4C->e[temp_a0_6].cnt != 0)) {
                                    func_L01_004450F0(moby, 0x15, -1);
                                    if (moby->b[0x43] != 0x14) {
                                        func_003C3A10(moby, 0x14, 0, 0xC);
                                    }
                                }
                            }
                            break;
                        case 9:                     /* switch 2 */
                            if (moby->b[0xBC] == 0) {
                                func_L01_004450F0(moby, 0xB, -1);
                                if (moby->b[0x43] != 0xB) {
                                    func_003C3A10(moby, 0xB, 0, 5);
                                }
                            }
                            if (moby->b[0x42] == 0) {
                                if (func_00382468(3) == 0) {
                                    if (moby->b[0x43] != 0x10) {
                                        func_003C3A10(moby, 0x10, 0, 7);
                                    }
                                } else if (func_00382468(2) != 0) {
                                    if (moby->b[0x43] != 0x11) {
                                        func_003C3A10(moby, 0x11, 0, 7);
                                    }
                                } else if (moby->b[0x43] != 0xE) {
                                    func_003C3A10(moby, 0xE, 0, 8);
                                }
                            }
                            if ((moby->b[0x42] == 0xE) && (moby->b[0x60] & 2)) {
                                if (func_00382468(2) == 0) {
                                    if (moby->b[0x43] != 0x10) {
                                        func_003C3A10(moby, 0x10, 0, 7);
                                    }
                                } else if (moby->b[0x43] != 0x11) {
                                    func_003C3A10(moby, 0x11, 0, 7);
                                }
                            }
                            if ((moby->b[0x42] == 0x10) && (moby->b[0x60] & 2)) {
                                if (func_00382468(2) == 0) {
                                    if (moby->b[0x43] != 0xE) {
                                        func_003C3A10(moby, 0xE, 0, 7);
                                    }
                                } else if (moby->b[0x43] != 0x11) {
                                    func_003C3A10(moby, 0x11, 0, 7);
                                }
                            }
                            if ((moby->b[0x42] == 0x11) && (moby->b[0x60] & 2)) {
                                func_00382468(2);
                                if (moby->b[0x43] != 0x10) {
                                    func_003C3A10(moby, 0x10, 0, 7);
                                }
                            }
                            break;
                        case 14:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                pvars->f[0xA4/4] = 2.5f;
                            }
                            func_L01_0045A748(moby, (u8 *)pvars + 0x220);
                            if (func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) <= 2.5f) {
                                if (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f) {
                                    if (moby->b[0x43] != 0x1C) {
                                        func_003C3A10(moby, 0x1C, 4, 5);
                                    }
                                    func_L01_004450F0(moby, 0x14, -1);
                                }
                            }
                            if ((func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) > 6.0f) || ((u16) moby->uh[0x96/2] >= 0xFBU)) {
                                func_L01_004450F0(moby, 0xB, 2);
                                if (moby->b[0x43] != 0xB) {
                                    func_003C3A10(moby, 0xB, 0, 8);
                                }
                            }
                            if (moby->b[0xBC] != 0) {
                                func_L01_004450F0(moby, 9, -1);
                                if (moby->b[0x43] != 0) {
                                    func_003C3A10(moby, 0, 0, 8);
                                }
                            }
                            break;
                        case 16:                    /* switch 2 */
                            if (pvars->i[0x970/4] != 0) {
                                if (func_L01_004561B8(moby) != 0) {
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 7);
                                    }
                                    func_L01_0045BD78(moby, 0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f);
                                    pvars->f[0xA4/4] = 2.5f;
                                }
                                if (func_L01_0045BDE8(moby, pvars->i[0x944/4]) == 0) {
                                    break;
                                }
                                if (pvars->i[0x930/4] == 0) {
                                    pvars->i[0x944/4] = -1;
                                    func_L01_004450F0(moby, 0xE, -1);
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 7);
                                    }
                                }
                                if (pvars->i[0x930/4] != 0) {
                                    pvars->i[0x944/4] = -1;
                                    func_L01_004450F0(moby, 0xA, 2);
                                    if (moby->b[0x43] != 0xE) {
                                        func_003C3A10(moby, 0xE, 0, 8);
                                    }
                                }
                                if (func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < 3.5f) {
                                    pvars->i[0x944/4] = -1;
                                    pvars->f[0xA4/4] = 1.5f;
                                    if (moby->b[0x43] != 0x1C) {
                                        func_003C3A10(moby, 0x1C, 0, 5);
                                    }
                                    func_L01_004450F0(moby, 0x14, -1);
                                    break;
                                }
                                {
                                s32 n = pvars->i[0x974/4];
                                if ((n != -1) && (D_L06_001DEA4C->e[n].cnt != 0)) {
                                    func_L01_004450F0(moby, 0x16, -1);
                                }
                                }
                            } else {
                                if (func_L01_0045BDE8(moby, pvars->i[0x944/4]) != 0) {
                                    if (pvars->i[0x930/4] == 0) {
                                        pvars->i[0x944/4] = -1;
                                        func_L01_004450F0(moby, 0xC, -1);
                                    }
                                    if ((pvars->i[0x930/4] != 0) && (func_L01_0044E1B8(moby, 14.0f) != 0)) {
                                        pvars->i[0x944/4] = -1;
                                        func_L01_004450F0(moby, 0xD, -1);
                                        if (moby->b[0x43] != 0xD) {
                                            func_003C3A10(moby, 0xD, 0, 4);
                                        }
                                    }
                                    {
                                    s32 n = pvars->i[0x974/4];
                                    if ((n != -1) && (D_L06_001DEA4C->e[n].cnt != 0)) {
                                        func_L01_004450F0(moby, 0x16, -1);
                                    }
                                    }
                                }
                                if ((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < 3.5f) && (func_L01_0044E1B8(moby, 14.0f) != 0)) {
                                    pvars->i[0x944/4] = -1;
                                    pvars->f[0xA4/4] = 1.5f;
                                    func_L01_004450F0(moby, 0xD, -1);
                                    if (moby->b[0x43] != 0xD) {
                                        func_003C3A10(moby, 0xD, 0, 4);
                                    }
                                }
                            }
                            break;
                        case 15:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                                pvars->f[0xA4/4] = 2.5f;
                                func_L01_00459188(moby, pvars->p[0x230/4], ((u8 *)pvars + 0x9A0));
                            }
                            func_L01_00458F78(moby, ((u8 *)pvars + 0x9A0), 0, 0);
                            func_L01_0045A748(moby, ((u8 *)pvars + 0x9A0));
                            target_moby = pvars->p[0x230/4];
                            if (target_moby != pvars->i[0x9F0/4]) {
                                func_L01_00459188(moby, target_moby, ((u8 *)pvars + 0x9A0));
                            }
                            target_position = (u8 *)pvars + 0x220;
                            if ((func_0038CF38(((u8 *)moby + 0x10), target_position) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                if (moby->b[0x43] != 0xF) {
                                    func_003C3A10(moby, 0xF, 0, 5);
                                }
                                func_L01_004450F0(moby, 0x12, -1);
                            }
                            if (func_0038CF38(((u8 *)moby + 0x10), target_position) > 8.0f) {
                                func_L01_004450F0(moby, 0xB, 2);
                                if (moby->b[0x43] != 0xB) {
                                    func_003C3A10(moby, 0xB, 0, 8);
                                }
                            }
                            if (moby->b[0xBC] != 0) {
                                func_L01_004450F0(moby, 9, -1);
                                if (moby->b[0x43] != 0) {
                                    func_003C3A10(moby, 0, 0, 8);
                                }
                            }
                            break;
                        case 17:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                func_L01_0045BD78(moby, 0.0048f, 0.080000006f, 0.010053097f, 0.25132743f);
                            }
                            cuboid_position = (u8 *)&D_L06_001DEE80[pvars->i[0x95C/4]].pos;
                            goal = cuboid_position;
                            if (func_0038CF38((u8 *)moby + 0x10, cuboid_position) <= 1.0f) {
                                if (!(func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                    temp_v0_8 = pvars->p[0x230/4];
                                    func_L01_0045BD10(moby, func_0038D160(((G_0034A7A8 *)(temp_v0_8))->f[0x10/4] - moby->f[0x10/4], ((G_0034A7A8 *)(temp_v0_8))->f[0x14/4] - moby->f[0x14/4]));
                                } else {
                                    func_L01_004450F0(moby, 0x15, -1);
                                    if (moby->b[0x43] != 0x14) {
                                        func_003C3A10(moby, 0x14, 0, 0xC);
                                    }
                                }
                            } else {
                                func_L01_0045A748(moby, goal);
                            }
                            break;
                        case 22:                    /* switch 2 */
                            if (func_L01_004561B8(moby) != 0) {
                                s32 n;
                                func_L01_0045BD78(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
                                n = pvars->i[0x974/4];
                                if ((n != -1) && (D_L06_001DEA4C->e[n].cnt != 0)) {
                                    s32 k;
                                    *(u128_0034A7A8 *)(pvars->b + 0x980) = *(u128_0034A7A8 *)((u8 *)D_L06_001DEE80 + (**(s32 **)((u8 *)D_L06_001DEA4C + n * 0x30 + 0x40) << 7) + 0x30);
                                    for (k = 0; k < D_L06_001DEA4C->e[pvars->i[0x974/4]].cnt; k++) {
                                        E80_0034A7A8 *e = &D_L06_001DEE80[D_L06_001DEA4C->e[pvars->i[0x974/4]].list[k]];
                                        f32 d = func_0038CF38(&e->pos, pvars->b + 0x220);
                                        if (((func_0038CF38(pvars->b + 0x980, pvars->b + 0x220) < d) || (func_0038CF38(moby->b + 0x10, pvars->b + 0x980) < 2.0f)) && (func_0038CF38(moby->b + 0x10, &e->pos) > 2.0f)) {
                                            pvars->q[0x980/16] = e->pos;
                                        }
                                    }
                                }
                                pvars->f[0xA4/4] = 0.5f;
                            }
                            if (func_0038CF38(moby->b + 0x10, pvars->b + 0x980) < 1.0f) {
                                func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]));
                                if (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.27925268f) {
                                    func_L01_004450F0(moby, 0xD, -1);
                                    if (moby->b[0x43] != 0xD) {
                                        func_003C3A10(moby, 0xD, 0, 4);
                                    }
                                }
                            } else {
                                func_L01_0045A748(moby, pvars->b + 0x980);
                            }
                            break;
                        case 18:                    /* switch 2 */
                            func_003C2F58(moby, 0, &sp90);
                            func_003C2F58(moby, 1, &spA0);
                            trail_slots = D_L06_001DD298;
                            trail_offset = ((pvars->i[0x8DC/4] - 2 + trail_slots) % trail_slots) * 0x10;
                            vec_sub_ab(&spB0, pvars->b + 0x2C0 + pvars->i[0x8DC/4] * 0x10, pvars->b + 0x2C0 + trail_offset);
                            func_0038CF68(&spB0, &spB0, 2.5f);
                            spB0.f[2] = 1.0f;
                            spB0.f[3] = 5627.925f;
                            func_L01_00446760(&spC0, moby, damage_flags, (f32) pvars->b[0x44], &spB0);
                            spD0.c[9] = 1;
                            spD0.uh[5] = moby->uh[0xAA/2];
                            spD0.c[8] = 0;
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, &spA0, 9, moby, &spC0);
                            {
                            vu0_q a, b, c, d, e;
                            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(moby->b + 0x10)));
                            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(pvars->b + 0x2C0 + trail_offset)));
                            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_v4 *)(moby->b + 0x10)));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(b), "j"(a));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(&sp110)) : "j"(d));
                            __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)(&spA0)));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(e) : "j"(e), "j"(c));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(&spF0)) : "j"(e));
                            }
                            func_L01_0044C280(&sp100, &sp110, &spF0, 0, 0.2f);
                            vec_add_ab(&sp100, &sp100, moby->b + 0x10);
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, &sp100, 9, moby, &spC0);
                            func_L01_0044C280(&sp100, &sp110, &spF0, 0, 0.4f);
                            vec_add_ab(&sp100, &sp100, moby->b + 0x10);
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, &sp100, 9, moby, &spC0);
                            func_L01_0044C280(&sp100, &sp110, &spF0, 0, 0.6f);
                            vec_add_ab(&sp100, &sp100, moby->b + 0x10);
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, &sp100, 9, moby, &spC0);
                            func_L01_0044C280(&sp100, &sp110, &spF0, 0, 0.8f);
                            vec_add_ab(&sp100, &sp100, moby->b + 0x10);
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, &sp100, 9, moby, &spC0);
                            ((s32 (*)(void *, void *, s32, void *, void *))func_003D3CB0)(&sp90, pvars->b + (trail_offset + 0x2C0), 9, moby, &spC0);
                            if ((func_L01_0044E1B8(moby, 30.0f) != 0) && (moby->b[0x42] == 0xF) && (((G_0034A7A8 *)D_001A4BE0)->i[0x2850/4] > 0)) {
                                if (func_00382468(4) == 0) {
                                    if (func_00382468(2) != 0) {
                                        if (moby->b[0x43] != 0x11) {
                                            func_003C3A10(moby, 0x11, 0xD, 7);
                                        }
                                    } else if (moby->b[0x43] != 0x10) {
                                        func_003C3A10(moby, 0x10, 0xA, 8);
                                    }
                                    func_L01_004450F0(moby, 0x17, -1);
                                    if (((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] == moby) {
                                        if (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.61086524f) {
                                            func_L01_004450F0(moby, 0x15, -1);
                                            if (moby->b[0x43] != 0x14) {
                                                func_003C3A10(moby, 0x14, 0, 0xC);
                                            }
                                        }
                                    }
                                }
                                if (((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] != moby) {
                                    if ((func_0038CF38(moby->b + 0x10, (u8 *)pvars + 0x220) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0x13) {
                                            func_003C3A10(moby, 0x13, 0xA, 5);
                                        }
                                        func_L01_004450F0(moby, 0x13, -1);
                                        break;
                                    }
                                }
                            } else if (moby->b[0x60] & 2) {
                                if ((func_0038CF38((u8 *)moby + 0x10, (u8 *)pvars + 0x220) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                    if (moby->b[0x43] != 0x13) {
                                        func_003C3A10(moby, 0x13, 8, 7);
                                    }
                                    func_L01_004450F0(moby, 0x13, -1);
                                    break;
                                }
                                if (moby->b[0x43] != 6) {
                                    func_003C3A10(moby, 6, 0, 8);
                                }
                                func_L01_004450F0(moby, 0xE, -1);
                                if (func_00382468(5) == 0) {
                                    if (moby->b[0x43] != 0x1B) {
                                        func_003C3A10(moby, 0x1B, 6, 4);
                                    }
                                    func_L01_004450F0(moby, 0x24, -1);
                                }
                                if ((((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] == moby) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.61086524f)) {
                                    func_L01_004450F0(moby, 0x15, -1);
                                    if (moby->b[0x43] != 0x14) {
                                        func_003C3A10(moby, 0x14, 0, 0xC);
                                    }
                                }
                            }
                            break;
                        case 20:                    /* switch 2 */
                            if ((func_L01_0044E1B8(moby, 30.0f) != 0) && (moby->b[0x42] == 0x1C) && (((G_0034A7A8 *)D_001A4BE0)->i[0x2850/4] > 0)) {
                                if ((((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] != moby) && (func_0038CF38((u8 *)moby + 0x10, (u8 *)pvars + 0x220) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                    func_L01_004450F0(moby, 0x13, -1);
                                    if (moby->b[0x43] != 0x13) {
                                        func_003C3A10(moby, 0x13, 8, 5);
                                    }
                                } else {
                                    if (moby->b[0x43] != 0x1B) {
                                        func_003C3A10(moby, 0x1B, 0, 0xC);
                                    }
                                    func_L01_004450F0(moby, 0x24, -1);
                                }
                            }
                            if ((func_L01_004395E0(moby) > 12.0f) && (moby->b[0x42] == 0x1C)) {
                                func_L01_004468C8(moby, 8, 0.25f, damage_flags, (f32) pvars->b[0x45], 2.5f, 0, 1, 0);
                                func_L01_004468C8(moby, 9, 0.45f, damage_flags, (f32) pvars->b[0x45], 2.5f, 0, 1, 0);
                                func_L01_004468C8(moby, 7, 0.75f, damage_flags, (f32) pvars->b[0x45], 2.5f, 0, 1, 0);
                            }
                            break;
                        case 19:                    /* switch 2 */
                            if (moby->b[0x42] != moby->b[0x43]) {
                                temp_v0_9 = pvars->p[0x230/4];
                                func_L01_0045BD10(moby, func_0038D160(((G_0034A7A8 *)(temp_v0_9))->f[0x10/4] - moby->f[0x10/4], ((G_0034A7A8 *)(temp_v0_9))->f[0x14/4] - moby->f[0x14/4]));
                            }
                            if (func_L01_004395E0(moby) < 20.0f) {
                                func_L01_004468C8(moby, 4, 0.3f, damage_flags, (f32) pvars->b[0x46], 2.0f, 0, 1, 0);
                            }
                            if ((func_L01_0044E1B8(moby, 25.0f) != 0) && (moby->b[0x42] == 0x13) && (((G_0034A7A8 *)D_001A4BE0)->i[0x2850/4] > 0)) {
                                if (((G_0034A7A8 *)D_001A4BE0)->p[0x2808/4] != moby) {
                                    func_L01_004450F0(moby, 0x1A, -1);
                                    if (moby->b[0x43] != 5) {
                                        func_003C3A10(moby, 5, 5, 3);
                                    }
                                    break;
                                }
                                if (moby->b[0x43] != 0x1B) {
                                    func_003C3A10(moby, 0x1B, 0, 0xC);
                                }
                                func_L01_004450F0(moby, 0x24, -1);
                                break;
                            }
                            break;
                        case 21:                    /* switch 2 */
                            if ((func_L01_0044E1B8(moby, 15.5f) != 0) && (moby->b[0x42] == 0x14)) {
                                func_003C2F58(moby, 4, &spA0);
                                vec_sub_ab(&sp90, pvars->b + 0x220, &spA0);
                                func_0038CF68(&sp90, &sp90, 0.50000006f);
                                if (pvars->b[0x5F] != 0) {
                                    func_0038CF68(&sp90, &sp90, 1.0000001f);
                                }
                                func_L06_003584D0(moby, &sp90, &spA0, (u8 *)moby + 0xF0, 1, 0, (f32) pvars->b[0x46]);
                            }
                            if (func_L01_0044E1B8(moby, 26.0f) != 0) {
                                if (moby->b[0x42] == 0x14) {
                                    throw_target = (u8 *)pvars + 0x220;
                                    if (func_0038CF38(((u8 *)moby + 0x10), throw_target) > 6.0f) {
                                        func_L01_004450F0(moby, 0xB, 2);
                                        if (moby->b[0x43] != 0xB) {
                                            func_003C3A10(moby, 0xB, 0, 5);
                                        }
                                    } else {
                                        if (moby->b[0x43] != 6) {
                                            func_003C3A10(moby, 6, 0, 8);
                                        }
                                        func_L01_004450F0(moby, 0xE, -1);
                                    }
                                    if (func_0038CF38(((u8 *)moby + 0x10), throw_target) < 8.0f) {
                                        if (moby->b[0x43] != 0x1B) {
                                            func_003C3A10(moby, 0x1B, 0, 0xC);
                                        }
                                        func_L01_004450F0(moby, 0x24, -1);
                                    }
                                    if (pvars->i[0x95C/4] != -1) {
                                        func_L01_004450F0(moby, 0x11, -1);
                                        if (moby->b[0x43] != 7) {
                                            func_003C3A10(moby, 7, 0, 5);
                                        }
                                    }
                                    temp_a0_10 = pvars->i[0x974/4];
                                    if ((temp_a0_10 != -1) && (D_L06_001DEA4C->e[temp_a0_10].cnt != 0)) {
                                        func_L01_004450F0(moby, 0xB, 2);
                                        if (moby->b[0x43] != 0xB) {
                                            func_003C3A10(moby, 0xB, 0, (s32) (((func_003824E0(6.0f, 12.0f) * 5.0f) + 2.0f) / 6.0f));
                                        }
                                    }
                                }
                            }
                            break;
                        case 23:                    /* switch 2 */
                            sequence = moby->b[0x42];
                            if (sequence == 0x10) {
                                if (moby->b[0x60] & 2) {
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 7);
                                    }
                                    func_L01_004450F0(moby, 0xE, -1);
                                    if ((func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0x13) {
                                            func_003C3A10(moby, 0x13, 8, 7);
                                        }
                                        func_L01_004450F0(moby, 0x13, -1);
                                    }
                                    if (func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) > 6.0f) {
                                        if (moby->b[0x43] != 7) {
                                            func_003C3A10(moby, 7, 0, 7);
                                        }
                                        func_L01_004450F0(moby, 0xF, -1);
                                        break;
                                    }
                                }
                            } else if (sequence == 0x11) {
                                if (func_L01_0044E1B8(moby, 38.0f) != 0) {
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 7);
                                    }
                                    func_L01_004450F0(moby, 0xE, -1);
                                    if ((func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0xF) {
                                            func_003C3A10(moby, 0xF, 0xA, 5);
                                        }
                                        func_L01_004450F0(moby, 0x12, -1);
                                    }
                                    if (func_0038CF38(((u8 *)moby + 0x10), ((u8 *)pvars + 0x220)) > 6.0f) {
                                        if (moby->b[0x43] != 7) {
                                            func_003C3A10(moby, 7, 0, 7);
                                        }
                                        func_L01_004450F0(moby, 0xF, -1);
                                        break;
                                    }
                                }
                            } else {
                                if (moby->b[0x60] & 2) {
                                    if (moby->b[0x43] != 6) {
                                        func_003C3A10(moby, 6, 0, 7);
                                    }
                                    func_L01_004450F0(moby, 0xE, -1);
                                    if ((func_0038CF38((u8 *)moby + 0x10, (u8 *)pvars + 0x220) <= 2.5f) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.43633232f)) {
                                        if (moby->b[0x43] != 0xF) {
                                            func_003C3A10(moby, 0xF, 0xA, 5);
                                        }
                                        func_L01_004450F0(moby, 0x12, -1);
                                        break;
                                    }
                                }
                            }
                            break;
                        case 24:                    /* switch 2 */
                            if ((func_L01_0044E1B8(moby, 27.0f) != 0) && (moby->b[0x42] == 0x12)) {
                                pvars->i[0x8E8/4] = 0;
                                if (moby->b[0x43] != 0) {
                                    func_003C3A10(moby, 0, 0, 7);
                                }
                                func_L01_004450F0(moby, 0x19, -1);
                                break;
                            }
                            break;
                        case 25:                    /* switch 2 */
                            func_L01_0045BD10(moby, func_0038D160(((G_0034A7A8 *)D_001A4BE0)->f[0x80/4] - moby->f[0x10/4], ((G_0034A7A8 *)D_001A4BE0)->f[0x84/4] - moby->f[0x14/4]));
                            break;
    }
    func_L06_0034FDA8_0034A7A8(moby);
}
/* localdecomp:end func_L06_0034A7A8 */

/* localdecomp:start func_L06_0034F670 */
extern s32 func_L06_0034F9B8(u8 *);
extern void func_L01_00404808(void *, void *);

extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L01_00445BE0(s32, s32);
extern void func_L06_0034FE60(u8 *);
extern void func_L06_0034FCC8(u8 *, s32);
extern s32 func_L01_00456500(void *, s32);
extern u8 D_001A4C60[];
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* The Ninjabot's checks before its state code: initializes it in state 0, keeps the weapon trail
   going, takes hits, handles death and infection, and registers it as an enemy that looks for a
   target. Returns 1 when the moby is finished with and the update should remove it. */
s32 func_L06_0034F670(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0 && func_L06_0034F9B8(moby) != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0x8E8) != 0) {
        func_L01_00404808(func_L06_0034A2B8, moby);
        func_L06_0034A538(moby);
    }
    if (pvars[0x3E] == 2) {
        goto die;
    }
    if (moby[0x20] == 2 || moby[0x20] == 0x1F || moby[0x20] == 0x20) {
        if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 1) != 0) {
            if (moby[0x21] != 0xFF && moby[0xBC] == 0 && pvars[0x5F] == 0) {
                func_L01_00445BE0(moby[0x21], 0);
                moby[0xBC] = 0;
            }
            func_L06_0034FE60(moby);
        }
    } else {
        f32 old_health = *(f32 *)(pvars + 0x30);
        if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
            *(s32 *)(pvars + 0x944) = -1;
            func_L06_0034FE60(moby);
        }
        if (*(f32 *)(pvars + 0x30) < old_health) {
            *(s32 *)(pvars + 0x8D8) = 1;
            func_L06_0034FE60(moby);
        }
    }
    if (pvars[0x5E] != 0) {
die:
        if (moby[0x21] != 0xFF && moby[0xBC] == 0) {
            func_L01_00445BE0(moby[0x21], 0);
            moby[0xBC] = 0;
        }
        func_L06_0034FCC8(moby, 0);
        return 1;
    }
    if (moby[0x95] == 2) {
        if (*(s32 *)(pvars + 0x95C) != -1 || *(s32 *)(pvars + 0x974) != -1) {
            s32 shape_id = *(s32 *)(pvars + 0x978);
            if (shape_id != -1 && moby[0x20] != 0x11 && moby[0x20] != 0x16 && func_L01_00456500(D_001A4C60, shape_id) != 0) {
                *(s32 *)(pvars + 0x974) = -1;
                *(s32 *)(pvars + 0x95C) = -1;
            }
        }
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        moby[0xBC] = 0;
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x8C0), *(f32 *)(pvars + 0x8C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x8C8), *(f32 *)(pvars + 0x8CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x8C0), *(f32 *)(pvars + 0x8C4), 0, 0, 0, 0, 1, *(s32 *)(pvars + 0x990) != 0, 10.0f, 1.0f, 0, *(s32 *)(pvars + 0x994) != 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x8C8), *(f32 *)(pvars + 0x8CC), 0, 0, 0, 0, 1, *(s32 *)(pvars + 0x990) != 0, 10.0f, 1.0f, 0, *(s32 *)(pvars + 0x994) != 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L06_0034F670 */

/* localdecomp:start func_L06_0034F9B8 */
/* func_L06_0034F9B8: from the NTSC-U draft of func_L06_0034ECC8, with PAL names, PAL (50 Hz) constants and PAL anim ids 3/5/8;
 * the store order (0x190 before 0x1A8, 0x194 after it; 0x180/0x184/0x188) and the u128 temp scope fix the scheduling and register choice */
typedef int u128_0034F9B8 __attribute__((mode(TI)));
extern s32 func_00382468(s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L06_0034A0E0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
/* Sets up a new Ninjabot: remembers its start position, fills in its hit reaction and movement
   settings, gives it 20 health if none is set, picks at random one of three values for +0x176
   (255 makes it blow up as soon as its health runs out), and chooses the starting state from the
   flags in its pvars. Returns 0. */
s32 func_L06_0034F9B8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    { u128_0034F9B8 t = *(u128_0034F9B8 *)(moby + 0x10);
      *(u128_0034F9B8 *)(pvars + 0x910) = t;
      pvars[0x170] = 41; }
    *(f32 *)(pvars + 0x190) = 0.5f;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x171] = 22;
    pvars[0x172] = 24;
    pvars[0x176] = 26;
    if (!func_00382468(3)) pvars[0x176] = 25;
    else if (!func_00382468(2)) pvars[0x176] = 255;
    if (pvars[0x176] == 25) {
        pvars[0x1D3] = 12; pvars[0x1D2] = 7;
        *(f32 *)(pvars + 0x17C) = 1.1f;
        *(f32 *)(pvars + 0x180) = 0.26000002f;
        *(f32 *)(pvars + 0x184) = 0.26000002f;
        *(f32 *)(pvars + 0x188) = 0.26000002f;
    }
    *(s32 *)(pvars + 0xAC) = *(s32 *)(pvars + 0x97C);
    pvars[0x1D7] = 1; pvars[0x1A9] = 1;
    *(f32 *)(pvars + 0x70) = 0.65f; *(f32 *)(pvars + 0x74) = 0.2f;
    *(f32 *)(pvars + 0x78) = 0.5f; *(f32 *)(pvars + 0x7C) = 1.5f;
    *(f32 *)(pvars + 0x80) = 1.5184364f; *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.0039200000f;
    func_L01_0045BD78(moby, 0.0072000003f, 0.16000001f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 20; pvars[0x5A] = 14;
    if (!*(s16 *)(pvars + 0x34)) { *(s16 *)(pvars + 0x34) = 20; *(f32 *)(pvars + 0x30) = 20.0f; }
    pvars[0x3E] = 1; pvars[0x39] = 0; pvars[0x3F] = 0; *(f32 *)(pvars + 0x40) = 1.0f;
    func_L06_0034A0E0(moby);
    *(s32 *)(pvars + 0x934) = -1;
    func_L01_004450F0(moby, 1, 0);
    if (moby[0x43]) func_003C3A10(moby, 0, 0, 0);
    if (*(s32 *)(pvars + 0x94C)) {
        func_L01_004450F0(moby, 31, -1);
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 3);
    }
    if (*(s32 *)(pvars + 0x954)) {
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 5);
        func_L01_004450F0(moby, 4, -1);
    }
    if (*(s32 *)(pvars + 0x950) != -1) {
        func_L01_004450F0(moby, 5, -1);
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 8);
    }
    if (*(s32 *)(pvars + 0x958)) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        func_L01_004450F0(moby, 37, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_0034F9B8 */

/* localdecomp:start func_L06_0034FCC8 */
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_004443E8(void *, s32, s32);
extern u8 D_001D66B0;
extern s32 D_L06_001DD29C;
__asm__(".extern D_L06_001DD29C, 4");

/* Kills the Ninjabot: unless its pvars say otherwise, plays two sounds and throws debris, then
   reports the moby as killed. Does nothing when skip is nonzero. */
void func_L06_0034FCC8(u8 *moby, s32 skip) {
    if (skip == 0) {
        u8 *pvars = *(u8 **)(moby + 0x68);
        if (pvars[0x60] == 0 && pvars[0x5E] == 0 && pvars[0x3E] != 2) {
            func_003A52A0(D_L06_001DD29C, 0, moby);
            func_003A52A0(9, 0, moby);
            func_L01_00451FE0(moby, 0x3FFF, &D_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
        func_L01_004443E8(moby, 0, 3);
    }
}
/* localdecomp:end func_L06_0034FCC8 */

/* localdecomp:start func_L06_0034FDA8 */
typedef struct {
    char pad0[0x10];
    char pos[0x31 - 0x10];
    u8 unk31;
    char pad32[0x68 - 0x32];
    char *vars;
    char pad6C[0x6F - 0x6C];
    u8 state;
    char pad70[0x96 - 0x70];
    u16 timer;
} Moby;

extern char D_L06_001E1700[];
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(Moby *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(Moby *);

/* End of the Ninjabot's frame: ticks two timers and the time-in-state counter, sets the scale of
   a joint layer and, when the moby is within 24 units of D_L06_001E1700 (probably the camera)
   and +0x31 is set, probes the ground under it. */
void func_L06_0034FDA8(Moby *m) {
    char *pvars = m->vars;

    func_0038CAD0(pvars + 2256);
    func_0038CB00(pvars + 2260);
    if (m->timer < 0xFFFF) {
        m->timer++;
    }
    func_L01_00451DF8(m, pvars + 576, 10, 1, 2.5f);
    if (m->unk31 != 0 && func_L01_0040E548(D_L06_001E1700, m->pos) < 576.0f) {
        func_L01_004472C0(m);
        m->state = 22;
    }
}
/* localdecomp:end func_L06_0034FDA8 */

/* localdecomp:start func_L06_0034FE60 */
extern u16 *D_L06_0021B860[];
extern u8 *D_L06_001DED9C;
__asm__(".extern D_L06_001DED9C, 16");
extern s32 D_L06_001DEDD8;

/* Walks the moby's group and sets the flag at pvar +0x8D8 on every member of the same class, and
   pvar +0x3D8 on members of class 0x1625, so that the group reacts to one member being hit. */
void func_L06_0034FE60(u8 *moby) {
    u16 *entry;
    u8 *member;
    u8 *member_pvars;
    if (moby[0x21] == 0xFF) return;
    entry = D_L06_0021B860[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L06_001DEDD8 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L06_0021B860[moby[0x21]])) {
        member = D_L06_001DED9C + ((*entry & 0x7FFF) << 8);
        if (member == 0) break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            member_pvars = *(u8 **)(member + 0x68);
            if (member_pvars != 0) *(s32 *)(member_pvars + 0x8D8) = 1;
        }
        if (*(s16 *)(member + 0xAA) == 0x1625) {
            member_pvars = *(u8 **)(member + 0x68);
            if (member_pvars != 0) *(s16 *)(member_pvars + 0x3D8) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L06_0034FE60 */
