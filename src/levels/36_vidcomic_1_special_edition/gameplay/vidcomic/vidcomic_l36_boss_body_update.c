#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_1_special_edition_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


typedef struct VidcomicL36BossSpawnView {
    u8 pad_00[0x84];
    s32 unk_84[2];
} VidcomicL36BossSpawnView;
/* localdecomp:start func_L36_00353598 */
__asm__(".extern D_L36_001DD7F0, 4");
__asm__(".extern D_L36_001DD7F4, 4");
__asm__(".extern D_L36_001DD810, 4");
__asm__(".extern D_L36_001DD814, 4");
__asm__(".extern D_L36_001DD818, 4");
__asm__(".extern D_L36_001DD81C, 4");
__asm__(".extern D_L36_001DD820, 4");
__asm__(".extern D_L36_001DD880, 4");
__asm__(".extern D_L36_001DD884, 4");
__asm__(".extern D_L36_001DD888, 4");
__asm__(".extern D_L36_001DD88C, 4");
__asm__(".extern D_L36_001DD890, 4");
__asm__(".extern D_L36_001DD894, 4");
__asm__(".extern D_L36_001DD8A0, 4");
__asm__(".extern D_L36_001DD8A4, 4");
__asm__(".extern D_L36_001DD8A8, 4");
__asm__(".extern D_L36_001DD8AC, 4");
__asm__(".extern D_L36_001DD8B0, 4");
__asm__(".extern D_L36_001DD8B4, 4");
__asm__(".extern D_L36_001DD8C4, 4");
__asm__(".extern D_L36_001DD8C8, 4");
__asm__(".extern D_L36_001DD8CC, 4");
__asm__(".extern D_L36_001DD8D0, 4");
__asm__(".extern D_L36_001DD8D4, 4");
__asm__(".extern D_L36_001DD8D8, 4");
__asm__(".extern D_L36_001DD8F8, 4");
__asm__(".extern D_L36_001DD8FC, 4");
__asm__(".extern D_L36_001DD900, 4");
__asm__(".extern D_L36_001DD904, 4");
extern f32 vidcomic_l36_boss_walk_acceleration;
extern s32 vidcomic_l36_boss_anim_blend_ticks;
extern f32 vidcomic_l36_boss_attack_anim_speed;
extern f32 vidcomic_l36_boss_attack_start_frame;
extern f32 vidcomic_l36_boss_attack_exit_frame;
extern f32 vidcomic_l36_boss_counter_attack_start_frame;
extern f32 vidcomic_l36_boss_counter_attack_exit_frame;
extern f32 vidcomic_l36_boss_heavy_hit_anim_speed;
extern f32 vidcomic_l36_boss_light_hit_anim_speed;
extern f32 vidcomic_l36_boss_light_hit_start_frame;
extern f32 vidcomic_l36_boss_light_hit_exit_frame;
extern f32 vidcomic_l36_boss_heavy_hit_start_frame;
extern f32 vidcomic_l36_boss_heavy_hit_exit_frame;
extern s32 vidcomic_l36_boss_reassemble_frames;
extern s32 vidcomic_l36_boss_destroyed_frames;
extern f32 vidcomic_l36_boss_yaw_negative_x;
extern f32 vidcomic_l36_boss_yaw_positive_x;
extern f32 vidcomic_l36_boss_gravity;
extern s32 vidcomic_l36_boss_idle_frames;
extern f32 vidcomic_l36_boss_body_radius;
extern f32 vidcomic_l36_boss_attack_range;
extern f32 vidcomic_l36_boss_summon_anim_speed;
extern s32 vidcomic_l36_boss_summon_count;
extern f32 vidcomic_l36_boss_summon_chance;
extern s32 vidcomic_l36_boss_summon_interval_frames;
extern f32 vidcomic_l36_boss_move_damping;
extern f32 vidcomic_l36_boss_max_speed;
extern f32 vidcomic_l36_boss_turn_flip_frame;
extern f32 vidcomic_l36_boss_walk_anim_speed_scale;
extern u8 *cuboid_table;
extern struct Hero hero;
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void galactic_ranger_shot_expire(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 timer_tick(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_boss_body_reset(struct Moby *);
extern s32 vidcomic_body_piece_joint(s32);
extern void moby_point_position(struct Moby *, s32, void *);
extern void vec_scale(u8 *, u8 *, f32);
extern f32 angle_sub(f32, f32);
extern void moby_remove(struct Moby *);
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern s32 vidcomic_enemy_spawn(void *, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void vidcomic_boss_body_damage_update(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80;
} VidcomicL36BossBodyUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 angle;
} VidcomicL36BossBodyRecordUnk68;


/* Update of the boss's robot body, which loses pieces as it is damaged. It walks toward the
   hero, turns, attacks, summons enemies, falls apart when destroyed and reassembles from its
   pieces when triggered. */
void vidcomic_l36_boss_body_update(struct Moby *moby) {
    struct VidcomicBossBodyVars *pvars;
    f32 anim_frame;
    vu0_v4 joint_pos;
    vu0_v4 step;
    u8 *step_ptr;
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
    case 2:
        if (moby_state_entered(moby)) {
            if (moby->state == 1) {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
                }
            } else {
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_counter_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
                }
            }
        }
        moby->anim_speed = vidcomic_l36_boss_attack_anim_speed;
        anim_frame = moby_anim_frame_number(moby);
        if (!(moby->state == 1 ? vidcomic_l36_boss_attack_exit_frame <= anim_frame : vidcomic_l36_boss_counter_attack_exit_frame <= anim_frame)) {
            break;
        }
        if (fabs_asm(moby->position.x - hero.pos.x) > vidcomic_l36_boss_attack_range) {
            moby_set_state(moby, 3, -1);
        } else if (pvars->unk_70 != 0 ? moby->position.x < hero.pos.x
                                           : hero.pos.x < moby->position.x) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
        }
        break;
    /* State 0x42 is destroyed: hidden until triggered, then reassembled. */
    case 66:
        if (moby_state_entered(moby)) {
            pvars->position = moby->position;
            galactic_ranger_shot_expire(moby);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->unk_78 = vidcomic_l36_boss_destroyed_frames;
        }
        moby->anim_speed = 1.0f;
        timer_tick(&pvars->unk_78);
        if (moby_is_triggered(moby)) {
            moby_set_triggered(moby, 0);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (moby->prev_state != 10) {
                pvars->unk_78 = vidcomic_l36_boss_idle_frames;
            }
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        moby->anim_speed = 1.0f;
        if (pvars->unk_70 != 0 ? moby->position.x < hero.pos.x
                                    : hero.pos.x < moby->position.x) {
            moby_set_state(moby, 10, -1);
        }
        if (timer_tick(&pvars->unk_78)) {
            if (rand_range(0.0f, 1.0f) < vidcomic_l36_boss_summon_chance) {
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 0:
        vidcomic_boss_body_reset(moby);
        moby_set_state(moby, 11, -1);
        break;
    case 4: {
        u8 *h;
        struct Hero *h2;
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        moby->anim_speed = vidcomic_l36_boss_walk_anim_speed_scale * vec_length(&pvars->velocity);
        if (pvars->unk_70 != 0 ? (h = ((u8 *)&hero), moby->position.x < ((VidcomicL36BossBodyUpdateData *)h)->unk_80)
                                    : (h = ((u8 *)&hero), ((VidcomicL36BossBodyUpdateData *)h)->unk_80 < moby->position.x)) {
            moby_set_state(moby, 10, -1);
        }
        h2 = &hero;
        if (h2->pos.x + vidcomic_l36_boss_attack_range < moby->position.x) {
            pvars->velocity.x = pvars->velocity.x - vidcomic_l36_boss_walk_acceleration;
        } else if (moby->position.x < h2->pos.x - vidcomic_l36_boss_attack_range) {
            pvars->velocity.x = pvars->velocity.x + vidcomic_l36_boss_walk_acceleration;
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Reassembly: each loose piece covers an equal share of the remaining gap every frame. */
    case 5: {
        s32 i;
        s32 j;
        u8 **q;
        u8 **p;
        u8 *w;
        u16 h;
        if (moby_state_entered(moby)) {
            pvars->unk_78 = vidcomic_l36_boss_reassemble_frames;
        }
        q = (u8 **)((u8 *)pvars + 0x8C);
        i = 0;
        w = &pvars->unk_78;
        step_ptr = (u8 *)&step;
        p = q;
        for (; i < 12; i++, p++) {
            if (*p != 0) {
                moby_point_position(moby, vidcomic_body_piece_joint(i), &joint_pos);
                vec_sub_ab(&step, &joint_pos, *p + 0x10);
                vec_scale(step_ptr, step_ptr, 1.0f / (f32) pvars->unk_78);
                vec_add_ab(*p + 0x10, *p + 0x10, &step);
                ((struct VidcomicL36BossBodyRecord *)*p)->angle = angle_sub(((struct VidcomicL36BossBodyRecord *)*p)->angle, ((VidcomicL36BossBodyRecordUnk68 *)((struct VidcomicL36BossBodyRecord *)*p)->unk_68)->angle);
            }
        }
        if (timer_tick(w)) {
            h = moby->mode_flags & 0xFFBE;
            moby->mode_flags = h;
            moby->mode_flags = h | (moby->pclass->mode_flags & 0x1000);
            moby->collision = moby->pclass->collision;
            for (j = 11, p = q; j >= 0; j--, p++) {
                if (*p != 0) {
                    moby_remove(*p);
                    *p = 0;
                }
            }
            vidcomic_boss_body_reset(moby);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        moby->anim_speed = 1.0f;
        if (moby->anim_flags & 2) {
            if (moby->cur_seq == 2) {
                moby_anim_blend(moby, 4, 0, vidcomic_l36_boss_anim_blend_ticks);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
            pvars->unk_78 = vidcomic_l36_boss_summon_interval_frames;
            pvars->unk_74 = 0;
        }
        moby->anim_speed = (moby->cur_seq == 10) ? 1.0f : vidcomic_l36_boss_summon_anim_speed;
        if (timer_tick(&pvars->unk_78)) {
            if (pvars->unk_74 < vidcomic_l36_boss_summon_count) {
                vidcomic_enemy_spawn(cuboid_table + (((VidcomicL36BossSpawnView *)pvars)->unk_84[pvars->unk_74 % 2] << 7) + 0x30, -1);
                pvars->unk_78 = vidcomic_l36_boss_summon_interval_frames;
                pvars->unk_74 = pvars->unk_74 + 1;
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq == 11) {
                moby_anim_blend(moby, 3, 0, 0);
                moby_set_state(moby, 3, -1);
            } else if (pvars->unk_74 >= vidcomic_l36_boss_summon_count) {
                moby_anim_blend(moby, 11, 0, 0);
            } else if (moby->cur_seq != 10) {
                moby_anim_blend(moby, 10, 0, 0);
            }
        }
        break;
    case 8:
    case 9:
        if (moby_state_entered(moby)) {
            if (moby->state == 9) {
                if (moby->cur_seq != 13) {
                    moby_anim_blend(moby, 13, (s32)vidcomic_l36_boss_heavy_hit_start_frame, 0);
                }
            } else {
                if (moby->cur_seq != 13) {
                    moby_anim_blend(moby, 13, (s32)vidcomic_l36_boss_light_hit_start_frame, 0);
                }
            }
        }
        moby->anim_speed = (moby->state == 9) ? vidcomic_l36_boss_heavy_hit_anim_speed : vidcomic_l36_boss_light_hit_anim_speed;
        anim_frame = moby_anim_frame_number(moby);
        if (!(moby->state == 9 ? vidcomic_l36_boss_heavy_hit_exit_frame <= anim_frame : vidcomic_l36_boss_light_hit_exit_frame <= anim_frame)) {
            break;
        }
        if (moby->state == 9) {
            if (pvars->unk_70 != 0 ? hero.pos.x < moby->position.x
                                        : moby->position.x < hero.pos.x) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        if (anim_frame_reached(moby, vidcomic_l36_boss_turn_flip_frame)) {
            pvars->unk_70 = pvars->unk_70 == 0;
            if (pvars->unk_70 != 0) {
                moby->rotation.z = vidcomic_l36_boss_yaw_negative_x;
            } else {
                moby->rotation.z = vidcomic_l36_boss_yaw_positive_x;
            }
            moby_set_state(moby, moby->prev_state, -1);
            if (moby->state == 4) {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 0);
                }
            } else if (moby->state == 3) {
                if (moby->cur_seq != moby->state) {
                    moby_anim_blend(moby, 3, 0, 0);
                }
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        if (moby_is_triggered(moby)) {
            moby_set_triggered(moby, 0);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    if (moby->state == 4) {
        vidcomic_move_with_gravity(moby, &moby->position, &pvars->velocity, vidcomic_l36_boss_gravity, vidcomic_l36_boss_body_radius, vidcomic_l36_boss_max_speed, vidcomic_l36_boss_max_speed,
                          vidcomic_l36_boss_max_speed, vidcomic_l36_boss_move_damping, 0.0f, 0);
    } else {
        vidcomic_move_with_gravity(moby, &moby->position, &pvars->velocity, vidcomic_l36_boss_gravity, vidcomic_l36_boss_body_radius, 0.0f, 0.0f, 0.0f, vidcomic_l36_boss_move_damping,
                          0.0f, 0);
    }
    vidcomic_boss_body_damage_update(moby);
}
/* localdecomp:end func_L36_00353598 */

/* localdecomp:start func_L36_00353F58 */
__asm__(".extern D_L36_001DD908, 4");
extern f32 vidcomic_body_piece_speed_jitter;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(struct Moby *);
extern void moby_anim_keys(struct Moby *);
extern void moby_anim_advance(struct Moby *);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void vidcomic_body_piece_update_points(struct Moby *);
extern void vidcomic_body_piece_update(struct Moby *);
/* Spawns a loose piece of the body: a copy of the parent showing only the given mesh part, with
   the given velocity (slightly randomized) and spin. Returns it, or 0. */
struct Moby *vidcomic_body_piece_spawn(struct Moby *parent, void *velocity, s32 part, f32 spin) {
    struct Moby *piece;
    struct VidcomicBodyPieceL36Vars *pvars;
    struct VidcomicBossBodyVars *parent_pvars;
    u16 mode_bits;
    s32 mesh_mask;
    piece = moby_spawn(parent->oclass, 0x80);
    if (piece == 0 || parent == 0) {
        return 0;
    }
    moby_follow_parent(piece, parent);
    mat3_from_euler_vu0(piece->matrix, &piece->rotation);
    piece->scale = piece->pclass->scale * (parent->scale / parent->pclass->scale);
    refresh_moby_spatial_bounds_from_basis(piece);
    mode_bits = piece->mode_flags;
    mesh_mask = 1 << part;
    piece->collision = 0;
    mode_bits |= 0x100;
    mesh_mask |= 0x8000;
    mode_bits &= 0xFFDF;
    piece->cur_seq = 0;
    piece->prev_seq = 0;
    piece->mode_flags = mode_bits;
    piece->bangles = mesh_mask;
    moby_anim_keys(piece);
    *(s32 *)&piece->anim_speed = 0;
    *(s32 *)&piece->anim_time = 0;
    moby_anim_advance(piece);
    piece->position = parent->position;
    parent_pvars = parent->pvar;
    moby_set_colour(piece, parent_pvars->pulse.from[0], parent_pvars->pulse.from[1], parent_pvars->pulse.from[2]);
    pvars = piece->pvar;
    *(vu0_q *)&pvars->unk_20 = *(vu0_q *)velocity;
    vec_scale(velocity, velocity, rand_range(1.0f - vidcomic_body_piece_speed_jitter, vidcomic_body_piece_speed_jitter + 1.0f));
    *(vu0_q *)&pvars->unk_30 = *(vu0_q *)velocity;
    pvars->part = part;
    pvars->spin = spin;
    pvars->unk_40 = 0;
    pvars->unk_44 = 0;
    pvars->unk_54 = 0;
    pvars->unk_5C = 0;
    vidcomic_body_piece_update_points(piece);
    piece->update = vidcomic_body_piece_update;
    return piece;
}
/* localdecomp:end func_L36_00353F58 */

/* localdecomp:start func_L36_003540D8 */
__asm__(".extern D_L36_001DD910, 4");
__asm__(".extern D_L36_001DD90C, 4");
__asm__(".extern D_L36_001DD914, 4");
extern f32 vidcomic_body_piece_min_alpha;
extern f32 vidcomic_body_piece_fade_distance;
extern f32 vidcomic_body_piece_thrown_damage;
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_body_piece_physics_pair(struct Moby *);
extern void vidcomic_body_piece_physics(struct Moby *);
extern void vidcomic_ball_damage(struct Moby *, void *, s32, s32, f32, f32, vu0_q *, s32);

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    vu0_v4 vel;
    u8 pad30[0x16];
    s16 unk_46;
    u8 pad48[8];
    f32 unk_50;
    u8 pad54[8];
    s32 unk_5C;
} VidcomicBodyPieceVars;

/* Update of a loose piece: fades it by distance to the hero while free, runs its physics unless
   it is being held, and lets it hurt the hero while thrown. */
void vidcomic_body_piece_update(struct Moby *moby) {
    struct VidcomicBodyPieceVars *pvars = moby->pvar;
    vu0_v4 v;
    vu0_v4 w;
    struct Hero *ratchet;

    /* 0x5C is the piece mode: 0 free, 1 held by the boss, 2 thrown. */
    if (pvars->unk_5C == 0) {
        ratchet = &hero;
        v = pvars->pos;
        v.y = ratchet->pos.y;
        moby->opacity = (vidcomic_body_piece_min_alpha + (1.0f - vidcomic_body_piece_min_alpha) *
                    (1.0f < vec_distance(&ratchet->pos, &v) / vidcomic_body_piece_fade_distance
                         ? 1.0f
                         : vec_distance(&ratchet->pos, &v) / vidcomic_body_piece_fade_distance)) * 128.0f;
    } else {
        moby->opacity = 128.0f < moby->opacity + 1.0f ? 128.0f : moby->opacity + 1.0f;
    }
    if (pvars->unk_5C != 1) {
        if (pvars->unk_46 != 0) {
            vidcomic_body_piece_physics_pair(moby);
        } else {
            vidcomic_body_piece_physics(moby);
        }
    }
    if (pvars->unk_5C == 2) {
        vec_set_length(&w, &pvars->vel, 1.0f);
        vidcomic_ball_damage(moby, &w, 1, -1, vidcomic_body_piece_thrown_damage, pvars->kind, &pvars->pos, 0);
    }
}
/* localdecomp:end func_L36_003540D8 */

/* localdecomp:start func_L36_00354288 */
__asm__(".extern D_L36_001DD918, 4");
__asm__(".extern D_L36_001DD830, 4");
__asm__(".extern D_L36_001DD924, 4");
__asm__(".extern D_L36_001DD8B0, 4");
__asm__(".extern D_L36_001DD874, 4");
__asm__(".extern D_L36_001DD928, 4");
__asm__(".extern D_L36_001DD91C, 4");
__asm__(".extern D_L36_001DD828, 4");
__asm__(".extern D_L36_001DD920, 4");
extern f32 vidcomic_body_piece_bounce_min_dot;
extern f32 vidcomic_body_piece_rest_speed;
extern f32 vidcomic_body_piece_rest_slope_limit;
extern f32 vidcomic_body_piece_roll_spin_decay;
extern f32 vidcomic_body_piece_spin_radius_scale;
extern f32 vidcomic_body_piece_bounce_spin_scale;
extern f32 vidcomic_body_piece_restitution;
extern f32 vidcomic_body_piece_bounce_slide_scale;
extern vu0_v4 coll_contact_point_vidcomic_l36;
extern vu0_v4 D_L36_001E2660;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void moby_l36_rotate_about_point(struct Moby *, f32 *, f32, f32, f32);
/* Physics of a one-point piece: falls under gravity, and on hitting something bounces and rolls,
   turning speed along the surface into spin until it comes to rest. */
void vidcomic_body_piece_physics(struct Moby *moby) {
    struct VidcomicBodyPieceVars *pvars = moby->pvar;
    vu0_v4 to_contact;
    vu0_v4 normal_vel;
    vu0_v4 slide_vel;
    vu0_v4 side;
    vu0_v4 axis;
    vu0_v4 old;
    vu0_v4 dd;
    f32 v;
    f32 w;
    f32 x;
    s32 hit;

    vidcomic_body_piece_update_points(moby);
    hit = coll_sphere_push(pvars, 2, moby, pvars->kind);
    vec_sub_ab(&to_contact, &coll_contact_point_vidcomic_l36, &pvars->pos);
    to_contact.y = 0.0f;
    if (hit == 0 || vec3_dot(&to_contact, &pvars->vel) < vidcomic_body_piece_bounce_min_dot) {
        if (pvars->unk_5C != 2) {
            pvars->vel.z = pvars->vel.z + vidcomic_l36_boss_gravity;
        }
        vec_add_ab(&moby->position, &moby->position, &pvars->vel);
        vidcomic_body_piece_update_points(moby);
        old = pvars->pos;
        moby_l36_rotate_about_point(moby, (f32 *)pvars, 0.0f, pvars->unk_58, 0.0f);
        vidcomic_body_piece_update_points(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(&moby->position, &moby->position, &dd);
        return;
    }
    pvars->unk_5C = 0;
    if (vec_length(&pvars->vel) < vidcomic_body_piece_rest_speed) {
        if (0.0f < to_contact.x * pvars->unk_58 && fabs_asm(to_contact.z) < vidcomic_body_piece_rest_slope_limit * fabs_asm(to_contact.x)) {
            pvars->unk_58 = -pvars->unk_58;
            return;
        }
        old = pvars->pos;
        moby_l36_rotate_about_point(moby, (f32 *)pvars, 0.0f, pvars->unk_58, 0.0f);
        vidcomic_body_piece_update_points(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(&moby->position, &moby->position, &dd);
        moby->position.x = moby->position.x + pvars->unk_58 * pvars->kind;
        v = pvars->unk_58;
        if (0.0f < v) {
            w = v - vidcomic_body_piece_roll_spin_decay;
            x = (w < 0.0f) ? 0.0f : w;
        } else {
            w = v + vidcomic_body_piece_roll_spin_decay;
            x = (0.0f < w) ? 0.0f : w;
        }
        pvars->unk_58 = x;
        pvars->unk_54 = pvars->unk_54 + 1.0f;
        if (fabs_asm(to_contact.x) > fabs_asm(to_contact.z) || 0.0f < to_contact.x) {
            pvars->vel.z = pvars->vel.z + vidcomic_l36_boss_gravity;
        }
        return;
    }
    vec_scale((u8 *)&normal_vel, (u8 *)&to_contact, vec3_dot(&to_contact, &pvars->vel) / vec3_dot(&to_contact, &to_contact));
    vec_sub_ab(&slide_vel, &pvars->vel, &normal_vel);
    vec3_cross(&side, &D_L36_001E2660, &normal_vel);
    vec_set_length(&side, &side, 1.0f);
    axis = side;
    vec_scale((u8 *)&side, (u8 *)&side, vidcomic_body_piece_spin_radius_scale * pvars->unk_58 * pvars->kind);
    vec_add_ab(&slide_vel, &side, &slide_vel);
    vec_scale((u8 *)&slide_vel, (u8 *)&slide_vel, 0.5f);
    pvars->unk_58 = vidcomic_body_piece_bounce_spin_scale * 0.5f * (pvars->unk_58 + vidcomic_body_piece_spin_radius_scale * vec3_dot(&axis, &slide_vel) / pvars->kind);
    vec_scale((u8 *)&normal_vel, (u8 *)&normal_vel, -vidcomic_body_piece_restitution);
    vec_scale((u8 *)&slide_vel, (u8 *)&slide_vel, vidcomic_body_piece_bounce_slide_scale);
    vec_add_ab(&pvars->vel, &normal_vel, &slide_vel);
    pvars->vel.y = 0.0f;
}
/* localdecomp:end func_L36_00354288 */

/* localdecomp:start func_L36_00354648 */
__asm__(".extern D_L36_001DD830, 4");
__asm__(".extern D_L36_001DD828, 4");
__asm__(".extern D_L36_001DD8B0, 4");
typedef struct {
    vu0_v4 pos[2];
    vu0_v4 vel[2];
    u8 pad40[0x10];
    f32 unk_50;
} VidcomicBodyPiecePairVars;
extern struct CollResult coll_result;
extern f32 hero_position_y[];
extern f32 fast_atan2(f32, f32);
/* Physics of a long piece with two end points: each end falls and bounces on its own, the
   distance between them is restored, and the moby follows their midpoint and angle. */
void vidcomic_body_piece_physics_pair(struct Moby *moby) {
    VidcomicBodyPiecePairVars *pvars = moby->pvar;
    vu0_v4 old_mid;
    vu0_v4 new_mid;
    vu0_v4 d;
    vu0_v4 to_contact;
    vu0_v4 proj;
    vu0_v4 rest;
    vu0_v4 dir;
    vu0_v4 want;
    f32 old_angle;
    f32 length;
    f32 t;
    s32 i;
    s32 hit;

    vidcomic_body_piece_update_points(moby);
    vec_add_ab(&old_mid, &pvars->pos[0], &pvars->pos[1]);
    vec_scale((u8 *)&old_mid, (u8 *)&old_mid, 0.5f);
    old_angle = fast_atan2(pvars->pos[1].z - pvars->pos[0].z, pvars->pos[1].x - pvars->pos[0].x);
    length = vec_distance(&pvars->pos[0], &pvars->pos[1]);
    for (i = 0; i < 2; i++) {
        vec_add_ab(&pvars->pos[i], &pvars->pos[i], &pvars->vel[i]);
        hit = coll_sphere_push(&pvars->pos[i], 2, moby, pvars->unk_50);
        vec_sub_ab(&to_contact, &coll_contact_point_vidcomic_l36, &pvars->pos[i]);
        if (hit != 0 && 0.0f < vec3_dot(&to_contact, &pvars->vel[i])) {
            if (vec_length(&pvars->vel[i]) < vidcomic_body_piece_rest_speed
                && fabs_asm(coll_result.pos.z - pvars->pos[i].z) > fabs_asm(coll_result.pos.x - pvars->pos[i].x)) {
                qzero(&pvars->vel[i]);
                vec_scale((u8 *)&pvars->vel[(i + 1) % 2], (u8 *)&pvars->vel[(i + 1) % 2], 0.95f);
            } else {
                t = vec3_dot(&to_contact, &pvars->vel[i]);
                vec_scale((u8 *)&proj, (u8 *)&to_contact, t / vec3_dot(&to_contact, &to_contact));
                vec_sub_ab(&rest, &pvars->vel[i], &proj);
                vec_scale((u8 *)&proj, (u8 *)&proj, -vidcomic_body_piece_restitution);
                vec_add_ab(&pvars->vel[i], &proj, &rest);
            }
        } else {
            pvars->vel[i].z = pvars->vel[i].z + vidcomic_l36_boss_gravity;
        }
    }
    if (vec_distance(&pvars->pos[0], &pvars->pos[1]) != length) {
        pvars->pos[0].y = pvars->pos[1].y = hero_position_y[0];
        vec_sub_ab(&dir, &pvars->pos[1], &pvars->pos[0]);
        vec_set_length(&want, &dir, length);
        vec_sub_ab(&d, &want, &dir);
        vec_scale((u8 *)&d, (u8 *)&d, 0.5f);
        vec_add_ab(&pvars->pos[1], &pvars->pos[1], &d);
        vec_scale((u8 *)&d, (u8 *)&d, -0.5f);
        vec_add_ab(&pvars->pos[0], &pvars->pos[0], &d);
    }
    vec_add_ab(&new_mid, &pvars->pos[0], &pvars->pos[1]);
    vec_scale((u8 *)&new_mid, (u8 *)&new_mid, 0.5f);
    t = fast_atan2(pvars->pos[1].z - pvars->pos[0].z, pvars->pos[1].x - pvars->pos[0].x);
    vec_sub_ab(&d, &new_mid, &old_mid);
    vec_add_ab(&moby->position, &moby->position, &d);
    moby_l36_rotate_about_point(moby, (f32 *)&new_mid, 0.0f, t - old_angle, 0.0f);
}
/* localdecomp:end func_L36_00354648 */

/* localdecomp:start func_L36_003549F0 */
extern f32 vidcomic_l36_boss_burst_speed;
__asm__(".extern D_L36_001DD87C, 4");
extern struct Moby *vidcomic_body_piece_spawn(struct Moby *, void *, s32, f32);
/* Blows the destroyed body apart: spawns pieces for parts 6 to 11, stores them in the body's
   piece list and scatters their end points away from the hit. */
void vidcomic_boss_body_burst(struct Moby *moby, u8 *knockback, struct VidcomicBossBodyHit *hit) {
    struct VidcomicBossBodyVars *pvars;
    u8 **pieces;
    struct Moby *piece;
    u8 *point;
    vu0_v4 v;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    pvars = moby->pvar;
    pvars->unk_80 = 0;
    pieces = (u8 **)((u8 *)pvars + 0x8C);
    for (i = 6; i < 12; i++) {
        vec_set_length(&velocity, knockback, vidcomic_l36_boss_burst_speed * 0.5f);
        j = 1;
        piece = vidcomic_body_piece_spawn(moby, &velocity, i, rand_range(-0.11309733f, 0.11309733f));
        *(u8 **)((s32)pieces + (i << 2)) = piece;
        point = piece->pvar;
        do {
            vec_sub_ab(&v, point, hit);
            vec_set_length(&v, &v, vidcomic_l36_boss_burst_speed * 0.5f);
            vec_add_ab(point + 0x20, point + 0x20, &v);
            j--;
            point += 0x10;
        } while (j >= 0);
    }
}
/* localdecomp:end func_L36_003549F0 */

/* localdecomp:start func_L36_00354B28 */
__asm__(".extern D_L36_001DD840, 8");
extern f32 vidcomic_body_piece_part_radii[2];
/* Reads the joint positions for this piece's part into its one or two points, sets its collision
   radius, and shifts it onto the hero's y plane. */
void vidcomic_body_piece_update_points(struct Moby *moby) {
    struct VidcomicBodyPieceVars *pvars = moby->pvar;
    f32 y_shift;
    switch (pvars->state) {
    case 2:
        moby_point_position(moby, 0x8, pvars);
        pvars->unk_46 = 0;
        pvars->unk_48 = 0.85f;
        break;
    case 3:
        moby_point_position(moby, 0xB, pvars);
        pvars->unk_46 = 0;
        pvars->unk_48 = 0.85f;
        break;
    case 4:
        moby_point_position(moby, 0xD, pvars);
        moby_point_position(moby, 0xE, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.75f;
        break;
    case 5:
        moby_point_position(moby, 0x10, pvars);
        moby_point_position(moby, 0x11, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.75f;
        break;
    case 6:
        moby_point_position(moby, 0x3, pvars);
        pvars->unk_46 = 0;
        pvars->unk_48 = 0.8f;
        break;
    case 0:
    case 1:
    case 7:
        moby_point_position(moby, 0x4, pvars);
        pvars->unk_46 = 0;
        pvars->unk_48 = 0.6f;
        break;
    case 8:
        moby_point_position(moby, 0x5, pvars);
        moby_point_position(moby, 0x6, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.65f;
        break;
    case 9:
        moby_point_position(moby, 0x7, pvars);
        moby_point_position(moby, 0x9, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.5f;
        break;
    case 10:
        moby_point_position(moby, 0xA, pvars);
        moby_point_position(moby, 0xC, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.5f;
        break;
    case 11:
        moby_point_position(moby, 0xD, pvars);
        moby_point_position(moby, 0xF, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.5f;
        break;
    case 12:
        moby_point_position(moby, 0x10, pvars);
        moby_point_position(moby, 0x12, &pvars->unk_10);
        pvars->unk_46 = 1;
        pvars->unk_48 = 0.5f;
        break;
    case 13:
        moby_remove(moby);
        break;
    }
    pvars->kind = vidcomic_body_piece_part_radii[((s32)pvars->state)];
    y_shift = hero_position_y[0] - pvars->pos.y;
    moby->position.y = moby->position.y + y_shift;
    pvars->pos.y = pvars->pos.y + y_shift;
    pvars->unk_10.y = pvars->unk_10.y + y_shift;
}
/* localdecomp:end func_L36_00354B28 */

/* localdecomp:start func_L36_00354D88 */
__asm__(".extern D_L36_001DD8B8, 4");
__asm__(".extern D_L36_001DD898, 4");
__asm__(".extern D_L36_001DD89C, 4");
__asm__(".extern D_L36_001DD8A8, 4");
__asm__(".extern D_L36_001DD8AC, 4");
__asm__(".extern D_L36_001DD8C0, 4");
__asm__(".extern D_L36_001DD8E0, 4");
__asm__(".extern D_L36_001DD8E4, 4");
__asm__(".extern D_L36_001DD8E8, 4");
__asm__(".extern D_L36_001DD8EC, 4");
__asm__(".extern D_L36_001DD8F0, 4");
__asm__(".extern D_L36_001DD8DC, 4");
__asm__(".extern D_L36_001DD8F4, 4");
__asm__(".extern D_L36_001DD824, 4");
__asm__(".extern D_L36_001DD8BC, 4");
extern s32 vidcomic_l36_boss_hit_cooldown_frames;
extern f32 vidcomic_l36_boss_heavy_hit_push;
extern f32 vidcomic_l36_boss_light_hit_push;
extern s32 vidcomic_l36_boss_hit_grace_frames;
extern f32 vidcomic_l36_boss_first_hit_start_frame;
extern f32 vidcomic_l36_boss_first_hit_end_frame;
extern f32 vidcomic_l36_boss_second_hit_start_frame;
extern f32 vidcomic_l36_boss_second_hit_end_frame;
extern f32 vidcomic_l36_boss_attack_point_height;
extern f32 vidcomic_l36_boss_attack_reach_scale;
extern f32 vidcomic_l36_boss_attack_hit_radius;
extern f32 vidcomic_l36_boss_joint5_hit_radius;
extern f32 vidcomic_l36_boss_joints13_18_hit_radius;
extern u8 D_L36_001D66B0[8];
extern void moby_colour_pulse_update(void *, void *);
extern struct VidcomicBossBodyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void vidcomic_boss_body_burst(struct Moby *, u8 *, struct VidcomicBossBodyHit *);
extern void vidcomic_boss_body_shed_pieces(struct Moby *, u8 *, f32, f32);
extern void vidcomic_hero_segment_damage(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
/* Handles hits on the body (health, sound, hit reaction, shedding or bursting), updates its
   loose pieces and hurts the hero with its limbs and attacks. */
void vidcomic_boss_body_damage_update(struct Moby *moby) {
    struct VidcomicBossBodyVars *pvars = moby->pvar;
    struct VidcomicBossBodyHit *hit;
    vu0_v4 push;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 b;
    f32 anim_frame;
    s32 i;
    struct Hero *ratchet;

    timer_tick(&pvars->unk_7C);
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        if (0.0f < hit->unk_2C && ((struct Moby *)*(u8 **)hit->unk_20)->oclass != 0x167E
            && moby->state != 0x42 && moby->state != 0xB && pvars->unk_7C <= 0) {
            pvars->unk_7C = vidcomic_l36_boss_hit_cooldown_frames;
            pvars->health = pvars->health - hit->unk_2C;
            push = hit->push;
            pvars->pulse.to[0] = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            if (pvars->health <= 0.0f) {
                moby_play_sound(5, 0, moby);
                vidcomic_boss_body_burst(moby, (u8 *)&push, hit);
                moby_set_state(moby, 0x42, -1);
            } else if (moby->state != 2) {
                if (1.0f < hit->unk_2C) {
                    moby_play_sound(6, 0, moby);
                    vec_set_length(&push, &push, vidcomic_l36_boss_heavy_hit_push);
                    if (moby->state != 2) {
                        moby_set_state(moby, 9, -1);
                    }
                } else {
                    moby_play_sound(6, 0, moby);
                    vec_set_length(&push, &push, vidcomic_l36_boss_light_hit_push);
                    if (moby->state != 2) {
                        moby_set_state(moby, 8, -1);
                    }
                }
            }
            vec_add_ab(&pvars->velocity, &pvars->velocity, &push);
            vidcomic_boss_body_shed_pieces(moby, (u8 *)&push, pvars->health + hit->unk_2C, pvars->health);
        } else {
            vidcomic_boss_body_shed_pieces(moby, D_L36_001D66B0, pvars->health, pvars->health);
        }
    }
    if (moby->state != 5) {
        for (i = 0; i < 13; i++) {
            if (((u8 **)((u8 *)pvars + 0x8C))[i] != 0) {
                vidcomic_body_piece_update(((u8 **)((u8 *)pvars + 0x8C))[i]);
            }
        }
    }
    if (pvars->unk_70 != 0) {
        moby->rotation.z = vidcomic_l36_boss_yaw_negative_x;
    } else {
        moby->rotation.z = vidcomic_l36_boss_yaw_positive_x;
    }
    ratchet = &hero;
    moby->position.y = ratchet->pos.y;
    if (moby->state == 0x42 || moby->state == 9 || moby->state == 8) {
        return;
    }
    if (moby->prev_state == 8 && moby->state_time < vidcomic_l36_boss_hit_grace_frames) {
        return;
    }
    if (moby->state == 0xB) {
        return;
    }
    vec_sub_ab(&push, &ratchet->pos, &moby->position);
    vec_set_length(&push, &push, 1.0f);
    if ((u32)(moby->state - 1) < 2) {
        anim_frame = moby_anim_frame_number(moby);
        if ((vidcomic_l36_boss_first_hit_start_frame <= anim_frame && anim_frame <= vidcomic_l36_boss_first_hit_end_frame) || (vidcomic_l36_boss_second_hit_start_frame <= anim_frame && anim_frame <= vidcomic_l36_boss_second_hit_end_frame)) {
            moby_point_position(moby, 1, (u8 *)&a);
            moby_point_position(moby, 0, (u8 *)&b);
            a.z = moby->position.z + vidcomic_l36_boss_attack_point_height;
            vec_sub_ab(&c, &a, &b);
            vec_scale((u8 *)&c, (u8 *)&c, vidcomic_l36_boss_attack_reach_scale);
            vec_add_ab(&a, &c, &b);
            vidcomic_hero_segment_damage(moby, &push, (f32)pvars->damage2, vidcomic_l36_boss_attack_hit_radius, 0, -1, 0, (s32)&a, 0);
        }
    }
    vidcomic_hero_segment_damage(moby, &push, (f32)pvars->damage, vidcomic_l36_boss_joint5_hit_radius, 5, 4, 0, 0, 0);
    vidcomic_hero_segment_damage(moby, &push, (f32)pvars->damage, vidcomic_l36_boss_joints13_18_hit_radius, 0xD, 0xF, 0, 0, 0);
    vidcomic_hero_segment_damage(moby, &push, (f32)pvars->damage, vidcomic_l36_boss_joints13_18_hit_radius, 0x10, 0x12, 0, 0, 0);
}
/* localdecomp:end func_L36_00354D88 */

/* localdecomp:start func_L36_00355210 */
/* Resets the body to whole: all six breakable parts shown, no loose pieces, timers and velocity
   cleared. */
void vidcomic_boss_body_reset(struct Moby *moby) {
    struct VidcomicBossBodyVars *pvars = moby->pvar;
    s32 i;
    s32 *slot;
    f32 health = pvars->health;
    pvars->unk_80 = 0x3F;
    vidcomic_boss_body_shed_pieces(moby, D_L36_001D66B0, health, health);
    for (i = 12, slot = (s32 *)((u8 *)pvars + 0xBC); i >= 0; i--) {
        *slot-- = 0;
    }
    pvars->unk_7C = 0;
    pvars->unk_70 = 1;
    pvars->unk_74 = 0;
    pvars->unk_78 = 0;
    qzero(&pvars->velocity);
}
/* localdecomp:end func_L36_00355210 */
