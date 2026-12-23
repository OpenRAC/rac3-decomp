#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_die.h"
#include "vu0.h"

typedef struct { u8 pad0[0x98]; s32 f98; } TyhrranoidAttachedPart;

/* localdecomp:start func_L04_00362568 */
typedef struct {
    u8 pad0[0x47];
    u8 b47;
    u8 *p48;
} TyhrranoidKillVars;
extern s32 level_current_holostar;
__asm__(".extern D_001D545C_sda, 4");
extern s32 skill_point_6_kill_count_marcadia_00362568;
__asm__(".extern D_L04_001D67AC_00362568, 4");
extern s32 skill_point_6_kill_count_marcadia;
__asm__(".extern D_L04_001D67AC, 16");
extern s32 skill_point_15_kill_count_00362568;
__asm__(".extern D_L04_001D67B4_00362568, 4");
extern s32 skill_point_15_kill_count;
__asm__(".extern D_L04_001D67B4, 16");
extern s32 skill_point_21_kill_count_00362568;
__asm__(".extern D_L04_001D67C0_00362568, 4");
extern s32 skill_point_21_kill_count;
__asm__(".extern D_L04_001D67C0, 16");
extern s32 skill_point_13_kill_count_marcadia;
__asm__(".extern D_L04_001DD6C8, 4");
extern void skill_point_award(s32);
extern void moby_remove(s32);
extern void moby_killed(u8 *, s32, s32);
/* Handles a Tyhrranoid's death: counts kills toward skill points by level, killer class or
   weapon, removes its gun and credits the kill. */
void tyhrranoid_three_eyed_die(u8 *moby) {
    TyhrranoidKillVars *pvars = *(TyhrranoidKillVars **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    if (level_current_holostar == 4 && pvars->p48 != 0 && (*(s16 *)(pvars->p48 + 0xAA) == 0x185E || *(s16 *)(pvars->p48 + 0xAA) == 0x11C1)) {
        skill_point_6_kill_count_marcadia_00362568 = skill_point_6_kill_count_marcadia + 1;
        if (skill_point_6_kill_count_marcadia_00362568 >= 0x19) {
            skill_point_award(6);
        }
    } else if (level_current_holostar == 0xC && pvars->p48 != 0 && pvars->b47 == 9) {
        skill_point_15_kill_count_00362568 = skill_point_15_kill_count + 1;
        if (skill_point_15_kill_count_00362568 >= 0x14) {
            skill_point_award(0xF);
        }
    } else if (level_current_holostar == 0x12 && pvars->p48 != 0 && (*(s16 *)(pvars->p48 + 0xAA) == 0x185E || *(s16 *)(pvars->p48 + 0xAA) == 0x11C1)) {
        skill_point_21_kill_count_00362568 = skill_point_21_kill_count + 1;
        if (skill_point_21_kill_count_00362568 >= 0x14) {
            skill_point_award(0x15);
        }
    }
    if (*(s32 *)((u8 *)pvars + 0x2FC) != 0) {
        moby_remove(*(s32 *)((u8 *)pvars + 0x2FC));
        *(s32 *)((u8 *)pvars + 0x2FC) = 0;
        *(s32 *)((u8 *)pvars + 0x240) = 0;
    }
    if (*(s32 *)((u8 *)pvars + 0x4F8) != 0 && pvars->b47 == 0x6F) {
        skill_point_13_kill_count_marcadia++;
        if (skill_point_13_kill_count_marcadia >= 10) {
            skill_point_award(0xD);
        }
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L04_00362568 */

/* localdecomp:start func_L04_003626F0 */
extern void timer_tick(void *p);
extern void timer_tick_short(void *p);
extern void moby_update_bounds(void *p);
extern void joint_layer_target_scale_by_flag(void *a, void *b, s32 c, s32 d, f32 e);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);

/* Per-frame upkeep after the state table runs: ticks two timers, turns off collision on the
   eight attached mobys, advances the state timer and drives two joint layers. */
void tyhrranoid_three_eyed_end_frame(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    TyhrranoidAttachedPart **part = (TyhrranoidAttachedPart **)(pvars + 0x4B0);
    s32 i;
    timer_tick(pvars + 0x2F0);
    timer_tick_short(pvars + 0x2F4);
    for (i = 7; i >= 0; i--) {
        if (*part != 0) {
            (*part)->f98 = 0;
            moby_update_bounds(*part);
        }
        part++;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x260, 2, 1, 2.5f);
    joint_layer_drive(moby, pvars + 0x390, 1, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L04_003626F0 */

/* localdecomp:start func_L04_003627C8 */
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;
extern void alert_group_e81e0(s32 a, s32 b);

/* Alerts the Tyhrranoid's group: raises the group alert and sets the alerted flag in the pvars
   of the group's mobys of its class, class 0x16BD and class 0x1B39. */
void tyhrranoid_l04_group_alert(u8 *moby) {
    u16 *entry;
    u8 *member;
    s16 member_class;
    if (moby[0x21] == 0xFF)
        return;
    alert_group_e81e0(moby[0x21], 0);
    entry = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_group_table[moby[0x21]])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        member_class = *(s16 *)(member + 0xAA);
        if (member_class == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2F8) = 1;
        else if (member_class == 0x16BD)
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2E8) = 1;
        else if (member_class == 0x1B39)
            *(s32 *)(*(u8 **)(member + 0x68) + 0x3E4) = 1;
        entry++;
    }
}
/* localdecomp:end func_L04_003627C8 */

/* localdecomp:start func_L04_003628D8 */
extern s32 moby_group_last_index_003628D8;
__asm__(".extern D_L04_001DFDD8_003628D8, 16");

/* Returns the first Three-Eyed Tyhrranoid of group n that is in state 0x1A (waiting, hidden), or
   0. */
u8 *tyhrranoid_group_find_waiting(s32 group) {
    u16 *entry;
    u8 *member;
    entry = moby_group_table[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (moby_group_last_index_003628D8 < group) break;
        if (entry == 0) break;
        if ((s16)entry[-1] < 0 && entry != moby_group_table[group]) break;
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == 0x16E5 && member[0x20] == 0x1A)
            return member;
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L04_003628D8 */

/* localdecomp:start func_L04_003629A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_003629A8;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } TyhrranoidDeployClass;
typedef struct TyhrranoidDeployMoby { char p0[0x20]; u8 f20; char p21[2]; u8 f23; TyhrranoidDeployClass *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct TyhrranoidDeployVars *f68; char p6c[0x2c]; s32 f98; } TyhrranoidDeployMoby;
typedef struct { char p0[0x10]; W4_003629A8 f10; char p1[0xa0]; W4_003629A8 fC0; char p2[0x20]; W4_003629A8 fF0; } TyhrranoidDeployTransform;
typedef struct TyhrranoidDeployVars { char p0[0xC0]; W4_003629A8 fC0; char p1[0x28]; s32 f0F8; s32 f0FC; s32 f100; char p2[0x14]; f32 f118; char p3[4]; f32 f120; char p4[0x24]; s32 f148; char p5[0x1B0]; TyhrranoidDeployMoby *f2FC; char p6[0x78]; s32 f378; f32 f37C; } TyhrranoidDeployVars;
__asm__(".extern D_L04_001DD750_003629A8, 4");
__asm__(".extern D_L04_001DD748_003629A8, 4");
__asm__(".extern D_L04_001DD74C_003629A8, 4");
__asm__(".extern D_L04_001DD760_003629A8, 4");
__asm__(".extern D_L04_001DD73C_003629A8, 4");
__asm__(".extern D_L04_001DD738_003629A8, 4");
extern f32 D_L04_001DD750_003629A8;
extern f32 tyhrranoid_three_eyed_leap_forward_speed;
extern f32 tyhrranoid_three_eyed_leap_rise_speed;
extern f32 tyhrranoid_three_eyed_air_fade_in_rate;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame;
extern s32 tyhrranoid_three_eyed_leap_sequence;
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);

/* Brings a waiting Tyhrranoid into play at a position with a yaw: restores its collision, scale
   and gun, gives it a forward launch velocity and fade, and puts it in state 0x1B. */
void tyhrranoid_three_eyed_deploy(TyhrranoidDeployMoby *moby, W4_003629A8 *position, s32 a2, f32 yaw) {
    W4_003629A8 angles;
    TyhrranoidDeployVars *pvars;
    s32 fade;
    qzero(&angles);
    pvars = moby->f68;
    angles.z = yaw;
    ((TyhrranoidDeployTransform *)moby)->f10 = *position;
    ((TyhrranoidDeployTransform *)moby)->fF0 = angles;
    mat3_from_euler_vu0((char *)moby + 0xC0, &angles);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f37C = D_L04_001DD750_003629A8;
    moby->f2c = moby->f24->f24 * pvars->f37C;
    if (pvars->f2FC) {
        moby_attach_to_joint(moby, pvars->f2FC, 0, 0);
        pvars->f2FC->f34 &= 0xFFBE;
        pvars->f2FC->f34 |= pvars->f2FC->f24->f44 & 0x1000;
        pvars->f2FC->f98 = pvars->f2FC->f24->f10;
        pvars->f2FC->f2c = pvars->f2FC->f24->f24 * pvars->f37C;
    }
    pvars->f378 = a2;
    vec_scale((char *)pvars + 0x110, (char *)moby + 0xC0, tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f);
    pvars->f148 = -1;
    pvars->f100 = 0;
    pvars->f120 = tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f;
    pvars->f118 = tyhrranoid_three_eyed_leap_rise_speed * 0.020000001f;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    fade = (s32)(tyhrranoid_three_eyed_air_fade_in_rate * 0.020000001f * 127.0f);
    moby->f34 |= 0x2800;
    moby->f23 = fade;
    if (pvars->f2FC) {
        pvars->f2FC->f23 = fade;
        pvars->f2FC->f34 |= 0x2800;
    }
    moby_set_state(moby, 0x1B, 8);
    moby_anim_cut(moby, tyhrranoid_three_eyed_leap_sequence, (s32)tyhrranoid_three_eyed_leap_takeoff_frame);
}
/* localdecomp:end func_L04_003629A8 */

/* localdecomp:start func_L04_00362B88 */
/* Clears the word at pvar +0x378, which tyhrranoid_three_eyed_deploy sets from its third
   argument. */
void tyhrranoid_three_eyed_clear_deploy_value(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x378) = 0;
}
/* localdecomp:end func_L04_00362B88 */

/* localdecomp:start func_L04_00362B98 */
extern u8 *moby_pool_link(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Copies the Tyhrranoid's settings from the source moby's pvars (model byte, targets, timing and
   switch indices), and a flag from its pool link, then resets the animation. */
void tyhrranoid_three_eyed_copy_settings(u8 *moby, u8 *source) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *link = moby_pool_link(moby, source);
    u8 *source_pvars = *(u8 **)(source + 0x68);
    u8 *link_pvars = *(u8 **)(*(u8 **)(link + 8) + 0x68);
    f32 f;
    pvars[0x25D] = source_pvars[0x80];
    *(s32 *)(pvars + 0x2E0) = *(s32 *)(source_pvars + 0x0);
    f = *(f32 *)(source_pvars + 0x4);
    if (f > 0.0f) {
        *(f32 *)(pvars + 0x2E4) = f;
    }
    *(s32 *)(pvars + 0x2E8) = *(s32 *)(source_pvars + 0x8);
    f = *(f32 *)(source_pvars + 0xC);
    if (f > 0.0f) {
        *(f32 *)(pvars + 0x2EC) = f;
    }
    *(s32 *)(pvars + 0x300) = *(s32 *)(source_pvars + 0x14);
    *(s32 *)(pvars + 0x304) = *(s32 *)(source_pvars + 0x20);
    *(s32 *)(pvars + 0x38C) = *(s32 *)(source_pvars + 0x68);
    *(s32 *)(pvars + 0x308) = *(s32 *)(source_pvars + 0x24);
    *(s32 *)(pvars + 0x30C) = *(s32 *)(source_pvars + 0x10);
    *(s32 *)(pvars + 0x310) = *(s32 *)(source_pvars + 0x28);
    *(s32 *)(pvars + 0x314) = *(s32 *)(source_pvars + 0x2C);
    *(s32 *)(pvars + 0x318) = *(s32 *)(source_pvars + 0x1C);
    *(s32 *)(pvars + 0x31C) = *(s32 *)(source_pvars + 0x18);
    *(s32 *)(pvars + 0x4D0) = *(s32 *)(source_pvars + 0x74);
    *(s32 *)(pvars + 0x4D4) = *(s32 *)(source_pvars + 0x78);
    *(s32 *)(pvars + 0x500) = *(s32 *)(source_pvars + 0x88);
    *(s32 *)(pvars + 0x374) = *(s32 *)(link_pvars + 0x78);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L04_00362B98 */
