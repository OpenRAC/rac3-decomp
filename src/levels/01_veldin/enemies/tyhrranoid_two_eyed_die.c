#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/01_veldin/enemies/tyhrranoid_two_eyed_die.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L01_00356588 */
void moby_killed(s32, s32, s32);
extern void moby_remove(s32 p);

/* Kills the Two-Eyed Tyhrranoid: removes its gun and reports the moby as killed. */
void tyhrranoid_two_eyed_die(struct Moby *moby) {
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;
    if (pvars->unk_360) {
        moby_remove((s32)pvars->unk_360);
        pvars->unk_360 = 0;
        pvars->unk_240 = 0;
    }
    moby_killed((s32)moby, 0, 3);
}
/* localdecomp:end func_L01_00356588 */

/* localdecomp:start func_L01_003565E0 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern void draw_callback2_add(void (*)(void), s32);
extern void tyhrranoid_gun_glow_draw(void);

/* End-of-update housekeeping for the Two-Eyed Tyhrranoid: ticks its timers and frame counter,
   scales a joint layer and queues the gun's glow to be drawn. */
void tyhrranoid_two_eyed_post_update(struct Moby *moby) {
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;

    timer_tick(&pvars->timer_2F0);
    timer_tick_short(&pvars->timer_2F4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 2, 1, 2.5f);
    if (pvars->unk_360 != 0) {
        draw_callback2_add(tyhrranoid_gun_glow_draw, (s32)pvars->unk_360);
    }
}
/* localdecomp:end func_L01_003565E0 */

/* localdecomp:start func_L01_00356668 */
extern u8 *moby_array_6668;
__asm__(".extern D_L01_001E001C_6668, 16");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *moby_groups[];

typedef struct {
    /* 0x00 */ u8 bsphere[0x68];
    /* 0x68 */ u8 *pvar;
} R;
/*
 * Alerts the Tyhrranoids in the moby's group: sets the alert flag in the pvars of those of its own
 * class or class 0x16E5 and of class 0x16BD.
 */
void tyhrranoid_group_alert(struct Moby *moby) {
    s16 *member;
    if (moby->group != 0xFF) {
        member = moby_groups[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[moby->group])) {
            R *other = (R *)(moby_array_6668 + ((*(u16 *)member & 0x7FFF) << 8));
            s16 other_class, own_class;
            if (other == 0) break;
            other_class = ((struct Moby *)other)->oclass;
            own_class = moby->oclass;
            if (other_class == own_class || other_class == 0x16E5) {
                ((struct TyhrranoidGroupAlertRecord *)other->pvar)->unk_2F8 = 1;
            } else if (other_class == 0x16BD) {
                ((struct TyhrranoidGroupAlertRecord *)other->pvar)->unk_2E8 = 1;
            }
            member++;
        }
    }
}
/* localdecomp:end func_L01_00356668 */

/* localdecomp:start func_L01_00356748 */
typedef struct {
    /* 0x00 */ u8 bsphere[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 group[0x89];
    /* 0xAA */ s16 oclass;
} R_6748;
extern u8 *moby_array_6748;
__asm__(".extern D_L01_001E001C_6748, 16");
extern s32 moby_group_total_6748;
/* Returns the first moby of the group that has class 0x16E4 (Two-Eyed Tyhrranoid) and is in
   state 0x18 (hidden), or 0 when there is none. */
R_6748 *find_hidden_two_eyed_tyhrranoid(s32 group) {
    s16 *member = moby_groups[group];
    if ((group & 0xFF) != 0xFF && group <= moby_group_total_6748 && member != 0) {
        do {
            R_6748 *other = (R_6748 *)(moby_array_6748 + ((*(u16 *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other->oclass == 0x16E4 && other->state == 0x18) return other;
            member++;
            if (!((group & 0xFF) != 0xFF && group <= moby_group_total_6748 && member != 0)) break;
        } while (member[-1] >= 0 || member == moby_groups[group]);
    }
    return 0;
}
/* localdecomp:end func_L01_00356748 */

/* localdecomp:start func_L01_00356818 */
typedef struct TwoEyedTyhrranoidVars {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ u8 unk_C0[0x38];
    /* 0x0F8 */ s32 ground_moby;
    /* 0x0FC */ s32 walker_count;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char p1[0x14];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char p2[4];
    /* 0x120 */ f32 walker_speed;
    /* 0x124 */ char p3[0x24];
    /* 0x148 */ s32 ground_material;
    /* 0x14C */ char p4[0x208];
    /* 0x354 */ s32 launched_from;
    /* 0x358 */ f32 scale_factor;
    /* 0x35C */ struct Moby *unk_35C;
    /* 0x360 */ struct Moby *gun;
} TwoEyedTyhrranoidVars;
extern f32 D_001DD5D0_sda; __asm__(".extern D_001DD5D0_sda, 4");
extern s32 D_001DD61C_sda; __asm__(".extern D_001DD61C_sda, 4");
extern f32 D_001DD5C0_sda; __asm__(".extern D_001DD5C0_sda, 4");
extern f32 D_001DD5C4_sda; __asm__(".extern D_001DD5C4_sda, 4");
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame; __asm__(".extern D_001DD5B4_sda, 4");
extern s32 D_001DD5B0_sda; __asm__(".extern D_001DD5B0_sda, 4");
extern void func_0040EB68(void *a, void *b);
extern void func_0044FD88(void *o, void *c, s32 a, s32 b);
extern void func_0040E3C0(f32 f, void *a, void *b);
extern void moby_set_state(void *o, s32 a, s32 b);
extern void func_00444CB8(void *o, s32 a, s32 b);

typedef struct {
    /* 0x000 */ u8 pad_00[0x354];
    /* 0x354 */ int unk_354;
} TyhrranoidTwoEyedForgetLauncherVarsView;


/* Starts a Two-Eyed Tyhrranoid jumping out from a position with the given yaw: shows it and its
   gun, sets its scale and launch velocity, records the moby it was launched from, and enters
   state 0x19. */
void tyhrranoid_two_eyed_launch(struct Moby *moby, vu0_v4 *position, f32 yaw, s32 launched_from) {
    vu0_v4 rotation;
    TwoEyedTyhrranoidVars *pvars;
    qzero(&rotation);
    pvars = moby->pvar;
    rotation.z = yaw;
    ((TyhrranoidLeapTransform *)moby)->unk_10 = *position;
    ((TyhrranoidLeapTransform *)moby)->rotation = rotation;
    func_0040EB68(moby->matrix, &rotation);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= ((TyhrranoidClassView *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((TyhrranoidClassView *)moby->pclass)->collision;
    pvars->scale_factor = D_001DD5D0_sda;
    moby->scale = ((TyhrranoidClassView *)moby->pclass)->unk_24 * pvars->scale_factor;
    if (pvars->gun) {
        func_0044FD88(moby, pvars->gun, 1, D_001DD61C_sda);
        pvars->gun->mode_flags &= 0xFFBE;
        pvars->gun->mode_flags |= ((TyhrranoidClassView *)pvars->gun->pclass)->unk_44 & 0x1000;
        pvars->gun->collision = ((TyhrranoidClassView *)pvars->gun->pclass)->collision;
        pvars->gun->scale = ((TyhrranoidClassView *)pvars->gun->pclass)->unk_24 * pvars->scale_factor;
    }
    pvars->launched_from = launched_from;
    func_0040E3C0(D_001DD5C0_sda, (char *)pvars + 0x110, moby->matrix);
    pvars->walker_speed = D_001DD5C0_sda;
    pvars->unk_118 = D_001DD5C4_sda;
    pvars->ground_material = -1;
    pvars->unk_100 = 0;
    pvars->ground_moby = 0;
    pvars->walker_count = 0;
    qzero(pvars->unk_C0);
    moby_set_state(moby, 0x19, 4);
    func_00444CB8(moby, D_001DD5B0_sda, (s32)tyhrranoid_two_eyed_jump_takeoff_frame);
}
/* localdecomp:end func_L01_00356818 */

/* localdecomp:start func_L01_00356990 */
/* Clears the launched-from moby in the moby's pvars. */
void tyhrranoid_two_eyed_forget_launcher(struct Moby *moby) {
    ((TyhrranoidTwoEyedForgetLauncherVarsView *)moby->pvar)->unk_354 = 0;
}
/* localdecomp:end func_L01_00356990 */

/* localdecomp:start func_L01_003569A0 */
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame; __asm__(".extern D_001DD5B4_sda, 4");
extern s32 D_001DD5B0_sda; __asm__(".extern D_001DD5B0_sda, 4");
extern f32 D_001DD5D8_sda; __asm__(".extern D_001DD5D8_sda, 4");
extern f32 D_001DD5C8_sda; __asm__(".extern D_001DD5C8_sda, 4");
extern f32 D_001DD5CC_sda; __asm__(".extern D_001DD5CC_sda, 4");

/* Starts a Two-Eyed Tyhrranoid's drop-in from a position with the given yaw: like
   `tyhrranoid_two_eyed_launch` but with its own scale and speed constants and no launching moby. */
void tyhrranoid_two_eyed_drop_in(struct Moby *moby, vu0_v4 *position, f32 yaw) {
    vu0_v4 rotation;
    TwoEyedTyhrranoidVars *pvars;
    qzero(&rotation);
    pvars = moby->pvar;
    rotation.z = yaw;
    ((TyhrranoidLeapTransform *)moby)->unk_10 = *position;
    ((TyhrranoidLeapTransform *)moby)->rotation = rotation;
    func_0040EB68(moby->matrix, &rotation);
    moby->mode_flags = (moby->mode_flags & 0xFFBE);
    moby->mode_flags |= ((TyhrranoidClassView *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((TyhrranoidClassView *)moby->pclass)->collision;
    pvars->scale_factor = D_001DD5D8_sda;
    moby->scale = ((TyhrranoidClassView *)moby->pclass)->unk_24 * pvars->scale_factor;
    pvars->launched_from = 0;
    func_0040E3C0(D_001DD5C8_sda, (char *)pvars + 0x110, moby->matrix);
    pvars->unk_100 = 0;
    pvars->ground_moby = 0;
    pvars->walker_count = 0;
    pvars->ground_material = -1;
    pvars->unk_118 = D_001DD5CC_sda;
    qzero(pvars->unk_C0);
    moby_set_state(moby, 0x19, 4);
    func_00444CB8(moby, D_001DD5B0_sda, (s32)tyhrranoid_two_eyed_jump_takeoff_frame);
}
/* localdecomp:end func_L01_003569A0 */

/* localdecomp:start func_L01_00356A98 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 position_2EC;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} SrcData;
typedef struct {
    /* 0x000 */ s32 id;
    /* 0x004 */ u8 pad4[0x74];
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ u8 pad7c[0x118 - 0x7c];
    /* 0x118 */ s32 linked_index;
} TyhrranoidTwoEyedDieInner;
extern struct { u8 pad0[8]; struct { u8 pad0[0x68]; TyhrranoidTwoEyedDieInner *i68; } *w8; } *moby_pool_link(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
/* Copies the spawn settings held in the spawner moby's pvars into the Tyhrranoid's:
   target-search values, path and shape group indices and the linked moby, then blends to
   animation 5. */
void tyhrranoid_two_eyed_copy_spawn_settings(struct Moby *moby, struct Moby *spawner) {
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;
    TyhrranoidTwoEyedDieInner *link_vars = moby_pool_link(moby)->w8->i68;
    SrcData *settings = spawner->pvar;
    pvars->zone_2E0 = settings->unk_00;
    if (settings->unk_04 > 0.0f) pvars->position_2E4 = settings->unk_04;
    pvars->zone_2E8 = settings->unk_08;
    if (settings->position_2EC > 0.0f) pvars->position_2EC = settings->position_2EC;
    pvars->path_index = settings->unk_10;
    pvars->area_index = settings->unk_18;
    if (link_vars->id == 0x1ab4) pvars->linked_index = link_vars->linked_index;
    else pvars->linked_index = -1;
    pvars->unk_350 = link_vars->unk_78;
    if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 0);
}
/* localdecomp:end func_L01_00356A98 */

/* localdecomp:start func_L01_00356B70 */
/* Returns the constant 0.45. */
f32 tyhrranoid_two_eyed_class_value_get(void) {
    return 0.45f;
}
/* localdecomp:end func_L01_00356B70 */
