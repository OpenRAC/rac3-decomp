#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/rig_update_lean_and_jets.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef int s128_3AC638 __attribute__((mode(TI)));
typedef struct { u8 pad[3184]; int a[4]; int b[4]; int c[4]; int d[4]; int e[4]; int f[4]; int g[4]; } RigGroupTables;
typedef struct {
    int shape_group;
    f32 distance;
    f32 tilt_degrees;
    int stick_lock;
} CameraZoneVars;

/* localdecomp:start func_L01_003AC8C0 */
typedef struct { s32 joint; f32 length; s32 w8; u8 pC[4]; vu0_v4 pos; } RigJet;
typedef struct { u8 p0[0x48]; s32 n; RigJet *ents; s32 lean_joint; f32 lean_gain; f32 lean_min; f32 lean_max; f32 lean_offset; } RigLeanJetSettings;
extern f32 rider_carrier_max_speed;
__asm__(".extern D_L01_001DE3C8, 4");
extern u8 camera_transform[];
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 particle_spawn_jet(s32, void *, void *, s32, s32);

/* Leans the joint in the rig settings according to how far the moby moved forward since
   prev_position (scaled by 60), clamped to the settings' range. While the body is within its
   draw distance, it also spawns jet puffs at the listed joints. */
void rig_update_lean_and_jets(u8 *moby, u8 *vars, void *prev_position) {
    RigLeanJetSettings *settings;
    RigJet *jet;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 jet_position[4] __attribute__((aligned(16)));
    f32 jet_direction[4] __attribute__((aligned(16)));
    f32 joint_matrix[4] __attribute__((aligned(16)));
    u8 pad[0x30];
    f32 lean;
    s32 i;
    s32 last_joint;
    s32 draw_distance;

    settings = *(RigLeanJetSettings **)(vars + 0x68);
    if (settings->lean_joint >= 0) {
        vec_sub_ba(velocity, moby + 0x10, prev_position);
        vec_scale(velocity, velocity, 60.0f);
        lean = vec3_dot(velocity, moby + 0xC0) * (1.0f / rider_carrier_max_speed) * settings->lean_gain;
        if (settings->lean_max < lean) {
            lean = settings->lean_max;
        } else if (lean < settings->lean_min) {
            lean = settings->lean_min;
        }
        lean = angle_add(lean, settings->lean_offset);
        lean = angle_sub(lean, *(f32 *)(moby + 0xF4) * 1.25f);
        qzero(vars + 0xC00);
        *(f32 *)(vars + 0xC04) = lean;
        joint_layer_drive(*(void **)(vars + 0x64), vars + 0xBA0, settings->lean_joint, 0.0432f, 0.43200004f);
    }
    lean = vec_distance_squared(camera_transform, *(u8 **)(vars + 0x64) + 0x10);
    draw_distance = *(s16 *)(*(u8 **)(vars + 0x64) + 0x32);
    if ((f32)(draw_distance * draw_distance) < lean) {
        return;
    }
    if (settings->ents != 0 && settings->n != 0) {
        jet = settings->ents;
        last_joint = -1;
        for (i = 0; i < settings->n; i++) {
            if (jet->joint != last_joint) {
                moby_joint_matrix(*(void **)(vars + 0x64), jet->joint, joint_matrix);
                last_joint = jet->joint;
            }
            vec4_transform(jet_position, &jet->pos, joint_matrix);
            vec_scale(jet_direction, joint_matrix, jet->length);
            particle_spawn_jet(0, jet_position, jet_direction, jet->w8, 1);
            jet++;
        }
    }
}
/* localdecomp:end func_L01_003AC8C0 */

/* localdecomp:start func_L01_003ACAD0 */
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    void (*f8)(void *);
    void (*fC)(void *);
    void (*f10)(void *);
} RigClassInterface;
typedef struct {
    u8 p0[0x50];
    s32 w50;
    u8 p54[0xC90 - 0x54];
    s32 ids[31];
    s32 cur;
    u8 pD10[0xD20 - 0xD10];
    s32 wD20;
} RigSetupVars;
extern void rider_carrier_release_rider(void *, void *, s32);
extern RigClassInterface *class_vtable_get_kind0(s32, s32);
extern void moby_remove(u8 *);
extern void rig_setup_member(int, int, char *);
extern s32 rig_request_group_item_003ACAD0(s32, void *);
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 4");

/* Sets the rig up through the class 0x19E1 interface and the classes of the moby's four member
   groups; with apply set, it then runs one of two closing calls, depending on whether the rig is
   destroyed. Removes the moby if its pvar word at +0x50 is zero. */
void rig_setup(void *moby, s32 apply) {
    RigSetupVars *vars = *(RigSetupVars **)((u8 *)moby + 0x68);
    RigClassInterface *iface;
    s32 i;
    s16 *member;
    u8 *member_moby;

    rider_carrier_release_rider(moby, vars, 0);
    if (vars->w50 != 0) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        iface->f0(moby);
        for (i = 0; i < 4; i++) {
            if (vars->ids[i] != -1) {
                member = moby_groups[vars->ids[i]];
                while ((vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[vars->ids[i]])) {
                    member_moby = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                    if (member_moby == 0) break;
                    rig_setup_member((s32)moby, (s32)vars, (char *)member_moby);
                    member++;
                }
                vars->cur = i;
                while ((member_moby = (u8 *)rig_request_group_item_003ACAD0((s32)moby, vars)) != 0) {
                    iface->f10(member_moby);
                }
            }
        }
        if (apply) {
            if (vars->wD20) {
                iface->f4(moby);
            } else {
                iface->fC(moby);
            }
        }
    } else {
        moby_remove((u8 *)moby);
    }
}
/* localdecomp:end func_L01_003ACAD0 */

/* localdecomp:start func_L01_003ACCD8 */
extern void rig_setup(void *a, s32 b);
extern void moby_killed(void *, s32, s32);

/* Marks the rig destroyed, reports the kill to moby_killed, calls the handler stored at
   vars+0xC48 with the body moby and runs the rig setup again. */
void rig_destroy(void *moby, u8 *vars) {
    *(s32 *)(vars + 0xD20) = 1;
    moby_killed(moby, 0, 3);
    (*(void (**)(void *))(*(u8 **)(vars + 0xC48) + 4))(*(void **)(vars + 0x64));
    rig_setup(moby, 1);
}
/* localdecomp:end func_L01_003ACCD8 */

/* localdecomp:start func_L01_003ACD38 */
extern void rig_destroy(void *a, u8 *m);

extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u8 *moby_damage_record(void *);
extern s32 moby_reaction_vars(void *);
extern s32 func_L01_00452FB0(void *, s32, s32, s32, s32);
extern void moby_set_substate(void *, s32);
extern s32 moby_target_info(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Per-frame damage and targeting for the rig's body moby: handles hits and infection, keeps it
   in the enemy roster, looks for a target every 8 frames and copies the aim point when it has
   one. Returns 1 when the rig is destroyed or the body cannot go on, else 0. */
s32 rig_update_body(u8 *moby, u8 *vars) {
    u8 *damage_record;
    s32 reaction;
    s32 frame;

    if (*(void **)(vars + 0x64) == 0) {
        return moby[0x20] != 1;
    }
    damage_record = moby_damage_record(*(void **)(vars + 0x64));
    if (damage_record == 0) {
        return 1;
    }
    if (damage_record[0xE] == 2) {
        rig_destroy(moby, vars);
        return 1;
    }
    if (damage_record[0x2E] != 0) {
        rig_destroy(moby, vars);
        return 1;
    }
    reaction = func_L01_00452FB0(*(void **)(vars + 0x64), (void *)moby_reaction_vars(*(void **)(vars + 0x64)), 0, 0, 0);
    if (reaction != 0) {
        if ((u32)(reaction - 4) < 2) {
            rig_destroy(moby, vars);
            return 1;
        }
        if ((u32)(reaction - 2) < 2) {
            moby_set_substate(moby, 3);
        }
    }
    enemy_infection_update(*(void **)(vars + 0x64), damage_record, moby_target_info(moby));
    if ((((*(unsigned long *)(*(u8 **)(vars + 0x64) + 0x30)) & 0x104100000000UL) != 0x4100000000UL || *(s32 *)(*(u8 **)(vars + 0x64) + 0x98) != 0) && *(f32 *)damage_record > 0.0f) {
        if (damage_record[0x2F] != 0) {
            enemy_roster_add(*(void **)(vars + 0x64), 5);
        } else {
            enemy_roster_add(*(void **)(vars + 0x64), 3);
        }
    }
    frame = frame_counter;
    if ((*(s16 *)(moby + 0xB2) + 8) % 8 == frame % 8) {
        if (damage_record[0x2F] != 0) {
            enemy_find_target(moby, *(s32 *)(vars + 0xC30), *(f32 *)(vars + 0xC34), 0, 0, 0, 0, 3, 0, *(f32 *)(vars + 0xC34) * 0.8f, 2.0f, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(vars + 0xC30), *(f32 *)(vars + 0xC34), 0, 0, 0, 1, 1, 0, *(f32 *)(vars + 0xC34) * 0.8f, 2.0f, 0, 0);
        }
    }
    if (*(s16 *)(vars + 0x44) == 1) {
        *(u128_t *)(vars + 0x70) = *(u128_t *)(vars + 0x30);
    }
    return 0;
}
/* localdecomp:end func_L01_003ACD38 */

/* localdecomp:start func_L01_003ACFA8 */
/* Zeroes the x angle of a joint rotation and clamps its y and z angles to the limits in the
   joint's settings entry. */
void clamp_joint_angles(s32 moby, s32 vars, void *limits, void *angles) {
    f32 angle_y;
    f32 angle_z;
    f32 limit_y;
    f32 limit_z;

    (*(s32 *)angles) = 0;
    angle_y = *(f32 *)((u8 *)angles + 4);
    limit_y = *(f32 *)((u8 *)limits + 0xC);
    if ((limit_y < angle_y) || (limit_y = (*(f32 *)((u8 *)limits + 8)), (angle_y < limit_y))) {
        *(f32 *)((u8 *)angles + 4) = limit_y;
    }
    angle_z = *(f32 *)((u8 *)angles + 8);
    limit_z = *(f32 *)((u8 *)limits + 0x14);
    if ((limit_z < angle_z) || (limit_z = (*(f32 *)((u8 *)limits + 0x10)), (angle_z < limit_z))) {
        *(f32 *)((u8 *)angles + 8) = limit_z;
    }
}
/* localdecomp:end func_L01_003ACFA8 */

/* localdecomp:start func_L01_003AD010 */
typedef struct {
    s32 w0;
    s32 w4;
    u8 p8[0x10];
} RigAimJoint;
typedef struct {
    u8 p0[8];
    s32 n;
    RigAimJoint *e;
    u8 p10[0xC];
    f32 f1C;
    f32 f20;
    s32 w24;
    f32 f28;
    f32 f2C;
} RigAimSettings;
typedef struct {
    u8 p0[0x10];
    vu0_v4 v10;
    u8 b20;
    u8 p21[0x95 - 0x21];
    u8 b95;
    u8 p96[0xC0 - 0x96];
    vu0_v4 mC0[3];
    u8 pF0[8];
    f32 fF8;
} RigAimBody;
typedef struct {
    u8 p0[0x44];
    s16 h44;
    u8 p46[0x64 - 0x46];
    void *w64;
    RigAimSettings *cfg;
    u8 p6C[4];
    vu0_v4 v70;
    u8 p80[0x20];
    u8 ent[0xC60 - 0xA0];
    s32 wC60;
    u8 pC64[0xCE0 - 0xC64];
    s32 wCE0;
    u8 pCE4[8];
    s32 wCEC;
    u8 pCF0[0xD90 - 0xCF0];
    vu0_v4 mD90[3];
} RigAimVars;

extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);
extern void joint_layer_drive_003AD010(void *, void *, s32, f32, f32);
extern void moby_set_substate_003AD010(void *, s32);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void moby_point_position(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void clamp_joint_angles_003AD010(s32 arg0, s32 arg1, void *arg2, void *arg3);

/* Turns the rig's listed joints toward the aim point, pulling the point back while a recoil is
   running. When there is no target, or it is outside the allowed facing, it restarts the aim
   delay and lets the joints relax. */
void rig_aim_joints(RigAimBody *moby, RigAimVars *vars) {
    vu0_v4 dir;
    vu0_v4 base_position;
    vu0_v4 to_target;
    vu0_v4 angles;
    vu0_v4 to_aim;
    vu0_v4 aim_dir;
    vu0_v4 aim_point;
    vu0_v4 turn_matrix[3];
    vu0_v4 joint_matrix[3];
    vu0_v4 body_matrix[3];
    vu0_v4 aim_offset;
    RigAimSettings *settings;
    RigAimJoint *entry;
    u8 *layer;
    s32 i;
    f32 facing;
    f32 pullback;
    f32 aim_distance;
    f32 reach;

    settings = vars->cfg;
    if (settings->n == 0) {
        return;
    }
    facing = angle_add(moby->fF8, settings->f1C);
    dir.x = fast_cos(facing);
    dir.y = fast_sin(facing);
    *(s32 *)&dir.z = 0;
    vec_rotate_by_matrix(&base_position, vars->mD90, moby->mC0);
    vec_add_ba(&base_position, &base_position, &moby->v10);
    vec_sub_ab(&to_aim, &vars->v70, &base_position);
    aim_dir = to_aim;
    *(s32 *)&aim_dir.z = 0;
    vec_set_length(&aim_dir, &aim_dir, 1.0f);
    if (moby->b20 < 2 || vars->wCE0 == 0
        || (vars->wCEC <= 0 && (moby->b95 == 3 || vars->h44 != 1 || aim_dir.x * dir.x + aim_dir.y * dir.y < settings->f20))) {
        timer_tick(&vars->wC60);
        if (vars->wC60 < settings->w24) {
            vars->wC60 = settings->w24;
        }
        entry = settings->e;
        for (i = 0; i < settings->n; i++) {
            layer = &vars->ent[entry->w4 * 128];
            qzero(layer + 0x60);
            joint_layer_drive_003AD010(vars->w64, layer, entry->w0, 0.0432f, 0.43200004f);
            entry++;
        }
        return;
    }
    if (moby->b95 == 3) {
        timer_tick(&vars->wC60);
        if (vars->wC60 < settings->w24) {
            vars->wC60 = settings->w24;
        }
    } else if (timer_tick(&vars->wC60) != 0 && moby->b95 != 2) {
        moby_set_substate_003AD010(moby, 2);
    }
    aim_distance = vec_length_xy(&to_aim);
    if (aim_distance < settings->f28 * 0.5f + settings->f2C) {
        pullback = settings->f2C - aim_distance;
    } else {
        pullback = settings->f28 * -0.5f;
    }
    if (vars->wCEC > 0) {
        reach = (f32)vars->wCEC / (f32)vars->wCE0;
        reach = pullback + settings->f28 * (1.0f - reach);
    } else {
        reach = pullback;
    }
    vec_scale(&aim_offset, &aim_dir, reach);
    vec_add_ab(&aim_point, &aim_offset, &vars->v70);
    matrix_invert_rotation(body_matrix, moby->mC0);
    qzero(&angles);
    entry = settings->e;
    for (i = 0; i < settings->n; i++) {
        layer = &vars->ent[entry->w4 * 128];
        moby_point_position(vars->w64, entry->w0, &base_position);
        vec_sub_ab(&to_target, &aim_point, &base_position);
        angles.y = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        angles.z = fast_atan2(to_target.x, to_target.y);
        mat3_from_euler_vu0(turn_matrix, &angles);
        matrix_multiply(joint_matrix, body_matrix, turn_matrix);
        matrix_to_angles(joint_matrix, layer + 0x60);
        clamp_joint_angles_003AD010((s32)moby, (s32)vars, entry, layer + 0x60);
        joint_layer_drive_003AD010(vars->w64, layer, entry->w0, 0.0432f, 0.43200004f);
        entry++;
    }
}
/* localdecomp:end func_L01_003AD010 */

/* localdecomp:start func_L01_003AD418 */
typedef struct {
    s32 key;
    u8 p4[0xC];
    vu0_v4 pos;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 p34[0xC];
} RigMuzzle;
typedef struct {
    u8 p0[0x10];
    s32 n;
    RigMuzzle *ents;
    f32 f18;
    u8 p1C[0x14];
    s32 w30;
} RigMuzzleSettings;
typedef struct {
    u8 p0[0x64];
    u8 *w64;
    RigMuzzleSettings *cfg;
    u8 p6C[0xC60 - 0x6C];
    s32 wC60;
    u8 pC64[0xCE0 - 0xC64];
    s32 wCE0;
    s32 wCE4;
    s32 wCE8;
    s32 wCEC;
    f32 fCF0;
} RigFireVars;
extern s32 rig_muzzle_ember_count;
extern f32 rig_muzzle_ember_position_spread;
extern f32 rig_muzzle_ember_speed;
extern f32 rig_muzzle_ember_speed_variance;
extern f32 D_L01_001DE454;
extern f32 rig_muzzle_ember_size_min;
extern f32 rig_muzzle_ember_size_max;
extern f32 D_L01_001DE460;
extern s32 D_L01_001DE464;
extern s32 D_L01_001DE468;
extern s32 D_L01_001DE46C;
__asm__(".extern D_L01_001DE444, 4");
__asm__(".extern D_L01_001DE448, 4");
__asm__(".extern D_L01_001DE44C, 4");
__asm__(".extern D_L01_001DE450, 4");
__asm__(".extern D_L01_001DE454, 4");
__asm__(".extern D_L01_001DE458, 4");
__asm__(".extern D_L01_001DE45C, 4");
__asm__(".extern D_L01_001DE460, 4");
__asm__(".extern D_L01_001DE464, 4");
__asm__(".extern D_L01_001DE468, 4");
__asm__(".extern D_L01_001DE46C, 4");
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_set_substate_003AD418(void *, s32);
extern void projectile_spawn_trail_impact(void *, void *, void *, f32);
extern void strip_shot_spawn(void *, void *, void *, f32, s32, s32);
extern void moby_play_sound(s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* For each muzzle in the settings whose animation frame has just passed, fires a shot from its
   joint with random spread, plays the sound and, if on screen, throws embers. When the recoil
   count runs out it sets a random cooldown before the next burst. */
void rig_fire_muzzles(u8 *moby, RigFireVars *vars) {
    vu0_v4 muzzle;
    vu0_v4 direction;
    vu0_v4 velocity;
    vu0_v4 ember_position;
    vu0_v4 ember_velocity;
    vu0_v4 joint_matrix[4];
    vu0_v4 spread;
    RigMuzzleSettings *settings;
    RigMuzzle *muzzle_entry;
    s32 on_screen;
    s32 i;
    s32 j;
    s32 draw_distance;
    s32 id;
    s32 sound;
    s32 ember_count;
    f32 camera_distance_sq;
    f32 ember_size;

    settings = vars->cfg;
    if (settings->n == 0) {
        return;
    }
    on_screen = 1;
    camera_distance_sq = vec_distance_squared(camera_transform, vars->w64 + 0x10);
    draw_distance = *(s16 *)(vars->w64 + 0x32);
    if ((f32)(draw_distance * draw_distance) < camera_distance_sq) {
        on_screen = 0;
    }
    muzzle_entry = settings->ents;
    for (i = 0; i < settings->n; i++, muzzle_entry++) {
        if (anim_frame_reached(vars->w64, muzzle_entry->f28) != 0) {
            moby_joint_matrix(vars->w64, muzzle_entry->key, joint_matrix);
            vec4_transform(&muzzle, &muzzle_entry->pos, joint_matrix);
            vec_scale(&spread, &joint_matrix[1], rand_range(-muzzle_entry->f30, muzzle_entry->f30) * vars->fCF0);
            vec_add_ab(&direction, &spread, &joint_matrix[0]);
            vec_scale(&spread, &joint_matrix[2], rand_range(-muzzle_entry->f30, muzzle_entry->f30) * vars->fCF0 + muzzle_entry->f24);
            vec_add_ab(&direction, &spread, &direction);
            vec_set_length(&direction, &direction, 1.0f);
            vec_scale(&velocity, &direction, muzzle_entry->f2C);
            if (*(s16 *)(vars->w64 + 0xAA) == 0x1A90) {
                strip_shot_spawn(vars->w64, &muzzle, &velocity, settings->f18, 0xF01038FF, 0xF0002080);
            } else {
                projectile_spawn_trail_impact(vars->w64, &velocity, &muzzle, settings->f18);
            }
            sound = vars->cfg->w30;
            if (sound >= 0) {
                moby_play_sound(sound, 0, (s32)vars->w64);
            }
            if (on_screen != 0) {
                vec_scale(&direction, &direction, rig_muzzle_ember_speed);
                j = 0;
                ember_count = rig_muzzle_ember_count;
                for (j = 0; j < rig_muzzle_ember_count; j++) {
                    ember_position.x = muzzle.x + rand_range(-rig_muzzle_ember_position_spread, rig_muzzle_ember_position_spread);
                    ember_position.y = muzzle.y + rand_range(-rig_muzzle_ember_position_spread, rig_muzzle_ember_position_spread);
                    ember_position.z = muzzle.z + rand_range(-rig_muzzle_ember_position_spread, rig_muzzle_ember_position_spread);
                    ember_velocity.x = direction.x * rand_range(1.0f - rig_muzzle_ember_speed_variance, 1.0f + rig_muzzle_ember_speed_variance);
                    ember_velocity.y = direction.y * rand_range(1.0f - rig_muzzle_ember_speed_variance, 1.0f + rig_muzzle_ember_speed_variance);
                    ember_velocity.z = direction.z * rand_range(1.0f - rig_muzzle_ember_speed_variance, 1.0f + rig_muzzle_ember_speed_variance);
                    id = (s32)rand_range_signed(1.0f, 3.0f);
                    ember_size = rand_range(rig_muzzle_ember_size_min, rig_muzzle_ember_size_max) * 210000.0f;
                    vec_sub_ab(&ember_position, &ember_position, &ember_velocity);
                    particle_spawn_ember(&ember_position, &ember_velocity, D_L01_001DE464, D_L01_001DE468, D_L01_001DE46C, id,
                                      ember_size, D_L01_001DE460, D_L01_001DE454, 0.0f, 0.0f);
                }
            }
            if (--vars->wCEC == 0) {
                vars->wCEC = -1;
                vars->wC60 = rand_int(vars->wCE4, vars->wCE8);
                moby_set_substate_003AD418(moby, 1);
            } else if (vars->wCEC < 0) {
                vars->wCEC = vars->wCE0 - 1;
            }
        }
    }
}
/* localdecomp:end func_L01_003AD418 */

/* localdecomp:start func_L01_003AD800 */
extern void moby_play_sound(s32, s32, s32);

/* Switches the rig's joint pulsing on: from the off or fading-out state it starts fading in and
   plays the configured sound. */
void rig_pulse_start(s32 moby, u8 *vars) {
    s32 pulse_state = *(s32 *)(vars + 3136);
    s32 sound;
    if (pulse_state == 0 || pulse_state == 3) {
        *(s32 *)(vars + 3136) = 1;
        sound = *(s32 *)(*(u8 **)(vars + 104) + 68);
        if (sound >= 0) {
            moby_play_sound(sound, 0, *(s32 *)(vars + 100));
        }
    }
}
/* localdecomp:end func_L01_003AD800 */

/* localdecomp:start func_L01_003AD850 */
extern void moby_play_sound(s32, s32, s32);
/* Switches the rig's joint pulsing off: from the fading-in or on state it starts fading out and
   plays the configured sound. */
void rig_pulse_stop(s32 moby, u8 *vars) {
    s32 sound;
    if ((u32)(*(s32 *)(vars + 3136) - 1) < 2) {
        *(s32 *)(vars + 3136) = 3;
        sound = *(s32 *)(*(u8 **)(vars + 104) + 68);
        if (sound >= 0) {
            moby_play_sound(sound, 0, *(s32 *)(vars + 100));
        }
    }
}
/* localdecomp:end func_L01_003AD850 */

/* localdecomp:start func_L01_003AD898 */
extern f32 func_L01_0040E910(f32);
extern void func_L01_0040E3C0(void *, void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Ramps the pulse blend up or down according to the pulse state, then scales each listed joint
   layer by 1 plus a time-offset wave times its amplitude, all multiplied by the blend. */
void rig_pulse_update(void *moby, u8 *vars) {
    u8 *settings = *(u8 **)(vars + 0x68);
    s32 i;
    s32 j;
    u8 *group;
    u8 *entry;
    u8 *layer;
    f32 wave;
    switch (*(s32 *)(vars + 0xC40)) {
    case 0:
        break;
    case 3:
        *(f32 *)(vars + 0xCFC) -= *(f32 *)(settings + 0x40);
        if (*(f32 *)(vars + 0xCFC) <= 0.0f) {
            *(s32 *)(vars + 0xC40) = 0;
        }
        if (*(f32 *)(vars + 0xCFC) < 0.0f) {
            *(f32 *)(vars + 0xCFC) = 0.0f;
        }
        break;
    case 1:
        *(f32 *)(vars + 0xCFC) += *(f32 *)(settings + 0x3C);
        if (1.0f <= *(f32 *)(vars + 0xCFC)) {
            *(s32 *)(vars + 0xC40) = 2;
        }
        if (1.0f < *(f32 *)(vars + 0xCFC)) {
            *(f32 *)(vars + 0xCFC) = 1.0f;
        }
        break;
    case 2:
        break;
    }
    group = *(u8 **)(settings + 0x38);
    for (i = 0; i < *(s32 *)(settings + 0x34); i++) {
        if (*(s32 *)(group + 0x24) != 0) {
            entry = *(u8 **)(group + 0x28);
            for (j = 0; j < *(s32 *)(group + 0x24); j++) {
                layer = vars + 0xA0 + (*(s32 *)(entry + 4) << 7);
                wave = func_L01_0040E910(*(f32 *)(vars + 0xD00) + *(f32 *)(entry + 0x20));
                func_L01_0040E3C0(layer + 0x60, entry + 0x10, *(f32 *)(vars + 0xCFC) * (wave * *(f32 *)(entry + 0x24) + 1.0f));
                joint_layer_drive(*(void **)(vars + 0x64), layer, *(s32 *)entry, 0.0432f, 0.43200004f);
                entry += 0x30;
            }
        }
        group += 0x30;
    }
}
/* localdecomp:end func_L01_003AD898 */

/* localdecomp:start func_L01_003ADA68 */
extern u16 *moby_groups_003ADA68[];
extern s32 moby_group_total_003ADA68;
extern u8 *moby_array_003ADA68;
extern char *class_vtable_get_003ADA68(int, int, int);
typedef struct {
    u8 pad0[0xC90];
    s32 ids[31];
    s32 cur;
} RigGroupVars;

/* Walks the members of the rig's current group and, for each change of class, asks that class's
   kind-2 interface for an item for the group. Returns the first non-zero answer, else 0. */
s32 rig_request_group_item(s32 moby, RigGroupVars *vars) {
    u16 *member = moby_groups_003ADA68[vars->ids[vars->cur]];
    s32 last_class = -1;
    u8 *member_moby;
    s32 item;

    for (; (vars->ids[vars->cur] & 0xFF) != 0xFF && vars->ids[vars->cur] <= moby_group_total_003ADA68 && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups_003ADA68[vars->ids[vars->cur]]);
         member++) {
        member_moby = moby_array_003ADA68 + ((member[0] & 0x7FFF) << 8);
        if (member_moby == 0) {
            return 0;
        }
        if (*(s16 *)(member_moby + 0xAA) != last_class) {
            item = (*(s32 (**)(s32))class_vtable_get_003ADA68(*(s16 *)(member_moby + 0xAA), 2, 12))(vars->ids[vars->cur]);
            if (item != 0) {
                return item;
            }
            last_class = *(s16 *)(member_moby + 0xAA);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003ADA68 */

/* localdecomp:start func_L01_003ADBE0 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_point_position(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern char *class_vtable_get(int, int, int);
/* Computes the next attach point on the body moby, hands the child moby to its class's kind-2
   interface (slot +4) with that point, the body and an angle, and advances the attach index,
   wrapping at the count. */
void rig_deploy_member(u8 *moby, u8 *vars, u8 *child) {
    vu0_v4 point;
    vu0_v4 offset;
    u8 *settings;
    u8 *attach;
    f32 angle;
    char *iface;
    settings = *(u8 **)(vars + 104);
    attach = *(u8 **)(settings + 56) + *(s32 *)(vars + 3320) * 48;
    vec_rotate_by_matrix(&offset, attach + 16, moby + 192);
    offset.x *= 0.5f;
    offset.y *= 0.5f;
    moby_point_position(*(void **)(vars + 100), *(void **)attach, &point);
    vec_add_ab(&point, &point, &offset);
    angle = angle_add(*(f32 *)(attach + 32), *(f32 *)(moby + 248));
    iface = class_vtable_get(*(s16 *)(child + 170), 2, 12);
    ((void (*)(u8 *, void *, void *, f32))*(void **)(iface + 4))(child, &point, *(void **)(vars + 100), angle);
    *(s32 *)(vars + 3320) = (*(s32 *)(vars + 3320) + 1) % *(s32 *)(settings + 52);
}
/* localdecomp:end func_L01_003ADBE0 */

/* localdecomp:start func_L01_003ADCE8 */
extern char *class_vtable_get(int, int, int);
/* Calls slot +8 of the kind-2 interface of the member moby's class on it. */
void rig_setup_member(int moby, int vars, char *member)
{
    char *iface = class_vtable_get(*(short *)(member + 170), 2, 12);
    (*(void (**)(char *))(iface + 8))(member);
}
/* localdecomp:end func_L01_003ADCE8 */

/* localdecomp:start func_L01_003ADD28 */
extern u8 *moby_pool_link(u8 *a0);
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
/* Resets the rig: copies the four member group numbers from the linked moby's pvars and restores
   the saved position and rotation. */
void rig_reset_pose(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 *link = moby_pool_link(moby);
    s32 *source_ids = (s32 *)(*(u8 **)(*(u8 **)(link + 8) + 104) + 160);
    s32 *ids = (s32 *)(vars + 3216);
    s32 i;
    for (i = 0; i < 4; i++) {
        *ids++ = *source_ids++;
    }
    *(u128_t *)(moby + 16) = *(u128_t *)(vars + 3376);
    *(u128_t *)(moby + 240) = *(u128_t *)(vars + 3392);
    mat3_from_euler_vu0(moby + 192, moby + 240);
}
/* localdecomp:end func_L01_003ADD28 */

/* localdecomp:start func_L01_003ADDA0 */
extern void rig_setup_without_close(void *p);
extern void rig_setup_without_close(void *);

extern void rig_setup_003ADDA0(void *, s32);
 
/* Runs the rig setup on the moby without the closing calls. */
void rig_setup_without_close(void *moby) {
    rig_setup_003ADDA0(moby, 0);
}
/* localdecomp:end func_L01_003ADDA0 */

/* localdecomp:start func_L01_003ADDC0 */

#define W(p, o) (*(int *)((p) + (o)))
#define F(p, o) (*(f32 *)((p) + (o)))
#define Q(p, o) (*(s128_3AC638 *)((p) + (o)))


/* Copies the rig settings held in moby b's pvars into moby a's, including the four per-group
   tables; the third table is reset to -1. */
void rig_copy_vars(u8 *moby, u8 *source_moby) {
    u8 *source_vars = *(u8 **)(source_moby + 0x68);
    u8 *vars = *(u8 **)(moby + 0x68);
    int i;

    Q(vars, 3376) = Q(source_vars, 3376);
    Q(vars, 3392) = Q(source_vars, 3392);
    W(vars, 96) = W(source_vars, 96);
    W(vars, 108) = W(source_vars, 108);
    W(vars, 3104) = W(source_vars, 3104);
    W(vars, 3108) = W(source_vars, 3108);
    W(vars, 3112) = W(source_vars, 3112);
    W(vars, 3116) = W(source_vars, 3116);
    W(vars, 3120) = W(source_vars, 3120);
    F(vars, 3124) = F(source_vars, 3124);
    W(vars, 3152) = W(source_vars, 3152);
    W(vars, 3156) = W(source_vars, 3156);
    W(vars, 3160) = W(source_vars, 3160);
    W(vars, 3164) = W(source_vars, 3164);
    F(vars, 3172) = F(source_vars, 3172);
    F(vars, 3176) = F(source_vars, 3176);
    for (i = 0; i < 4; i++) {
        ((RigGroupTables *)vars)->a[i] = ((RigGroupTables *)source_vars)->a[i];
        ((RigGroupTables *)vars)->b[i] = ((RigGroupTables *)source_vars)->b[i];
        ((RigGroupTables *)vars)->c[i] = -1;
        ((RigGroupTables *)vars)->d[i] = ((RigGroupTables *)source_vars)->d[i];
        ((RigGroupTables *)vars)->e[i] = ((RigGroupTables *)source_vars)->e[i];
        ((RigGroupTables *)vars)->f[i] = ((RigGroupTables *)source_vars)->f[i];
        ((RigGroupTables *)vars)->g[i] = ((RigGroupTables *)source_vars)->g[i];
    }
    W(vars, 3296) = W(source_vars, 3296);
    W(vars, 3300) = W(source_vars, 3300);
    W(vars, 3304) = W(source_vars, 3304);
    F(vars, 3312) = F(source_vars, 3312);
    W(vars, 3148) = W(source_vars, 3148);
}
/* localdecomp:end func_L01_003ADDC0 */

/* localdecomp:start func_L01_003ADEC8 */
extern void bomb_fly(u8 *);
extern void bomb_blink(u8 *);
extern s32 moby_state_entered(u8 *);
extern void class_sound_play(s32, s32, u8 *, s32);
extern s32 bomb_blast_damage(u8 *);
extern s32 timer_tick(void *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_remove(u8 *);

/* Update of a bomb: state 1 flies and blinks, state 2 does blast damage until its timer ends and
   then removes it. It tells the parent moby whether the hero was hit (1) or not (2). */
void bomb_l01_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 *parent;
    u8 *parent_after;
    s32 state = moby[32];

    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                bomb_fly(moby);
                bomb_blink(moby);
            }
        }
    } else {
        if (moby_state_entered(moby) != 0) {
            class_sound_play(1, 0, moby, 6496);
        }
        if (bomb_blast_damage(moby) != 0) {
            parent = *(u8 **)(moby + 184);
            if (parent != 0 && vars[36] == 0) {
                parent[188] = 1;
                vars[36] = 1;
            }
        }
        if (timer_tick(vars + 20) != 0) {
            moby_set_state(moby, 3, -1);
            moby_remove(moby);
            parent_after = *(u8 **)(moby + 184);
            if (parent_after != 0 && vars[36] == 0) {
                parent_after[188] = 2;
            }
        }
    }
}
/* localdecomp:end func_L01_003ADEC8 */

/* localdecomp:start func_L01_003ADFC0 */
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void bomb_explosion_effects(u8 *);
__asm__(".extern D_L01_001DE4A8, 4");
__asm__(".extern D_L01_001DE4AC, 4");
__asm__(".extern D_L01_001DE4A4, 4");
extern f32 bomb_pitch_spin_degrees;
extern f32 bomb_yaw_spin_degrees;
extern s32 bomb_blast_duration;

/* Moves the bomb by its velocity under gravity and spins it. When its timer runs out or its path
   hits something, it explodes and enters state 2. */
void bomb_fly(u8 *moby) {
    vu0_q old_position;
    u8 *vars;
    f32 spin_x;
    f32 spin_y;
    f32 new_angle;
    vars = *(u8 **)(moby + 104);
    old_position = *(vu0_q *)(moby + 16);
    vec_add_ba(moby + 16, vars, moby + 16);
    spin_x = bomb_pitch_spin_degrees * 0.0174532924f * 0.0200000014f;
    *(f32 *)(vars + 8) -= 0.00392000005f;
    new_angle = angle_add(*(f32 *)(moby + 244), spin_x);
    spin_y = bomb_yaw_spin_degrees * 0.0174532924f * 0.0200000014f;
    *(f32 *)(moby + 244) = new_angle;
    *(f32 *)(moby + 248) = angle_add(*(f32 *)(moby + 248), spin_y);
    if (timer_tick(vars + 20) || coll_line(&old_position, moby + 16, 0, 0, 0)) {
        bomb_explosion_effects(moby);
        *(s32 *)(vars + 20) = (bomb_blast_duration * 5 + 2) / 6;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L01_003ADFC0 */

/* localdecomp:start func_L01_003AE0E8 */
/* log: draft from nonmatching/ with level-own D_L01_ names for the $gp slots (level 03 reads other offsets) */
extern s32 colour_lerp(s32, s32, f32);
__asm__(".extern D_L01_001DE4A0, 4");
__asm__(".extern D_L01_001DE4B0, 4");
__asm__(".extern D_L01_001DE4B4, 4");
extern s32 bomb_blink_interval;
extern s32 bomb_blink_color_from;
extern s32 bomb_blink_color_to;

/* Plays a sound at a fixed interval and blends the moby's color at +0x78 between two colors over
   each interval, so the bomb blinks. */
void bomb_blink(u8 *moby) {
    u8 *vars;

    vars = *(u8 **)(moby + 104);
    if (timer_tick(vars + 16)) {
        *(s32 *)(vars + 16) = (bomb_blink_interval * 5 + 2) / 6;
        class_sound_play(0, 0, moby, 6496);
    }
    *(s32 *)(moby + 120) = colour_lerp(bomb_blink_color_from, bomb_blink_color_to,
                                      (f32)*(s32 *)(vars + 16) / (f32)((bomb_blink_interval * 5 + 2) / 6));
}
/* localdecomp:end func_L01_003AE0E8 */

/* localdecomp:start func_L01_003AE1A0 */
__asm__(".extern D_L01_001DE4BC, 4");
__asm__(".extern D_L01_001DE4C0, 4");
__asm__(".extern D_L01_001DE4C4, 4");
__asm__(".extern D_L01_001DE4C8, 4");
__asm__(".extern D_L01_001DE4CC, 4");
__asm__(".extern D_L01_001DE4D0, 4");
__asm__(".extern D_L01_001DE4D4, 4");
extern s32 bomb_debris_count;
extern f32 bomb_debris_up_speed;
extern s32 D_L01_001DE4C4;
extern s32 D_L01_001DE4C8;
extern s32 D_L01_001DE4CC;
extern s32 D_L01_001DE4D0;
extern s32 D_L01_001DE4D4;

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(void *, void *, f32);
/* Spawns the bomb's explosion effects: debris pieces, fireballs and blast flashes, with more
   fireballs when the camera point at `camera_transform` is near and an extra flash when it is
   farther than 9 units. */
void bomb_explosion_effects(u8 *moby) {
    extern f32 vec_length(void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
    extern void particle_spawn_fireball(u8 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
    extern u8 *explosion_l01_dome_spawn(u8 *, u8 *, vu0_v4 *, s32, f32, u8, u8, u8, u8);
    vu0_v4 up_velocity;
    vu0_v4 velocity;
    vu0_v4 random_velocity;
    vu0_v4 random_vector;
    u8 *vars;
    s32 i;
    s32 fireball_count;
    f32 view_distance;
    f32 near_bonus;
    f32 s;
    s32 cg, cb, ca;

    *(vu0_q *)&up_velocity = 0;
    up_velocity.z = 0.040000003f;
    vars = *(u8 **)(moby + 0x68);
    for (i = 0; i < bomb_debris_count; i++) {
        *(vu0_q *)&random_velocity = 0;
        random_velocity.x = rand_range(-1.0f, 1.0f);
        random_velocity.y = rand_range(-1.0f, 1.0f);
        velocity = random_velocity;
        vec_set_length(&velocity, &velocity, rand_range(6.5f, 10.0f) * 0.020000001f);
        velocity.z = bomb_debris_up_speed * 0.020000001f;
        debris_piece_spawn(moby + 0x10, &velocity, rand_int(50, 75), 1, 4, 0);
    }
    vec_sub_ba(&velocity, &camera_transform, moby + 0x10);
    view_distance = vec_length(&velocity);
    *(vu0_q *)&random_vector = 0;
    random_vector.x = rand_range(-1.0f, 1.0f);
    random_vector.y = rand_range(-1.0f, 1.0f);
    random_vector.z = rand_range(-1.0f, 1.0f);
    velocity.z += view_distance * 0.5f;
    random_velocity = random_vector;
    vec_set_length(&random_velocity, &random_velocity, view_distance * 0.2f * 0.020000001f);
    vec_set_length(&velocity, &velocity, (view_distance + view_distance) * 0.020000001f);
    vec_add_ab(&random_velocity, &random_velocity, &velocity);
    clamp_vector_length(&random_velocity, &random_velocity, 0.20000002f);
    debris_piece_spawn(moby + 0x10, &random_velocity, rand_int(50, 75), 1, 4, 0);
    if (view_distance < 6.0f) {
        fireball_count = (s32)view_distance + 1;
    } else {
        fireball_count = 4;
    }
    near_bonus = 0.0f;
    if (view_distance < 7.0f) {
        near_bonus = 7.0f - view_distance;
    }
    if (fireball_count > 0) {
        i = fireball_count;
        do {
            s32 a, b;
            s = rand_range(8.0f, 10.0f) * 0.020000001f - near_bonus * 0.020000001f;
            a = rand_int(12, 17);
            b = rand_int(21, 25);
            particle_spawn_fireball(moby + 0x10, &up_velocity, D_L01_001DE4D0, D_L01_001DE4D4, 400000.0f, a, b, 0, 0, s);
        } while (--i != 0);
    }
    if (9.0f < view_distance) {
        cb = D_L01_001DE4C8 >> 16;
        cg = D_L01_001DE4C8 >> 8;
        ca = D_L01_001DE4C8 >> 24;
        explosion_l01_dome_spawn(moby, moby + 0x10, &up_velocity, 0x14, 3.0f, D_L01_001DE4C8, cg, cb, ca);
    }
    cb = D_L01_001DE4C4 >> 16;
    cg = D_L01_001DE4C4 >> 8;
    ca = D_L01_001DE4C4 >> 24;
    explosion_l01_dome_spawn(moby, moby + 0x10, &up_velocity, 0x11, 3.0f, D_L01_001DE4C4, cg, cb, ca);
    cb = D_L01_001DE4CC >> 16;
    cg = D_L01_001DE4CC >> 8;
    ca = D_L01_001DE4CC >> 24;
    explosion_l01_dome_spawn(moby, moby + 0x10, &up_velocity, 0x18, 2.0f, D_L01_001DE4CC, cg, cb, ca);
    *(s32 *)vars = 0;
}
/* localdecomp:end func_L01_003AE1A0 */

/* localdecomp:start func_L01_003AE5B8 */
typedef int Q_003AE5B8 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x34]; u16 h34; } BombMobyFlags;
extern f32 lerp(f32, f32, f32);
extern s32 ball_damage(u8 *, s32, u8 *, s32, f32);
extern void blast_damage_apply(u8 *, Q_003AE5B8 *, s32 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
extern s32 ball_touched_mobys[];
extern s32 hero_moby[];
extern f32 bomb_blast_radius;
extern s32 bomb_blast_duration;
__asm__(".extern D_L01_001DE4B8, 4");
__asm__(".extern D_L01_001DE4A4, 4");

/* Deals the bomb's blast damage in a radius that grows as its timer runs down. Returns 1 if the
   hero was among the mobys touched. */
s32 bomb_blast_damage(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    Q_003AE5B8 centre;
    s32 hit_count, i;
    f32 radius, duration;

    duration = (f32)bomb_blast_duration;
    ((BombMobyFlags *)moby)->h34 |= 0x41;
    radius = lerp(0.0f, bomb_blast_radius, 1.0f - (f32)*(s32 *)(vars + 0x14) / duration);
    hit_count = ball_damage(moby + 0x10, 16, moby, 0, radius);
    centre = *(Q_003AE5B8 *)(moby + 0x10);
    blast_damage_apply(*(u8 **)(moby + 0xB8), &centre, ball_touched_mobys, hit_count, 0, *(s32 *)(vars + 0x1C) | 0x01000000, *(f32 *)(vars + 0x20), *(s32 *)(vars + 0x18), 1, -1, 1.0f, 1.0f);
    for (i = 0; i < hit_count; i++) {
        if (ball_touched_mobys[i] == hero_moby[0]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003AE5B8 */

LINKER_REMNANT("asm/levels", func_L01_003AE6E0);

/* localdecomp:start func_L01_003AE6E8 */
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern void draw_callback_add(void (*callback)(s32), s32);
extern void bolt_projectile_draw(s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *coll_hit_moby[];

/* Update of a bolt projectile: moves it by its velocity, and on hitting something other than its
   shooter, or after 240 frames, damages the area and switches to state 1, which spawns an
   explosion and removes it. */
void bolt_projectile_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 hit;
    u8 *hit_moby;
    u8 *struck_moby;
    vu0_v4 next_position;
    u8 damage_info[0x30] __attribute__((aligned(16)));
    vu0_v4 push;
    u8 hit_damage_info[0x30] __attribute__((aligned(16)));

    *(s32 *)(vars + 0x18) += 1;
    if (*(s32 *)(vars + 0x18) > 0xF0) {
        ball_damage_pushed(moby, moby + 0x10, 1, 0, 1, 0, 0.6f, *(f32 *)(vars + 0x14), 0.0f);
        moby_set_state(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 0:
        vec_add_ba(&next_position, moby + 0x10, vars);
        damage_info_fill(damage_info, moby, (s32)*(f32 *)(vars + 0xC), *(f32 *)(vars + 0x14), vars);
        *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
        moby_list_coll_on();
        hit = coll_line(moby + 0x10, &next_position, 0x10, (s32)moby, (s32)damage_info);
        if (hit != 0) {
            hit_moby = coll_hit_moby[0];
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            struck_moby = coll_hit_moby[0];
            if (struck_moby != 0) {
                if (struck_moby != *(u8 **)(vars + 0x10)) {
                    push = *(vu0_v4 *)vars;
                    vec_scale(&push, &push, 1.5f);
                    push.z = 1.0f;
                    push.w = 5627.9248046875f;
                    damage_info_fill(hit_damage_info, moby, (s32)*(f32 *)(vars + 0xC), *(f32 *)(vars + 0x14), &push);
                    hit_damage_info[0x19] = 1;
                    *(u16 *)(hit_damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
                    hit_damage_info[0x18] = 0;
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = *(vu0_v4 *)vars;
                vec_scale(&push, &push, 3.0f);
                push.z = 1.0f;
                push.w = 5627.9248046875f;
                damage_info_fill(hit_damage_info, moby, (s32)*(f32 *)(vars + 0xC), *(f32 *)(vars + 0x14), &push);
                hit_damage_info[0x19] = 1;
                *(u16 *)(hit_damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
                hit_damage_info[0x18] = 0;
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        *(vu0_v4 *)(moby + 0x10) = next_position;
        vec_scale(&push, vars, -0.5f);
        break;
    case 1:
        explosion_spawn(moby + 0x10, 0, 10, 10, 10, 10, 10, 0, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                          0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        moby_remove(moby);
        return;
    }
    vec_set_length(&next_position, vars, -2.5f);
    vec_add_ab(&next_position, &next_position, moby + 0x10);
    next_position.w = 3.0f;
    if (sphere_frustum_classify(&next_position, (f32)*(s16 *)(moby + 0x32) + 10.0f) >= 0) {
        draw_callback_add(bolt_projectile_draw, (s32)moby);
    }
}
/* localdecomp:end func_L01_003AE6E8 */

/* localdecomp:start func_L01_003AEA58 */
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
/* Spawns a class 0x198F bolt projectile at the position with the given velocity, damage flags
   and damage, inheriting the parent's rotation and draw settings. Returns it, or 0 if no moby
   slot is free. */
u8 *bolt_projectile_spawn(u8 *parent, u128_t *velocity, u128_t *position, s32 damage_flags, f32 damage) {
    u8 *moby;
    u8 *vars;
    f32 damage_flags_float;
    u128_t start;
    moby = moby_spawn(6543, 128);
    if (moby != 0) {
        moby[48] = 255;
        if (parent != 0)
            *(u16 *)(moby + 50) = *(u16 *)(parent + 50);
        else
            *(u16 *)(moby + 50) = 255;
        moby[32] = 0;
        moby[49] = 1;
        if (parent != 0)
            *(long *)(moby + 56) = *(long *)(parent + 56);
        start = *position;
        do { damage_flags_float = (f32)damage_flags; } while (0);
        vars = *(u8 **)(moby + 104);
        *(u128_t *)(moby + 16) = start;
        *(u128_t *)vars = *velocity;
        *(f32 *)(vars + 20) = damage;
        *(u8 **)(vars + 16) = parent;
        *(u16 *)(moby + 52) |= 520;
        *(f32 *)(vars + 12) = damage_flags_float;
        *(s32 *)(moby + 240) = 0;
        *(s32 *)(moby + 248) = 0;
        if (parent != 0) {
            *(u128_t *)(moby + 240) = *(u128_t *)(parent + 240);
            mat3_from_euler_vu0(moby + 192, moby + 240);
        }
        *(u16 *)(moby + 52) |= 256;
        moby[35] = 128;
        *(s32 *)(vars + 24) = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_003AEA58 */

/* localdecomp:start func_L01_003AEB68 */
#include "vu0.h"
typedef struct {
    f32 u, v;
} BoltStripUv;
typedef struct {
    vu0_v4 vertices[4];
    s32 colours[4];
    BoltStripUv uv[4];
    long zero, texture, clamp, primitive;
} BoltStripQuad;
typedef struct {
    u8 pad[0x1C];
    f32 scroll;
} BoltStripVars;
extern s32 D_L01_001DBCA0;
extern const BoltStripUv billboardUV_003AEB68[4] __asm__("D_L01_001DE4F8") __attribute__((section(".sdata")));
extern u8 camera_position[];
/* On NTSC-U Veldin these effect parameters are 0x40 past the other effects' PAL labels. */
extern s32 D_L01_001DE4E0_003AEB68;
extern s32 bolt_inner_strip_texture;
extern s32 bolt_outer_strip_texture;
extern s32 D_L01_001DE4E8_003AEB68;
extern s32 D_L01_001DE4EC_003AEB68;
extern f32 D_L01_001DE4F0_003AEB68;
extern s32 D_L01_001DE4E4_003AEB68;
__asm__(".extern D_L01_001DE4E0_003AEB68, 4");
__asm__(".extern D_L01_001DE4D8, 4");
__asm__(".extern D_L01_001DE4DC, 4");
__asm__(".extern D_L01_001DE4E8_003AEB68, 4");
__asm__(".extern D_L01_001DE4EC_003AEB68, 4");
__asm__(".extern D_L01_001DE4F0_003AEB68, 4");
__asm__(".extern D_L01_001DE4E4_003AEB68, 4");
extern f32 vec_distance(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, f32 *, s32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);

/* Fade the two scrolling strips and their glow with distance from the camera. */
void bolt_projectile_draw(s32 context) {
    u8 *moby = (u8 *)context;
    vu0_v4 start;
    BoltStripQuad quad;
    vu0_v4 endSide;
    vu0_v4 startSide;
    vu0_v4 axis;
    vu0_v4 end;
    vu0_v4 vertex;
    vu0_v4 offsetVertex;

    BoltStripVars *vars;
    f32 alpha;
    f32 distance;
    f32 scroll;
    s32 i;
    s32 glowColour;
    s32 coreColour;
    s32 tint;

    vars = *(BoltStripVars **)(moby + 0x68);
    distance = vec_distance(moby + 0x10, camera_position);
    if ((f32)*(s16 *)(moby + 0x32) < distance) {
        alpha = 1.0f - (distance - (f32)*(s16 *)(moby + 0x32)) * 10.0f;
        if (alpha < 0.01f) {
            return;
        }
    } else {
        alpha = 1.0f;
    }
    scroll = vars->scroll + 0.15f;
    D_L01_001DBCA0 |= 1;
    vars->scroll = scroll;
    if (4.0f <= scroll) {
        vars->scroll = scroll - 4.0f;
    }
    start = *(vu0_v4 *)(moby + 0x10);
    vec_set_length(&end, vars, -4.0f);
    vec_add_ab(&end, &start, &end);

    vec_sub_ba(&axis, &start, &end);
    vec_sub_ba(&endSide, &start, camera_position);
    vec_sub_ba(&startSide, &end, camera_position);
    vec3_cross(&endSide, &endSide, &axis);
    vec_set_length(&endSide, &endSide, 0.4f);
    vec3_cross(&startSide, &startSide, &axis);
    vec_set_length(&startSide, &startSide, 0.4f);
    quad.texture = fx_tex0(bolt_outer_strip_texture);
    quad.clamp = 0xFF9000000260L;
    quad.primitive = 0x8000000048L;
    quad.zero = 0;
    quad.colours[1] = quad.colours[0] = colour_lerp(0, 0x806040, alpha);
    tint = D_L01_001DE4EC_003AEB68;
    quad.colours[3] = quad.colours[2] = colour_lerp(tint & 0xFF000000, tint, alpha);
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = billboardUV_003AEB68[i].u + vars->scroll;
        quad.uv[i].v = billboardUV_003AEB68[i].v;
    }
    /* The VU result passes through a stack vertex before the packet store. */
    vec_sub_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    fx_quad_draw(&quad, 0, 0);

    vec_sub_ba(&axis, &start, &end);

    vec_sub_ba(&endSide, &start, camera_position);
    vec_sub_ab(&startSide, &end, camera_position);
    vec3_cross(&endSide, &endSide, &axis);
    vec_set_length(&endSide, &endSide, 0.4f);
    vec3_cross(&startSide, &startSide, &axis);
    vec_set_length(&startSide, &startSide, 0.4f);
    quad.texture = fx_tex0(bolt_inner_strip_texture);
    quad.clamp = 0xFF9000000260L;
    quad.primitive = 0x8000000048L;
    quad.zero = 0;
    quad.colours[1] = quad.colours[0] = colour_lerp(0, 0x704020, alpha);
    tint = D_L01_001DE4E8_003AEB68;
    quad.colours[3] = quad.colours[2] = colour_lerp(tint & 0xFF000000, tint, alpha);
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = billboardUV_003AEB68[i].u - vars->scroll;
        quad.uv[i].v = billboardUV_003AEB68[i].v;
    }
    vec_sub_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ab(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    fx_quad_draw(&quad, 0, 0);

    glowColour = colour_lerp(D_L01_001DE4E4_003AEB68 & 0xFF000000, D_L01_001DE4E4_003AEB68, alpha);
    fx_billboard(moby + 0x10, D_L01_001DE4E0_003AEB68, glowColour, 1, D_L01_001DE4F0_003AEB68, 0.08f, rand_angle());
    coreColour = colour_lerp(0x81000000, 0x80808080, alpha);
    fx_billboard(moby + 0x10, D_L01_001DE4E0_003AEB68, coreColour, 1, D_L01_001DE4F0_003AEB68 * 0.5f, 0.08f, rand_angle());
}
/* localdecomp:end func_L01_003AEB68 */

/* localdecomp:start func_L01_003AF118 */
extern void moby_set_state(u8 *, s32, s32);

extern u8 hero_position[];
extern void camera_set_distance(int, int, f32, f32);
extern void camera_set_tilt(int, f32);
extern void camera_lock_stick(int, int);
extern int point_in_shape_group(void *, int);

/* Camera zone: while the hero is inside the configured shape group, sets the follow camera's
   distance and tilt each frame and, if requested, locks the right stick's x axis, y axis or
   both. */
void camera_zone_update(u8 *moby) {
    u8 state = moby[0x20];
    CameraZoneVars *vars = *(CameraZoneVars **)(moby + 0x68);

    switch (state) {
    case 0:
        moby[0x30] = 0xFF;
        ((void (*)(void *, int, int))moby_set_state)(moby, 1, -1);
    case 1:
        if (vars->shape_group != -1 && point_in_shape_group(hero_position, vars->shape_group) != 0) {
            ((void (*)(void *, int, int))moby_set_state)(moby, 2, -1);
        }
        break;
    case 2:
        camera_set_distance(0, 0, vars->distance, 0.003f);
        camera_set_tilt(0, vars->tilt_degrees * 0.017453292f);
        if (vars->stick_lock != -1) {
            if (vars->stick_lock == 1) {
                camera_lock_stick(0, -1);
            } else if (vars->stick_lock == 2) {
                camera_lock_stick(0, 1);
            } else if (vars->stick_lock == 3) {
                camera_lock_stick(0, 2);
            }
        }
        if (point_in_shape_group(hero_position, vars->shape_group) == 0) {
            ((void (*)(void *, int, int))moby_set_state)(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003AF118 */
