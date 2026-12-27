#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_die.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L04_00362568 */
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
extern void moby_killed(struct Moby *, s32, s32);
/* Handles a Tyhrranoid's death: counts kills toward skill points by level, killer class or
   weapon, removes its gun and credits the kill. */
void tyhrranoid_three_eyed_die(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    if (pvars == 0) {
        return;
    }
    if (level_current_holostar == 4 && pvars->damage.attacker != 0 && (((struct Moby *)pvars->damage.attacker)->oclass == 0x185E || ((struct Moby *)pvars->damage.attacker)->oclass == 0x11C1)) {
        skill_point_6_kill_count_marcadia_00362568 = skill_point_6_kill_count_marcadia + 1;
        if (skill_point_6_kill_count_marcadia_00362568 >= 0x19) {
            skill_point_award(6);
        }
    } else if (level_current_holostar == 0xC && pvars->damage.attacker != 0 && pvars->damage.weapon == 9) {
        skill_point_15_kill_count_00362568 = skill_point_15_kill_count + 1;
        if (skill_point_15_kill_count_00362568 >= 0x14) {
            skill_point_award(0xF);
        }
    } else if (level_current_holostar == 0x12 && pvars->damage.attacker != 0 && (((struct Moby *)pvars->damage.attacker)->oclass == 0x185E || ((struct Moby *)pvars->damage.attacker)->oclass == 0x11C1)) {
        skill_point_21_kill_count_00362568 = skill_point_21_kill_count + 1;
        if (skill_point_21_kill_count_00362568 >= 0x14) {
            skill_point_award(0x15);
        }
    }
    if (pvars->gun != 0) {
        moby_remove((s32)pvars->gun);
        pvars->gun = 0;
        pvars->unk_240 = 0;
    }
    if (pvars->unk_4F8 != 0 && pvars->damage.weapon == 0x6F) {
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
void tyhrranoid_three_eyed_end_frame(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    TyhrranoidAttachedPart **part = (TyhrranoidAttachedPart **)&pvars->unk_4A8[8];
    s32 i;
    timer_tick(&pvars->timer_2F0);
    timer_tick_short(&pvars->timer_2F4);
    for (i = 7; i >= 0; i--) {
        if (*part != 0) {
            (*part)->unk_98 = 0;
            moby_update_bounds(*part);
        }
        part++;
    }
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->unk_260, 2, 1, 2.5f);
    joint_layer_drive(moby, &pvars->layer, 1, 0.0432f, 0.43200004f);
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
void tyhrranoid_l04_group_alert(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;
    s16 member_class;
    if (moby->group == 0xFF)
        return;
    alert_group_e81e0(moby->group, 0);
    entry = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_group_table[moby->group])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        member_class = member->oclass;
        if (member_class == moby->oclass)
            ((struct TyhrranoidL04GroupAlertVars *)member->pvar)->unk_2F8 = 1;
        else if (member_class == 0x16BD)
            ((struct TyhrranoidL04GroupAlertVars *)member->pvar)->unk_2E8 = 1;
        else if (member_class == 0x1B39)
            ((struct TyhrranoidL04GroupAlertVars *)member->pvar)->unk_3E4 = 1;
        entry++;
    }
}
/* localdecomp:end func_L04_003627C8 */

/* localdecomp:start func_L04_003628D8 */
extern s32 moby_group_last_index_003628D8;
__asm__(".extern D_L04_001DFDD8_003628D8, 16");

/* Returns the first Three-Eyed Tyhrranoid of group n that is in state 0x1A (waiting, hidden), or
   0. */
struct Moby *tyhrranoid_group_find_waiting(s32 group) {
    u16 *entry;
    struct Moby *member;
    entry = moby_group_table[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (moby_group_last_index_003628D8 < group) break;
        if (entry == 0) break;
        if ((s16)entry[-1] < 0 && entry != moby_group_table[group]) break;
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (member->oclass == 0x16E5 && member->state == 0x1A)
            return member;
        entry++;
    }
    return 0;
}
/* localdecomp:end func_L04_003628D8 */

/* localdecomp:start func_L04_003629A8 */
typedef struct TyhrranoidDeployVars {
    /* 0x000 */ char unk_00[0xC0];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ char p1[0x28];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char p2[0x14];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char p3[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ char p4[0x24];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ char p5[0x1B0];
    /* 0x2FC */ struct Moby *part;
    /* 0x300 */ char p6[0x78];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 unk_37C;
} TyhrranoidDeployVars;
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
void tyhrranoid_three_eyed_deploy(struct Moby *moby, vu0_v4 *position, s32 a2, f32 yaw) {
    vu0_v4 angles;
    TyhrranoidDeployVars *pvars;
    s32 fade;
    qzero(&angles);
    pvars = moby->pvar;
    angles.z = yaw;
    ((TyhrranoidDeployTransform *)moby)->unk_10 = *position;
    ((TyhrranoidDeployTransform *)moby)->angles = angles;
    mat3_from_euler_vu0(moby->matrix, &angles);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= ((TyhrranoidDeployClass *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((TyhrranoidDeployClass *)moby->pclass)->collision;
    pvars->unk_37C = D_L04_001DD750_003629A8;
    moby->scale = ((TyhrranoidDeployClass *)moby->pclass)->unk_24 * pvars->unk_37C;
    if (pvars->part) {
        moby_attach_to_joint(moby, pvars->part, 0, 0);
        pvars->part->mode_flags &= 0xFFBE;
        pvars->part->mode_flags |= ((TyhrranoidDeployClass *)pvars->part->pclass)->unk_44 & 0x1000;
        pvars->part->collision = ((TyhrranoidDeployClass *)pvars->part->pclass)->collision;
        pvars->part->scale = ((TyhrranoidDeployClass *)pvars->part->pclass)->unk_24 * pvars->unk_37C;
    }
    pvars->unk_378 = a2;
    vec_scale((char *)pvars + 0x110, moby->matrix, tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f);
    pvars->unk_148 = -1;
    pvars->unk_100 = 0;
    pvars->unk_120 = tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f;
    pvars->unk_118 = tyhrranoid_three_eyed_leap_rise_speed * 0.020000001f;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    qzero((char *)pvars + 0xC0);
    fade = (s32)(tyhrranoid_three_eyed_air_fade_in_rate * 0.020000001f * 127.0f);
    moby->mode_flags |= 0x2800;
    moby->opacity = fade;
    if (pvars->part) {
        pvars->part->opacity = fade;
        pvars->part->mode_flags |= 0x2800;
    }
    moby_set_state(moby, 0x1B, 8);
    moby_anim_cut(moby, tyhrranoid_three_eyed_leap_sequence, (s32)tyhrranoid_three_eyed_leap_takeoff_frame);
}
/* localdecomp:end func_L04_003629A8 */

/* localdecomp:start func_L04_00362B88 */
/* Clears the word at pvar +0x378, which tyhrranoid_three_eyed_deploy sets from its third
   argument. */
void tyhrranoid_three_eyed_clear_deploy_value(struct Moby *moby) {
    ((struct TyhrranoidL04GroupAlertVars *)moby->pvar)->unk_378 = 0;
}
/* localdecomp:end func_L04_00362B88 */

/* localdecomp:start func_L04_00362B98 */
extern u8 *moby_pool_link(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 *unk_08;
} TyhrranoidThreeEyedDieLink;

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 unk_78;
} TyhrranoidThreeEyedDieLinkPvars;



/* Copies the Tyhrranoid's settings from the source moby's pvars (model byte, targets, timing and
   switch indices), and a flag from its pool link, then resets the animation. */
void tyhrranoid_three_eyed_copy_settings(struct Moby *moby, struct Moby *source) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    TyhrranoidThreeEyedDieLink *link = moby_pool_link(moby, source);
    struct Moby *source_pvars = source->pvar;
    TyhrranoidThreeEyedDieLinkPvars *link_pvars = ((struct Moby *)link->unk_08)->pvar;
    f32 f;
    pvars->unk_25D = *(u8 *)&source_pvars->bsphere_class;
    pvars->unk_2E0 = *(s32 *)&source_pvars->bsphere.x;
    f = source_pvars->bsphere.y;
    if (f > 0.0f) {
        pvars->unk_2E4 = f;
    }
    pvars->unk_2E8 = *(s32 *)&source_pvars->bsphere.z;
    f = source_pvars->bsphere.w;
    if (f > 0.0f) {
        pvars->unk_2EC = f;
    }
    pvars->unk_300 = *(s32 *)&source_pvars->position.y;
    pvars->unk_304 = *(s32 *)&source_pvars->state;
    pvars->area_index_38C = (s32)source_pvars->pvar;
    pvars->unk_308 = (s32)source_pvars->pclass;
    pvars->unk_30C = *(s32 *)&source_pvars->position.x;
    pvars->blocker_index = (s32)source_pvars->next;
    pvars->group = *(s32 *)&source_pvars->scale;
    pvars->unk_318 = *(s32 *)&source_pvars->position.w;
    pvars->zone = *(s32 *)&source_pvars->position.z;
    pvars->unk_4D0 = *(s32 *)&source_pvars->height_max;
    pvars->area_index_4D4 = source_pvars->glow_color;
    pvars->unk_500 = *(s32 *)&source_pvars->bsphere_class.z;
    pvars->unk_374 = link_pvars->unk_78;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L04_00362B98 */
