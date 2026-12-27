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
#include "pvars/shared_enemies.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_camera.h"

typedef struct {
    /* 0x000 */ u8 pad[3184];
    /* 0xC70 */ int a[4];
    /* 0xC80 */ int b[4];
    /* 0xC90 */ int c[4];
    /* 0xCA0 */ int d[4];
    /* 0xCB0 */ int e[4];
    /* 0xCC0 */ int f[4];
    /* 0xCD0 */ int g[4];
} RigGroupTables;

/* localdecomp:start func_L01_003AC8C0 */
typedef struct {
    /* 0x00 */ s32 joint;
    /* 0x04 */ f32 length;
    /* 0x08 */ s32 config;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 pos;
} RigJet;
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 n;
    /* 0x4C */ RigJet *ents;
    /* 0x50 */ s32 lean_joint;
    /* 0x54 */ f32 lean_gain;
    /* 0x58 */ f32 lean_min;
    /* 0x5C */ f32 lean_max;
    /* 0x60 */ f32 lean_offset;
} RigLeanJetSettings;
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
void rig_update_lean_and_jets(struct Moby *moby, struct RiderCarrierVars *vars, void *prev_position) {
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

    settings = vars->settings;
    if (settings->lean_joint >= 0) {
        vec_sub_ba(velocity, &moby->position, prev_position);
        vec_scale(velocity, velocity, 60.0f);
        lean = vec3_dot(velocity, moby->matrix) * (1.0f / rider_carrier_max_speed) * settings->lean_gain;
        if (settings->lean_max < lean) {
            lean = settings->lean_max;
        } else if (lean < settings->lean_min) {
            lean = settings->lean_min;
        }
        lean = angle_add(lean, settings->lean_offset);
        lean = angle_sub(lean, moby->rotation.y * 1.25f);
        qzero(&vars->layer.target);
        vars->layer.target.y = lean;
        joint_layer_drive(&vars->owner->bsphere, &vars->layer, settings->lean_joint, 0.0432f, 0.43200004f);
    }
    lean = vec_distance_squared(camera_transform, &vars->owner->position);
    draw_distance = vars->owner->draw_dist;
    if ((f32)(draw_distance * draw_distance) < lean) {
        return;
    }
    if (settings->ents != 0 && settings->n != 0) {
        jet = settings->ents;
        last_joint = -1;
        for (i = 0; i < settings->n; i++) {
            if (jet->joint != last_joint) {
                moby_joint_matrix(&vars->owner->bsphere, jet->joint, joint_matrix);
                last_joint = jet->joint;
            }
            vec4_transform(jet_position, &jet->pos, joint_matrix);
            vec_scale(jet_direction, joint_matrix, jet->length);
            particle_spawn_jet(0, jet_position, jet_direction, jet->config, 1);
            jet++;
        }
    }
}
/* localdecomp:end func_L01_003AC8C0 */

/* localdecomp:start func_L01_003ACAD0 */
typedef struct {
    void (*unk_00)(void *);
    void (*unk_04)(void *);
    void (*unk_08)(void *);
    void (*unk_0C)(void *);
    void (*unk_10)(void *);
} RigClassInterface;
typedef struct {
    u8 unk_00[0x50];
    s32 unk_50;
    u8 unk_54[0xC90 - 0x54];
    s32 ids[31];
    s32 cur;
    u8 unk_D10[0xD20 - 0xD10];
    s32 unk_D20;
} RigUpdateLeanAndJetsRigSetupVars;
extern void rider_carrier_release_rider(void *, void *, s32);
extern RigClassInterface *class_vtable_get_kind0(s32, s32);
extern void moby_remove(struct Moby *);
extern void rig_setup_member(int, int, struct Moby *);
extern s32 rig_request_group_item_003ACAD0(s32, void *);
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 4");

/*
 * Sets the rig up through the class 0x19E1 interface and the classes of the moby's four member
 * groups; with apply set, it then runs one of two closing calls, depending on whether the rig is
 * destroyed. Removes the moby if its pvar word is zero.
 */
void rig_setup(struct Moby *moby, s32 apply) {
    RigUpdateLeanAndJetsRigSetupVars *vars = moby->pvar;
    RigClassInterface *iface;
    s32 i;
    s16 *member;
    u8 *member_moby;

    rider_carrier_release_rider(moby, vars, 0);
    if (vars->unk_50 != 0) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        iface->unk_00(moby);
        for (i = 0; i < 4; i++) {
            if (vars->ids[i] != -1) {
                member = moby_groups[vars->ids[i]];
                while ((vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[vars->ids[i]])) {
                    member_moby = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                    if (member_moby == 0) break;
                    rig_setup_member((s32)moby, (s32)vars, member_moby);
                    member++;
                }
                vars->cur = i;
                while ((member_moby = (u8 *)rig_request_group_item_003ACAD0(moby, vars)) != 0) {
                    iface->unk_10(member_moby);
                }
            }
        }
        if (apply) {
            if (vars->unk_D20) {
                iface->unk_04(moby);
            } else {
                iface->unk_0C(moby);
            }
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003ACAD0 */

/* localdecomp:start func_L01_003ACCD8 */
extern void rig_setup(struct Moby *a, s32 b);
extern void moby_killed(void *, s32, s32);

/* Marks the rig destroyed, reports the kill to moby_killed, calls the handler stored at
   vars+0xC48 with the body moby and runs the rig setup again. */
void rig_destroy(void *moby, struct RigRecord *vars) {
    vars->unk_D20 = 1;
    moby_killed(moby, 0, 3);
    (*(void (**)(void *))(vars->unk_C48 + 4))(vars->object);
    rig_setup(moby, 1);
}
/* localdecomp:end func_L01_003ACCD8 */

/* localdecomp:start func_L01_003ACD38 */
extern void rig_destroy(void *a, struct RigRecord *m);

extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u8 *moby_damage_record(void *);
extern s32 moby_reaction_vars(void *);
extern s32 enemy_take_hit(void *, s32, s32, s32, s32);
extern void moby_set_substate(void *, s32);
extern s32 moby_target_info(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Per-frame damage and targeting for the rig's body moby: handles hits and infection, keeps it
   in the enemy roster, looks for a target every 8 frames and copies the aim point when it has
   one. Returns 1 when the rig is destroyed or the body cannot go on, else 0. */
s32 rig_update_body(struct Moby *moby, struct RigRecord *vars) {
    u8 *damage_record;
    s32 reaction;
    s32 frame;

    if (vars->object == 0) {
        return moby->state != 1;
    }
    damage_record = moby_damage_record(vars->object);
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
    reaction = enemy_take_hit(vars->object, moby_reaction_vars(vars->object), 0, 0, 0);
    if (reaction != 0) {
        if ((u32)(reaction - 4) < 2) {
            rig_destroy(moby, vars);
            return 1;
        }
        if ((u32)(reaction - 2) < 2) {
            moby_set_substate(moby, 3);
        }
    }
    enemy_infection_update(vars->object, damage_record, moby_target_info(moby));
    if ((((*(unsigned long *)&vars->object->update_dist) & 0x104100000000UL) != 0x4100000000UL || vars->object->collision != 0) && *(f32 *)damage_record > 0.0f) {
        if (damage_record[0x2F] != 0) {
            enemy_roster_add(vars->object, 5);
        } else {
            enemy_roster_add(vars->object, 3);
        }
    }
    frame = frame_counter;
    if (((s16)moby->uid + 8) % 8 == frame % 8) {
        if (damage_record[0x2F] != 0) {
            enemy_find_target(moby, vars->zone, vars->position, 0, 0, 0, 0, 3, 0, vars->position * 0.8f, 2.0f, 0, 0);
        } else {
            enemy_find_target(moby, vars->zone, vars->position, 0, 0, 0, 1, 1, 0, vars->position * 0.8f, 2.0f, 0, 0);
        }
    }
    if (vars->unk_44 == 1) {
        vars->unk_70 = vars->unk_30;
    }
    return 0;
}
/* localdecomp:end func_L01_003ACD38 */

/* localdecomp:start func_L01_003ACFA8 */
/* Zeroes the x angle of a joint rotation and clamps its y and z angles to the limits in the
   joint's settings entry. */
void clamp_joint_angles(s32 moby, s32 vars, struct ClampJointAnglesLimits *limits, struct ClampJointAnglesRecord *angles) {
    f32 angle_y;
    f32 angle_z;
    f32 limit_y;
    f32 limit_z;

    (angles->unk_00) = 0;
    angle_y = angles->angle_y;
    limit_y = limits->limit_y_C;
    if ((limit_y < angle_y) || (limit_y = (limits->limit_y_8), (angle_y < limit_y))) {
        angles->angle_y = limit_y;
    }
    angle_z = angles->angle_z;
    limit_z = limits->limit_z_14;
    if ((limit_z < angle_z) || (limit_z = (limits->limit_z_10), (angle_z < limit_z))) {
        angles->angle_z = limit_z;
    }
}
/* localdecomp:end func_L01_003ACFA8 */

/* localdecomp:start func_L01_003AD010 */

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);
extern void joint_layer_drive_003AD010(void *, void *, s32, f32, f32);
extern void moby_set_substate_003AD010(void *, s32);
extern f32 vec_length_xy(void *);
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
void rig_aim_joints(struct Moby *moby, RigAimVars *vars) {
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
    facing = angle_add(moby->rotation.z, settings->angle);
    dir.x = fast_cos(facing);
    dir.y = fast_sin(facing);
    *(s32 *)&dir.z = 0;
    vec_rotate_by_matrix(&base_position, vars->unk_D90, moby->matrix);
    vec_add_ba(&base_position, &base_position, &moby->position);
    vec_sub_ab(&to_aim, &vars->unk_70, &base_position);
    aim_dir = to_aim;
    *(s32 *)&aim_dir.z = 0;
    vec_set_length(&aim_dir, &aim_dir, 1.0f);
    if (moby->state < 2 || vars->unk_CE0 == 0
        || (vars->unk_CEC <= 0 && (moby->behavior == 3 || vars->unk_44 != 1 || aim_dir.x * dir.x + aim_dir.y * dir.y < settings->unk_20))) {
        timer_tick(&vars->unk_C60);
        if (vars->unk_C60 < settings->unk_24) {
            vars->unk_C60 = settings->unk_24;
        }
        entry = settings->e;
        for (i = 0; i < settings->n; i++) {
            layer = &vars->ent[entry->unk_04 * 128];
            qzero(layer + 0x60);
            joint_layer_drive_003AD010(vars->moby, layer, entry->joint, 0.0432f, 0.43200004f);
            entry++;
        }
        return;
    }
    if (moby->behavior == 3) {
        timer_tick(&vars->unk_C60);
        if (vars->unk_C60 < settings->unk_24) {
            vars->unk_C60 = settings->unk_24;
        }
    } else if (timer_tick(&vars->unk_C60) != 0 && moby->behavior != 2) {
        moby_set_substate_003AD010(moby, 2);
    }
    aim_distance = vec_length_xy(&to_aim);
    if (aim_distance < settings->unk_28 * 0.5f + settings->unk_2C) {
        pullback = settings->unk_2C - aim_distance;
    } else {
        pullback = settings->unk_28 * -0.5f;
    }
    if (vars->unk_CEC > 0) {
        reach = (f32)vars->unk_CEC / (f32)vars->unk_CE0;
        reach = pullback + settings->unk_28 * (1.0f - reach);
    } else {
        reach = pullback;
    }
    vec_scale(&aim_offset, &aim_dir, reach);
    vec_add_ab(&aim_point, &aim_offset, &vars->unk_70);
    matrix_invert_rotation(body_matrix, moby->matrix);
    qzero(&angles);
    entry = settings->e;
    for (i = 0; i < settings->n; i++) {
        layer = &vars->ent[entry->unk_04 * 128];
        moby_point_position(vars->moby, entry->joint, &base_position);
        vec_sub_ab(&to_target, &aim_point, &base_position);
        angles.y = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        angles.z = fast_atan2(to_target.x, to_target.y);
        mat3_from_euler_vu0(turn_matrix, &angles);
        matrix_multiply(joint_matrix, body_matrix, turn_matrix);
        matrix_to_angles(joint_matrix, layer + 0x60);
        clamp_joint_angles_003AD010((s32)moby, (s32)vars, entry, layer + 0x60);
        joint_layer_drive_003AD010(vars->moby, layer, entry->joint, 0.0432f, 0.43200004f);
        entry++;
    }
}
/* localdecomp:end func_L01_003AD010 */

/* localdecomp:start func_L01_003AD418 */
typedef struct {
    s32 key;
    u8 unk_04[0xC];
    vu0_v4 pos;
    f32 unk_20;
    f32 unk_24;
    f32 frame;
    f32 scale;
    f32 unk_30;
    u8 unk_34[0xC];
} RigMuzzle;
typedef struct {
    u8 unk_00[0x10];
    s32 n;
    RigMuzzle *ents;
    f32 unk_18;
    u8 unk_1C[0x14];
    s32 sound;
} RigMuzzleSettings;
typedef struct {
    u8 unk_00[0x64];
    u8 *unk_64;
    RigMuzzleSettings *cfg;
    u8 unk_6C[0xC60 - 0x6C];
    s32 unk_C60;
    u8 unk_C64[0xCE0 - 0xC64];
    s32 unk_CE0;
    s32 unk_CE4;
    s32 unk_CE8;
    s32 unk_CEC;
    f32 unk_CF0;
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
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* For each muzzle in the settings whose animation frame has just passed, fires a shot from its
   joint with random spread, plays the sound and, if on screen, throws embers. When the recoil
   count runs out it sets a random cooldown before the next burst. */
void rig_fire_muzzles(struct Moby *moby, RigFireVars *vars) {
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
    camera_distance_sq = vec_distance_squared(camera_transform, vars->unk_64 + 0x10);
    draw_distance = ((struct RigFireMuzzlesRecord *)vars->unk_64)->draw_distance;
    if ((f32)(draw_distance * draw_distance) < camera_distance_sq) {
        on_screen = 0;
    }
    muzzle_entry = settings->ents;
    for (i = 0; i < settings->n; i++, muzzle_entry++) {
        if (anim_frame_reached(vars->unk_64, muzzle_entry->frame) != 0) {
            moby_joint_matrix(vars->unk_64, muzzle_entry->key, joint_matrix);
            vec4_transform(&muzzle, &muzzle_entry->pos, joint_matrix);
            vec_scale(&spread, &joint_matrix[1], rand_range(-muzzle_entry->unk_30, muzzle_entry->unk_30) * vars->unk_CF0);
            vec_add_ab(&direction, &spread, &joint_matrix[0]);
            vec_scale(&spread, &joint_matrix[2], rand_range(-muzzle_entry->unk_30, muzzle_entry->unk_30) * vars->unk_CF0 + muzzle_entry->unk_24);
            vec_add_ab(&direction, &spread, &direction);
            vec_set_length(&direction, &direction, 1.0f);
            vec_scale(&velocity, &direction, muzzle_entry->scale);
            if (((struct RigFireMuzzlesRecord *)vars->unk_64)->unk_AA == 0x1A90) {
                strip_shot_spawn(vars->unk_64, &muzzle, &velocity, settings->unk_18, 0xF01038FF, 0xF0002080);
            } else {
                projectile_spawn_trail_impact(vars->unk_64, &velocity, &muzzle, settings->unk_18);
            }
            sound = vars->cfg->sound;
            if (sound >= 0) {
                moby_play_sound(sound, 0, (s32)vars->unk_64);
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
            if (--vars->unk_CEC == 0) {
                vars->unk_CEC = -1;
                vars->unk_C60 = rand_int(vars->unk_CE4, vars->unk_CE8);
                moby_set_substate_003AD418(moby, 1);
            } else if (vars->unk_CEC < 0) {
                vars->unk_CEC = vars->unk_CE0 - 1;
            }
        }
    }
}
/* localdecomp:end func_L01_003AD418 */

/* localdecomp:start func_L01_003AD800 */

/* Switches the rig's joint pulsing on: from the off or fading-out state it starts fading in and
   plays the configured sound. */
void rig_pulse_start(s32 moby, struct RiderCarrierVars *vars) {
    s32 pulse_state = vars->pulse_state;
    s32 sound;
    if (pulse_state == 0 || pulse_state == 3) {
        vars->pulse_state = 1;
        sound = ((struct RigPulseStartSettings *)vars->settings)->sound;
        if (sound >= 0) {
            moby_play_sound(sound, 0, (s32)vars->owner);
        }
    }
}
/* localdecomp:end func_L01_003AD800 */

/* localdecomp:start func_L01_003AD850 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 sound;
} RigPulseStopVarsUnk68;

/* Switches the rig's joint pulsing off: from the fading-in or on state it starts fading out and
   plays the configured sound. */
void rig_pulse_stop(s32 moby, struct RigPulseStopVars *vars) {
    s32 sound;
    if ((u32)(vars->unk_C40 - 1) < 2) {
        vars->unk_C40 = 3;
        sound = ((RigPulseStopVarsUnk68 *)vars->unk_68)->sound;
        if (sound >= 0) {
            moby_play_sound(sound, 0, vars->moby);
        }
    }
}
/* localdecomp:end func_L01_003AD850 */

/* localdecomp:start func_L01_003AD898 */
extern f32 fast_sin_l01(f32);
extern void vec_scale_l01(void *, void *, f32);

/* Ramps the pulse blend up or down according to the pulse state, then scales each listed joint
   layer by 1 plus a time-offset wave times its amplitude, all multiplied by the blend. */
void rig_pulse_update(struct Moby *moby, struct RiderCarrierVars *vars) {
    struct RigSettings *settings = vars->settings;
    s32 i;
    s32 j;
    struct RigPulseEntry *group;
    struct RigPulseEntry *entry;
    u8 *layer;
    f32 wave;
    switch (vars->pulse_state) {
    case 0:
        break;
    case 3:
        vars->unk_CFC -= settings->unk_40;
        if (vars->unk_CFC <= 0.0f) {
            vars->pulse_state = 0;
        }
        if (vars->unk_CFC < 0.0f) {
            vars->unk_CFC = 0.0f;
        }
        break;
    case 1:
        vars->unk_CFC += settings->unk_3C;
        if (1.0f <= vars->unk_CFC) {
            vars->pulse_state = 2;
        }
        if (1.0f < vars->unk_CFC) {
            vars->unk_CFC = 1.0f;
        }
        break;
    case 2:
        break;
    }
    group = settings->group;
    for (i = 0; i < settings->unk_34; i++) {
        if (group->unk_24 != 0) {
            entry = group->unk_28;
            for (j = 0; j < group->unk_24; j++) {
                layer = (u8 *)vars->unk_A0 + (entry->unk_04 << 7);
                wave = fast_sin_l01(vars->unk_D00 + entry->unk_20);
                vec_scale_l01(layer + 0x60, &entry->unk_08[8], vars->unk_CFC * (wave * *(f32 *)&entry->unk_24 + 1.0f));
                joint_layer_drive(&vars->owner->bsphere, layer, *(s32 *)entry, 0.0432f, 0.43200004f);
                entry = (struct RigPulseEntry *)((u8 *)entry + 0x30);
            }
        }
        group = (struct RigPulseEntry *)((u8 *)group + 0x30);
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
    struct Moby *member_moby;
    s32 item;

    for (; (vars->ids[vars->cur] & 0xFF) != 0xFF && vars->ids[vars->cur] <= moby_group_total_003ADA68 && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups_003ADA68[vars->ids[vars->cur]]);
         member++) {
        member_moby = moby_array_003ADA68 + ((member[0] & 0x7FFF) << 8);
        if (member_moby == 0) {
            return 0;
        }
        if (member_moby->oclass != last_class) {
            item = (*(s32 (**)(s32))class_vtable_get_003ADA68(member_moby->oclass, 2, 12))(vars->ids[vars->cur]);
            if (item != 0) {
                return item;
            }
            last_class = member_moby->oclass;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003ADA68 */

/* localdecomp:start func_L01_003ADBE0 */
extern char *class_vtable_get(int, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
} RigUpdateLeanAndJetsIface;

/* Computes the next attach point on the body moby, hands the child moby to its class's kind-2
   interface (slot +4) with that point, the body and an angle, and advances the attach index,
   wrapping at the count. */
void rig_deploy_member(struct Moby *moby, struct RiderCarrierVars *vars, struct Moby *child) {
    vu0_v4 point;
    vu0_v4 offset;
    struct RigSettings *settings;
    struct RigDeployMemberAttach *attach;
    f32 angle;
    RigUpdateLeanAndJetsIface *iface;
    settings = vars->settings;
    attach = (u8 *)settings->group + vars->unk_CF8 * 48;
    vec_rotate_by_matrix(&offset, &attach->unk_10, moby->matrix);
    offset.x *= 0.5f;
    offset.y *= 0.5f;
    moby_point_position(&vars->owner->bsphere, attach->joint, &point);
    vec_add_ab(&point, &point, &offset);
    angle = angle_add(attach->angle, moby->rotation.z);
    iface = class_vtable_get(child->oclass, 2, 12);
    ((void (*)(u8 *, void *, void *, f32))iface->unk_04)(child, &point, &vars->owner->bsphere, angle);
    vars->unk_CF8 = (vars->unk_CF8 + 1) % settings->unk_34;
}
/* localdecomp:end func_L01_003ADBE0 */

/* localdecomp:start func_L01_003ADCE8 */
/* Calls slot +8 of the kind-2 interface of the member moby's class on it. */
void rig_setup_member(int moby, int vars, struct Moby *member)
{
    char *iface = class_vtable_get(member->oclass, 2, 12);
    (*(void (**)(char *))(iface + 8))(member);
}
/* localdecomp:end func_L01_003ADCE8 */

/* localdecomp:start func_L01_003ADD28 */
extern u8 *moby_pool_link(struct Moby *a0);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 *unk_08;
} RigUpdateLeanAndJetsLink;

/* Resets the rig: copies the four member group numbers from the linked moby's pvars and restores
   the saved position and rotation. */
void rig_reset_pose(struct Moby *moby) {
    struct RigResetPoseVars *vars = moby->pvar;
    RigUpdateLeanAndJetsLink *link = moby_pool_link(moby);
    s32 *source_ids = (((struct Moby *)link->unk_08)->pvar + 160);
    s32 *ids = (s32 *)&vars->unk_00[3216];
    s32 i;
    for (i = 0; i < 4; i++) {
        *ids++ = *source_ids++;
    }
    moby->position = vars->unk_D30;
    moby->rotation = vars->unk_D40;
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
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


/* Copies the rig settings held in moby b's pvars into moby a's, including the four per-group
   tables; the third table is reset to -1. */
void rig_copy_vars(struct Moby *moby, struct Moby *source_moby) {
    struct RigCopyVarsSourceVars *source_vars = source_moby->pvar;
    struct RigCopyVarsSourceVars *vars = moby->pvar;
    int i;

    vars->unk_D30 = source_vars->unk_D30;
    vars->unk_D40 = source_vars->unk_D40;
    vars->unk_60 = source_vars->unk_60;
    vars->unk_6C = source_vars->unk_6C;
    vars->unk_C20 = source_vars->unk_C20;
    vars->unk_C24 = source_vars->unk_C24;
    vars->unk_C28 = source_vars->unk_C28;
    vars->unk_C2C = source_vars->unk_C2C;
    vars->unk_C30 = source_vars->unk_C30;
    vars->unk_C34 = source_vars->unk_C34;
    vars->unk_C50 = source_vars->unk_C50;
    vars->unk_C54 = source_vars->unk_C54;
    vars->unk_C58 = source_vars->unk_C58;
    vars->unk_C5C = source_vars->unk_C5C;
    vars->unk_C64 = source_vars->unk_C64;
    vars->unk_C68 = source_vars->unk_C68;
    for (i = 0; i < 4; i++) {
        ((RigGroupTables *)vars)->a[i] = ((RigGroupTables *)source_vars)->a[i];
        ((RigGroupTables *)vars)->b[i] = ((RigGroupTables *)source_vars)->b[i];
        ((RigGroupTables *)vars)->c[i] = -1;
        ((RigGroupTables *)vars)->d[i] = ((RigGroupTables *)source_vars)->d[i];
        ((RigGroupTables *)vars)->e[i] = ((RigGroupTables *)source_vars)->e[i];
        ((RigGroupTables *)vars)->f[i] = ((RigGroupTables *)source_vars)->f[i];
        ((RigGroupTables *)vars)->g[i] = ((RigGroupTables *)source_vars)->g[i];
    }
    vars->unk_CE0 = source_vars->unk_CE0;
    vars->unk_CE4 = source_vars->unk_CE4;
    vars->unk_CE8 = source_vars->unk_CE8;
    vars->unk_CF0 = source_vars->unk_CF0;
    vars->unk_C4C = source_vars->unk_C4C;
}
/* localdecomp:end func_L01_003ADDC0 */

/* localdecomp:start func_L01_003ADEC8 */
extern void bomb_fly(struct Moby *);
extern void bomb_blink(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern void class_sound_play(s32, s32, struct Moby *, s32);
extern s32 bomb_blast_damage(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update of a bomb: state 1 flies and blinks, state 2 does blast damage until its timer ends and
   then removes it. It tells the parent moby whether the hero was hit (1) or not (2). */
void bomb_l01_update(struct Moby *moby) {
    struct Bomb3Vars *vars = moby->pvar;
    struct LaserRecord *parent;
    struct LaserRecord *parent_after;
    s32 state = moby->state;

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
            parent = (struct LaserRecord *)moby->parent;
            if (parent != 0 && vars->unk_24 == 0) {
                parent->unk_BC = 1;
                vars->unk_24 = 1;
            }
        }
        if (timer_tick(&vars->timer_14) != 0) {
            moby_set_state(moby, 3, -1);
            moby_remove(moby);
            parent_after = (struct LaserRecord *)moby->parent;
            if (parent_after != 0 && vars->unk_24 == 0) {
                parent_after->unk_BC = 2;
            }
        }
    }
}
/* localdecomp:end func_L01_003ADEC8 */

/* localdecomp:start func_L01_003ADFC0 */
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void bomb_explosion_effects(struct Moby *);
__asm__(".extern D_L01_001DE4A8, 4");
__asm__(".extern D_L01_001DE4AC, 4");
__asm__(".extern D_L01_001DE4A4, 4");
extern f32 bomb_pitch_spin_degrees;
extern f32 bomb_yaw_spin_degrees;
extern s32 bomb_blast_duration;

/* Moves the bomb by its velocity under gravity and spins it. When its timer runs out or its path
   hits something, it explodes and enters state 2. */
void bomb_fly(struct Moby *moby) {
    vu0_q old_position;
    struct Bomb3Vars *vars;
    f32 spin_x;
    f32 spin_y;
    f32 new_angle;
    vars = moby->pvar;
    old_position = *(vu0_q *)&moby->position;
    vec_add_ba(&moby->position, vars, &moby->position);
    spin_x = bomb_pitch_spin_degrees * 0.0174532924f * 0.0200000014f;
    vars->unk_08 -= 0.00392000005f;
    new_angle = angle_add(moby->rotation.y, spin_x);
    spin_y = bomb_yaw_spin_degrees * 0.0174532924f * 0.0200000014f;
    moby->rotation.y = new_angle;
    moby->rotation.z = angle_add(moby->rotation.z, spin_y);
    if (timer_tick(&vars->timer_14) || coll_line(&old_position, &moby->position, 0, 0, 0)) {
        bomb_explosion_effects(moby);
        vars->timer_14 = (bomb_blast_duration * 5 + 2) / 6;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L01_003ADFC0 */

/* localdecomp:start func_L01_003AE0E8 */
extern s32 colour_lerp(s32, s32, f32);
__asm__(".extern D_L01_001DE4A0, 4");
__asm__(".extern D_L01_001DE4B0, 4");
__asm__(".extern D_L01_001DE4B4, 4");
extern s32 bomb_blink_interval;
extern s32 bomb_blink_color_from;
extern s32 bomb_blink_color_to;

/*
 * Plays a sound at a fixed interval and blends the moby's color between two colors over each
 * interval, so the bomb blinks.
 */
void bomb_blink(struct Moby *moby) {
    struct Bomb3Vars *vars;

    vars = moby->pvar;
    if (timer_tick(&vars->timer_10)) {
        vars->timer_10 = (bomb_blink_interval * 5 + 2) / 6;
        class_sound_play(0, 0, moby, 6496);
    }
    moby->glow_color = colour_lerp(bomb_blink_color_from, bomb_blink_color_to,
                                      (f32)vars->timer_10 / (f32)((bomb_blink_interval * 5 + 2) / 6));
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

/* Spawns the bomb's explosion effects: debris pieces, fireballs and blast flashes, with more
   fireballs when the camera point at `camera_transform` is near and an extra flash when it is
   farther than 9 units. */
void bomb_explosion_effects(struct Moby *moby) {
    extern f32 vec_length(void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
    extern void particle_spawn_fireball(u8 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
    extern u8 *explosion_l01_dome_spawn(struct Moby *, u8 *, vu0_v4 *, s32, f32, u8, u8, u8, u8);
    vu0_v4 up_velocity;
    vu0_v4 velocity;
    vu0_v4 random_velocity;
    vu0_v4 random_vector;
    struct Bomb3Vars *vars;
    s32 i;
    s32 fireball_count;
    f32 view_distance;
    f32 near_bonus;
    f32 s;
    s32 cg, cb, ca;

    *(vu0_q *)&up_velocity = 0;
    up_velocity.z = 0.040000003f;
    vars = moby->pvar;
    for (i = 0; i < bomb_debris_count; i++) {
        *(vu0_q *)&random_velocity = 0;
        random_velocity.x = rand_range(-1.0f, 1.0f);
        random_velocity.y = rand_range(-1.0f, 1.0f);
        velocity = random_velocity;
        vec_set_length(&velocity, &velocity, rand_range(6.5f, 10.0f) * 0.020000001f);
        velocity.z = bomb_debris_up_speed * 0.020000001f;
        debris_piece_spawn(&moby->position, &velocity, rand_int(50, 75), 1, 4, 0);
    }
    vec_sub_ba(&velocity, &camera_transform, &moby->position);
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
    debris_piece_spawn(&moby->position, &random_velocity, rand_int(50, 75), 1, 4, 0);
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
            particle_spawn_fireball(&moby->position, &up_velocity, D_L01_001DE4D0, D_L01_001DE4D4, 400000.0f, a, b, 0, 0, s);
        } while (--i != 0);
    }
    if (9.0f < view_distance) {
        cb = D_L01_001DE4C8 >> 16;
        cg = D_L01_001DE4C8 >> 8;
        ca = D_L01_001DE4C8 >> 24;
        explosion_l01_dome_spawn(moby, &moby->position, &up_velocity, 0x14, 3.0f, D_L01_001DE4C8, cg, cb, ca);
    }
    cb = D_L01_001DE4C4 >> 16;
    cg = D_L01_001DE4C4 >> 8;
    ca = D_L01_001DE4C4 >> 24;
    explosion_l01_dome_spawn(moby, &moby->position, &up_velocity, 0x11, 3.0f, D_L01_001DE4C4, cg, cb, ca);
    cb = D_L01_001DE4CC >> 16;
    cg = D_L01_001DE4CC >> 8;
    ca = D_L01_001DE4CC >> 24;
    explosion_l01_dome_spawn(moby, &moby->position, &up_velocity, 0x18, 2.0f, D_L01_001DE4CC, cg, cb, ca);
    vars->unk_00 = 0;
}
/* localdecomp:end func_L01_003AE1A0 */

/* localdecomp:start func_L01_003AE5B8 */
extern f32 lerp(f32, f32, f32);
extern s32 ball_damage(u8 *, s32, struct Moby *, s32, f32);
extern void blast_damage_apply(u8 *, vu0_q *, s32 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
extern s32 ball_touched_mobys[];
extern s32 hero_moby[];
extern f32 bomb_blast_radius;
__asm__(".extern D_L01_001DE4B8, 4");
__asm__(".extern D_L01_001DE4A4, 4");

/* Deals the bomb's blast damage in a radius that grows as its timer runs down. Returns 1 if the
   hero was among the mobys touched. */
s32 bomb_blast_damage(struct Moby *moby) {
    struct BombBlastDamageVars *vars = moby->pvar;
    vu0_q centre;
    s32 hit_count, i;
    f32 radius, duration;

    duration = (f32)bomb_blast_duration;
    moby->mode_flags |= 0x41;
    radius = lerp(0.0f, bomb_blast_radius, 1.0f - (f32)(vars)->unk_14 / duration);
    hit_count = ball_damage(&moby->position, 16, moby, 0, radius);
    centre = *(vu0_q *)&moby->position;
    blast_damage_apply((u8 *)moby->parent, &centre, ball_touched_mobys, hit_count, 0, *(s32 *)&vars->unk_1C | 0x01000000, vars->type, vars->mode, 1, -1, 1.0f, 1.0f);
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
extern s32 sphere_frustum_classify(void *, f32);
extern void bolt_projectile_draw(s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *coll_hit_moby[];

/* Update of a bolt projectile: moves it by its velocity, and on hitting something other than its
   shooter, or after 240 frames, damages the area and switches to state 1, which spawns an
   explosion and removes it. */
void bolt_projectile_update(struct Moby *moby) {
    struct BoltProjectileVars *vars = moby->pvar;
    s32 hit;
    struct Moby *hit_moby;
    u8 *struck_moby;
    vu0_v4 next_position;
    u8 damage_info[0x30] __attribute__((aligned(16)));
    vu0_v4 push;
    u8 hit_damage_info[0x30] __attribute__((aligned(16)));

    vars->counter += 1;
    if (vars->counter > 0xF0) {
        ball_damage_pushed(moby, &moby->position, 1, 0, 1, 0, 0.6f, vars->damage, 0.0f);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        vec_add_ba(&next_position, &moby->position, vars);
        damage_info_fill(damage_info, moby, (s32)vars->push.w, vars->damage, vars);
        ((struct FireballDamage *)damage_info)->oclass = moby->oclass;
        moby_list_coll_on();
        hit = coll_line(&moby->position, &next_position, 0x10, (s32)moby, (s32)damage_info);
        if (hit != 0) {
            hit_moby = coll_hit_moby[0];
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            struck_moby = coll_hit_moby[0];
            if (struck_moby != 0) {
                if (struck_moby != vars->parent) {
                    push = vars->push;
                    vec_scale(&push, &push, 1.5f);
                    push.z = 1.0f;
                    push.w = 5627.9248046875f;
                    damage_info_fill(hit_damage_info, moby, (s32)vars->push.w, vars->damage, &push);
                    hit_damage_info[0x19] = 1;
                    ((struct FireballDamage *)hit_damage_info)->oclass = moby->oclass;
                    hit_damage_info[0x18] = 0;
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = vars->push;
                vec_scale(&push, &push, 3.0f);
                push.z = 1.0f;
                push.w = 5627.9248046875f;
                damage_info_fill(hit_damage_info, moby, (s32)vars->push.w, vars->damage, &push);
                hit_damage_info[0x19] = 1;
                ((struct FireballDamage *)hit_damage_info)->oclass = moby->oclass;
                hit_damage_info[0x18] = 0;
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->position = next_position;
        vec_scale(&push, vars, -0.5f);
        break;
    case 1:
        explosion_spawn(&moby->position, 0, 10, 10, 10, 10, 10, 0, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                          0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        moby_remove(moby);
        return;
    }
    vec_set_length(&next_position, vars, -2.5f);
    vec_add_ab(&next_position, &next_position, &moby->position);
    next_position.w = 3.0f;
    if (sphere_frustum_classify(&next_position, (f32)moby->draw_dist + 10.0f) >= 0) {
        draw_callback_add(bolt_projectile_draw, (s32)moby);
    }
}
/* localdecomp:end func_L01_003AE6E8 */

/* localdecomp:start func_L01_003AEA58 */
extern struct Moby *moby_spawn(s32, s32);
/* Spawns a class 0x198F bolt projectile at the position with the given velocity, damage flags
   and damage, inheriting the parent's rotation and draw settings. Returns it, or 0 if no moby
   slot is free. */
struct Moby *bolt_projectile_spawn(struct BoltProjectileParent *parent, vu0_q *velocity, vu0_q *position, s32 damage_flags, f32 damage) {
    struct Moby *moby;
    struct BoltProjectileVars *vars;
    f32 damage_flags_float;
    vu0_q start;
    moby = moby_spawn(6543, 128);
    if (moby != 0) {
        moby->update_dist = 255;
        if (parent != 0)
            moby->draw_dist = parent->draw_dist;
        else
            moby->draw_dist = 255;
        moby->state = 0;
        moby->in_view = 1;
        if (parent != 0)
            moby->light = parent->light;
        start = *position;
        do { damage_flags_float = (f32)damage_flags; } while (0);
        vars = moby->pvar;
        *(vu0_q *)&moby->position = start;
        *(vu0_q *)&vars->push = *velocity;
        vars->damage = damage;
        vars->parent = parent;
        moby->mode_flags |= 520;
        vars->push.w = damage_flags_float;
        *(s32 *)&moby->rotation.x = 0;
        *(s32 *)&moby->rotation.z = 0;
        if (parent != 0) {
            moby->rotation = parent->rotation;
            mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        }
        moby->mode_flags |= 256;
        moby->opacity = 128;
        vars->counter = 0;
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
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, f32 *, s32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);

/* Fade the two scrolling strips and their glow with distance from the camera. */
void bolt_projectile_draw(s32 context) {
    struct Moby *moby = (struct Moby *)context;
    vu0_v4 start;
    BoltStripQuad quad;
    vu0_v4 endSide;
    vu0_v4 startSide;
    vu0_v4 axis;
    vu0_v4 end;
    vu0_v4 vertex;
    vu0_v4 offsetVertex;

    struct BoltProjectile2Vars *vars;
    f32 alpha;
    f32 distance;
    f32 scroll;
    s32 i;
    s32 glowColour;
    s32 coreColour;
    s32 tint;

    vars = moby->pvar;
    distance = vec_distance(&moby->position, camera_position);
    if ((f32)moby->draw_dist < distance) {
        alpha = 1.0f - (distance - (f32)moby->draw_dist) * 10.0f;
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
    start = moby->position;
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
    fx_billboard(&moby->position, D_L01_001DE4E0_003AEB68, glowColour, 1, D_L01_001DE4F0_003AEB68, 0.08f, rand_angle());
    coreColour = colour_lerp(0x81000000, 0x80808080, alpha);
    fx_billboard(&moby->position, D_L01_001DE4E0_003AEB68, coreColour, 1, D_L01_001DE4F0_003AEB68 * 0.5f, 0.08f, rand_angle());
}
/* localdecomp:end func_L01_003AEB68 */

/* localdecomp:start func_L01_003AF118 */

extern u8 hero_position[];
extern void camera_set_distance(int, int, f32, f32);
extern void camera_set_tilt(int, f32);
extern void camera_lock_stick(int, int);
extern int point_in_shape_group(void *, int);

/* struct CameraTransform zone: while the hero is inside the configured shape group, sets the follow camera's
   distance and tilt each frame and, if requested, locks the right stick's x axis, y axis or
   both. */
void camera_zone_update(struct Moby *moby) {
    u8 state = moby->state;
    struct CameraZone2Vars *vars = moby->pvar;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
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
