#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct VidcomicL36BossSpawnView {
    u8 pad_00[0x84];
    s32 f84[2];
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
extern u8 hero[];
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void galactic_ranger_shot_expire(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 timer_tick(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_boss_body_reset(u8 *);
extern s32 vidcomic_body_piece_joint(s32);
extern void moby_point_position(u8 *, s32, u8 *);
extern void vec_scale(u8 *, u8 *, f32);
extern f32 angle_sub(f32, f32);
extern void moby_remove(u8 *);
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern s32 vidcomic_enemy_spawn(void *, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void vidcomic_boss_body_damage_update(u8 *);
/* Update of the boss's robot body, which loses pieces as it is damaged. It walks toward the
   hero, turns, attacks, summons enemies, falls apart when destroyed and reassembles from its
   pieces when triggered. */
void vidcomic_l36_boss_body_update(u8 *moby) {
    u8 *pvars;
    f32 anim_frame;
    vu0_v4 joint_pos;
    vu0_v4 step;
    u8 *step_ptr;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
    case 2:
        if (moby_state_entered(moby)) {
            if (moby[0x20] == 1) {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
                }
            } else {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_counter_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
                }
            }
        }
        *(f32 *)(moby + 0x48) = vidcomic_l36_boss_attack_anim_speed;
        anim_frame = moby_anim_frame_number(moby);
        if (!(moby[0x20] == 1 ? vidcomic_l36_boss_attack_exit_frame <= anim_frame : vidcomic_l36_boss_counter_attack_exit_frame <= anim_frame)) {
            break;
        }
        if (fabs_asm(*(f32 *)(moby + 0x10) - *(f32 *)(hero + 0x80)) > vidcomic_l36_boss_attack_range) {
            moby_set_state(moby, 3, -1);
        } else if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(moby + 0x10) < *(f32 *)(hero + 0x80)
                                           : *(f32 *)(hero + 0x80) < *(f32 *)(moby + 0x10)) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_anim_blend(moby, 8, (s32)vidcomic_l36_boss_attack_start_frame, vidcomic_l36_boss_anim_blend_ticks);
        }
        break;
    /* State 0x42 is destroyed: hidden until triggered, then reassembled. */
    case 66:
        if (moby_state_entered(moby)) {
            *(u128_t *)(pvars + 0x50) = *(u128_t *)(moby + 0x10);
            galactic_ranger_shot_expire(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            *(s32 *)(pvars + 0x78) = vidcomic_l36_boss_destroyed_frames;
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        timer_tick(pvars + 0x78);
        if (moby_is_triggered(moby)) {
            moby_set_triggered(moby, 0);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (moby[0x94] != 10) {
                *(s32 *)(pvars + 0x78) = vidcomic_l36_boss_idle_frames;
            }
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(moby + 0x10) < *(f32 *)(hero + 0x80)
                                    : *(f32 *)(hero + 0x80) < *(f32 *)(moby + 0x10)) {
            moby_set_state(moby, 10, -1);
        }
        if (timer_tick(pvars + 0x78)) {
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
        u8 *h2;
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        *(f32 *)(moby + 0x48) = vidcomic_l36_boss_walk_anim_speed_scale * vec_length(pvars + 0x60);
        if (*(s32 *)(pvars + 0x70) != 0 ? (h = hero, *(f32 *)(moby + 0x10) < *(f32 *)(h + 0x80))
                                    : (h = hero, *(f32 *)(h + 0x80) < *(f32 *)(moby + 0x10))) {
            moby_set_state(moby, 10, -1);
        }
        h2 = hero;
        if (*(f32 *)(h2 + 0x80) + vidcomic_l36_boss_attack_range < *(f32 *)(moby + 0x10)) {
            *(f32 *)(pvars + 0x60) = *(f32 *)(pvars + 0x60) - vidcomic_l36_boss_walk_acceleration;
        } else if (*(f32 *)(moby + 0x10) < *(f32 *)(h2 + 0x80) - vidcomic_l36_boss_attack_range) {
            *(f32 *)(pvars + 0x60) = *(f32 *)(pvars + 0x60) + vidcomic_l36_boss_walk_acceleration;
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
            *(s32 *)(pvars + 0x78) = vidcomic_l36_boss_reassemble_frames;
        }
        q = (u8 **)(pvars + 0x8C);
        i = 0;
        w = pvars + 0x78;
        step_ptr = (u8 *)&step;
        p = q;
        for (; i < 12; i++, p++) {
            if (*p != 0) {
                moby_point_position(moby, vidcomic_body_piece_joint(i), (u8 *)&joint_pos);
                vec_sub_ab(&step, &joint_pos, *p + 0x10);
                vec_scale(step_ptr, step_ptr, 1.0f / (f32) * (s32 *)(pvars + 0x78));
                vec_add_ab(*p + 0x10, *p + 0x10, &step);
                *(f32 *)(*p + 0xF4) = angle_sub(*(f32 *)(*p + 0xF4), *(f32 *)(*(u8 **)(*p + 0x68) + 0x58));
            }
        }
        if (timer_tick(w)) {
            h = *(u16 *)(moby + 0x34) & 0xFFBE;
            *(u16 *)(moby + 0x34) = h;
            *(u16 *)(moby + 0x34) = h | (*(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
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
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        if (moby[0x60] & 2) {
            if (moby[0x43] == 2) {
                moby_anim_blend(moby, 4, 0, vidcomic_l36_boss_anim_blend_ticks);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 9) {
                moby_anim_blend(moby, 9, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
            *(s32 *)(pvars + 0x78) = vidcomic_l36_boss_summon_interval_frames;
            *(s32 *)(pvars + 0x74) = 0;
        }
        *(f32 *)(moby + 0x48) = (moby[0x43] == 10) ? 1.0f : vidcomic_l36_boss_summon_anim_speed;
        if (timer_tick(pvars + 0x78)) {
            if (*(s32 *)(pvars + 0x74) < vidcomic_l36_boss_summon_count) {
                vidcomic_enemy_spawn(cuboid_table + (((VidcomicL36BossSpawnView *)pvars)->f84[*(s32 *)(pvars + 0x74) % 2] << 7) + 0x30, -1);
                *(s32 *)(pvars + 0x78) = vidcomic_l36_boss_summon_interval_frames;
                *(s32 *)(pvars + 0x74) = *(s32 *)(pvars + 0x74) + 1;
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] == 11) {
                moby_anim_blend(moby, 3, 0, 0);
                moby_set_state(moby, 3, -1);
            } else if (*(s32 *)(pvars + 0x74) >= vidcomic_l36_boss_summon_count) {
                moby_anim_blend(moby, 11, 0, 0);
            } else if (moby[0x43] != 10) {
                moby_anim_blend(moby, 10, 0, 0);
            }
        }
        break;
    case 8:
    case 9:
        if (moby_state_entered(moby)) {
            if (moby[0x20] == 9) {
                if (moby[0x43] != 13) {
                    moby_anim_blend(moby, 13, (s32)vidcomic_l36_boss_heavy_hit_start_frame, 0);
                }
            } else {
                if (moby[0x43] != 13) {
                    moby_anim_blend(moby, 13, (s32)vidcomic_l36_boss_light_hit_start_frame, 0);
                }
            }
        }
        *(f32 *)(moby + 0x48) = (moby[0x20] == 9) ? vidcomic_l36_boss_heavy_hit_anim_speed : vidcomic_l36_boss_light_hit_anim_speed;
        anim_frame = moby_anim_frame_number(moby);
        if (!(moby[0x20] == 9 ? vidcomic_l36_boss_heavy_hit_exit_frame <= anim_frame : vidcomic_l36_boss_light_hit_exit_frame <= anim_frame)) {
            break;
        }
        if (moby[0x20] == 9) {
            if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(hero + 0x80) < *(f32 *)(moby + 0x10)
                                        : *(f32 *)(moby + 0x10) < *(f32 *)(hero + 0x80)) {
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
            if (moby[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        if (anim_frame_reached(moby, vidcomic_l36_boss_turn_flip_frame)) {
            *(s32 *)(pvars + 0x70) = *(s32 *)(pvars + 0x70) == 0;
            if (*(s32 *)(pvars + 0x70) != 0) {
                *(f32 *)(moby + 0xF8) = vidcomic_l36_boss_yaw_negative_x;
            } else {
                *(f32 *)(moby + 0xF8) = vidcomic_l36_boss_yaw_positive_x;
            }
            moby_set_state(moby, moby[0x94], -1);
            if (moby[0x20] == 4) {
                if (moby[0x43] != 6) {
                    moby_anim_blend(moby, 6, 0, 0);
                }
            } else if (moby[0x20] == 3) {
                if (moby[0x43] != moby[0x20]) {
                    moby_anim_blend(moby, 3, 0, 0);
                }
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_anim_blend_ticks);
            }
        }
        if (moby_is_triggered(moby)) {
            moby_set_triggered(moby, 0);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    if (moby[0x20] == 4) {
        vidcomic_move_with_gravity(moby, moby + 0x10, pvars + 0x60, vidcomic_l36_boss_gravity, vidcomic_l36_boss_body_radius, vidcomic_l36_boss_max_speed, vidcomic_l36_boss_max_speed,
                          vidcomic_l36_boss_max_speed, vidcomic_l36_boss_move_damping, 0.0f, 0);
    } else {
        vidcomic_move_with_gravity(moby, moby + 0x10, pvars + 0x60, vidcomic_l36_boss_gravity, vidcomic_l36_boss_body_radius, 0.0f, 0.0f, 0.0f, vidcomic_l36_boss_move_damping,
                          0.0f, 0);
    }
    vidcomic_boss_body_damage_update(moby);
}
/* localdecomp:end func_L36_00353598 */

/* localdecomp:start func_L36_00353F58 */
__asm__(".extern D_L36_001DD908, 4");
extern f32 vidcomic_body_piece_speed_jitter;
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);
extern void moby_anim_keys(u8 *);
extern void moby_anim_advance(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(u8 *, u8 *, f32);
extern void vidcomic_body_piece_update_points(u8 *);
extern void vidcomic_body_piece_update(u8 *);
/* Spawns a loose piece of the body: a copy of the parent showing only the given mesh part, with
   the given velocity (slightly randomized) and spin. Returns it, or 0. */
u8 *vidcomic_body_piece_spawn(u8 *parent, void *velocity, s32 part, f32 spin) {
    u8 *piece;
    u8 *pvars;
    u8 *parent_pvars;
    u16 mode_bits;
    s32 mesh_mask;
    piece = moby_spawn(*(s16 *)(parent + 0xAA), 0x80);
    if (piece == 0 || parent == 0) {
        return 0;
    }
    moby_follow_parent(piece, parent);
    mat3_from_euler_vu0(piece + 0xC0, piece + 0xF0);
    *(f32 *)(piece + 0x2C) = *(f32 *)(*(u8 **)(piece + 0x24) + 0x24) * (*(f32 *)(parent + 0x2C) / *(f32 *)(*(u8 **)(parent + 0x24) + 0x24));
    refresh_moby_spatial_bounds_from_basis(piece);
    mode_bits = *(u16 *)(piece + 0x34);
    mesh_mask = 1 << part;
    *(s32 *)(piece + 0x98) = 0;
    mode_bits |= 0x100;
    mesh_mask |= 0x8000;
    mode_bits &= 0xFFDF;
    *(u8 *)(piece + 0x43) = 0;
    *(u8 *)(piece + 0x42) = 0;
    *(u16 *)(piece + 0x34) = mode_bits;
    *(u16 *)(piece + 0x7C) = mesh_mask;
    moby_anim_keys(piece);
    *(s32 *)(piece + 0x48) = 0;
    *(s32 *)(piece + 0x44) = 0;
    moby_anim_advance(piece);
    *(u128_t *)(piece + 0x10) = *(u128_t *)(parent + 0x10);
    parent_pvars = *(u8 **)(parent + 0x68);
    moby_set_colour(piece, *(u8 *)(parent_pvars + 0x44), *(u8 *)(parent_pvars + 0x45), *(u8 *)(parent_pvars + 0x46));
    pvars = *(u8 **)(piece + 0x68);
    *(u128_t *)(pvars + 0x20) = *(u128_t *)velocity;
    vec_scale(velocity, velocity, rand_range(1.0f - vidcomic_body_piece_speed_jitter, vidcomic_body_piece_speed_jitter + 1.0f));
    *(u128_t *)(pvars + 0x30) = *(u128_t *)velocity;
    *(s32 *)(pvars + 0x4C) = part;
    *(f32 *)(pvars + 0x58) = spin;
    *(s32 *)(pvars + 0x40) = 0;
    *(u16 *)(pvars + 0x44) = 0;
    *(s32 *)(pvars + 0x54) = 0;
    *(s32 *)(pvars + 0x5C) = 0;
    vidcomic_body_piece_update_points(piece);
    *(void **)(piece + 0x64) = vidcomic_body_piece_update;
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
extern void vidcomic_body_piece_physics_pair(u8 *);
extern void vidcomic_body_piece_physics(u8 *);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, f32, f32, u128_t *, s32);

typedef struct {
    u128_t pos;
    u8 pad10[0x10];
    vu0_v4 vel;
    u8 pad30[0x16];
    s16 h46;
    u8 pad48[8];
    f32 f50;
    u8 pad54[8];
    s32 i5C;
} VidcomicBodyPieceVars;

/* Update of a loose piece: fades it by distance to the hero while free, runs its physics unless
   it is being held, and lets it hurt the hero while thrown. */
void vidcomic_body_piece_update(u8 *moby) {
    VidcomicBodyPieceVars *pvars = *(VidcomicBodyPieceVars **)(moby + 0x68);
    vu0_v4 v;
    vu0_v4 w;
    u8 *ratchet;

    /* 0x5C is the piece mode: 0 free, 1 held by the boss, 2 thrown. */
    if (pvars->i5C == 0) {
        ratchet = hero;
        *(u128_t *)&v = pvars->pos;
        v.y = *(f32 *)(ratchet + 0x84);
        moby[0x23] = (vidcomic_body_piece_min_alpha + (1.0f - vidcomic_body_piece_min_alpha) *
                    (1.0f < vec_distance(ratchet + 0x80, &v) / vidcomic_body_piece_fade_distance
                         ? 1.0f
                         : vec_distance(ratchet + 0x80, &v) / vidcomic_body_piece_fade_distance)) * 128.0f;
    } else {
        moby[0x23] = 128.0f < moby[0x23] + 1.0f ? 128.0f : moby[0x23] + 1.0f;
    }
    if (pvars->i5C != 1) {
        if (pvars->h46 != 0) {
            vidcomic_body_piece_physics_pair(moby);
        } else {
            vidcomic_body_piece_physics(moby);
        }
    }
    if (pvars->i5C == 2) {
        vec_set_length(&w, &pvars->vel, 1.0f);
        vidcomic_ball_damage(moby, &w, 1, -1, vidcomic_body_piece_thrown_damage, pvars->f50, &pvars->pos, 0);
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
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    vu0_v4 vel;
    u8 pad30[0x20];
    f32 f50;
    f32 f54;
    f32 f58;
    s32 i5C;
} VidcomicBodyPieceRollVars;
extern f32 vidcomic_body_piece_bounce_min_dot;
extern f32 vidcomic_body_piece_rest_speed;
extern f32 vidcomic_body_piece_rest_slope_limit;
extern f32 vidcomic_l36_boss_gravity;
extern f32 vidcomic_body_piece_roll_spin_decay;
extern f32 vidcomic_body_piece_spin_radius_scale;
extern f32 vidcomic_body_piece_bounce_spin_scale;
extern f32 vidcomic_body_piece_restitution;
extern f32 vidcomic_body_piece_bounce_slide_scale;
extern vu0_v4 coll_contact_point_vidcomic_l36;
extern vu0_v4 D_L36_001E2660;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_l36_rotate_about_point(u8 *, f32 *, f32, f32, f32);
/* Physics of a one-point piece: falls under gravity, and on hitting something bounces and rolls,
   turning speed along the surface into spin until it comes to rest. */
void vidcomic_body_piece_physics(u8 *moby) {
    VidcomicBodyPieceRollVars *pvars = *(VidcomicBodyPieceRollVars **)(moby + 0x68);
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
    hit = coll_sphere_push(pvars, 2, moby, pvars->f50);
    vec_sub_ab(&to_contact, &coll_contact_point_vidcomic_l36, &pvars->pos);
    to_contact.y = 0.0f;
    if (hit == 0 || vec3_dot(&to_contact, &pvars->vel) < vidcomic_body_piece_bounce_min_dot) {
        if (pvars->i5C != 2) {
            pvars->vel.z = pvars->vel.z + vidcomic_l36_boss_gravity;
        }
        vec_add_ab(moby + 0x10, moby + 0x10, &pvars->vel);
        vidcomic_body_piece_update_points(moby);
        old = pvars->pos;
        moby_l36_rotate_about_point(moby, (f32 *)pvars, 0.0f, pvars->f58, 0.0f);
        vidcomic_body_piece_update_points(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(moby + 0x10, moby + 0x10, &dd);
        return;
    }
    pvars->i5C = 0;
    if (vec_length(&pvars->vel) < vidcomic_body_piece_rest_speed) {
        if (0.0f < to_contact.x * pvars->f58 && fabs_asm(to_contact.z) < vidcomic_body_piece_rest_slope_limit * fabs_asm(to_contact.x)) {
            pvars->f58 = -pvars->f58;
            return;
        }
        old = pvars->pos;
        moby_l36_rotate_about_point(moby, (f32 *)pvars, 0.0f, pvars->f58, 0.0f);
        vidcomic_body_piece_update_points(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(moby + 0x10, moby + 0x10, &dd);
        *(f32 *)(moby + 0x10) = *(f32 *)(moby + 0x10) + pvars->f58 * pvars->f50;
        v = pvars->f58;
        if (0.0f < v) {
            w = v - vidcomic_body_piece_roll_spin_decay;
            x = (w < 0.0f) ? 0.0f : w;
        } else {
            w = v + vidcomic_body_piece_roll_spin_decay;
            x = (0.0f < w) ? 0.0f : w;
        }
        pvars->f58 = x;
        pvars->f54 = pvars->f54 + 1.0f;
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
    vec_scale((u8 *)&side, (u8 *)&side, vidcomic_body_piece_spin_radius_scale * pvars->f58 * pvars->f50);
    vec_add_ab(&slide_vel, &side, &slide_vel);
    vec_scale((u8 *)&slide_vel, (u8 *)&slide_vel, 0.5f);
    pvars->f58 = vidcomic_body_piece_bounce_spin_scale * 0.5f * (pvars->f58 + vidcomic_body_piece_spin_radius_scale * vec3_dot(&axis, &slide_vel) / pvars->f50);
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
    f32 f50;
} VidcomicBodyPiecePairVars;
extern f32 vidcomic_body_piece_rest_speed;
extern f32 vidcomic_body_piece_restitution;
extern f32 vidcomic_l36_boss_gravity;
extern vu0_v4 coll_contact_point_vidcomic_l36;
typedef struct { u8 pad[0x20]; f32 x, y, z; } VidcomicL36CollResult;
extern VidcomicL36CollResult coll_result;
extern f32 hero_position_y[];
extern void vec_scale(u8 *, u8 *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_l36_rotate_about_point(u8 *, f32 *, f32, f32, f32);
/* Physics of a long piece with two end points: each end falls and bounces on its own, the
   distance between them is restored, and the moby follows their midpoint and angle. */
void vidcomic_body_piece_physics_pair(u8 *moby) {
    VidcomicBodyPiecePairVars *pvars = *(VidcomicBodyPiecePairVars **)(moby + 0x68);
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
        hit = coll_sphere_push(&pvars->pos[i], 2, moby, pvars->f50);
        vec_sub_ab(&to_contact, &coll_contact_point_vidcomic_l36, &pvars->pos[i]);
        if (hit != 0 && 0.0f < vec3_dot(&to_contact, &pvars->vel[i])) {
            if (vec_length(&pvars->vel[i]) < vidcomic_body_piece_rest_speed
                && fabs_asm(coll_result.z - pvars->pos[i].z) > fabs_asm(coll_result.x - pvars->pos[i].x)) {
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
    vec_add_ab(moby + 0x10, moby + 0x10, &d);
    moby_l36_rotate_about_point(moby, (f32 *)&new_mid, 0.0f, t - old_angle, 0.0f);
}
/* localdecomp:end func_L36_00354648 */

/* localdecomp:start func_L36_003549F0 */
extern f32 vidcomic_l36_boss_burst_speed;
__asm__(".extern D_L36_001DD87C, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern u8 *vidcomic_body_piece_spawn(u8 *, void *, s32, f32);
/* Blows the destroyed body apart: spawns pieces for parts 6 to 11, stores them in the body's
   piece list and scatters their end points away from the hit. */
void vidcomic_boss_body_burst(u8 *moby, u8 *knockback, u8 *hit) {
    u8 *pvars;
    u8 **pieces;
    u8 *piece;
    u8 *point;
    vu0_v4 v;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x80) = 0;
    pieces = (u8 **)(pvars + 0x8C);
    for (i = 6; i < 12; i++) {
        vec_set_length(&velocity, knockback, vidcomic_l36_boss_burst_speed * 0.5f);
        j = 1;
        piece = vidcomic_body_piece_spawn(moby, &velocity, i, rand_range(-0.11309733f, 0.11309733f));
        *(u8 **)((s32)pieces + (i << 2)) = piece;
        point = *(u8 **)(piece + 0x68);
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
extern f32 hero_position_y[];
extern void moby_point_position(u8 *, s32, u8 *);
extern void moby_remove(u8 *);
/* Reads the joint positions for this piece's part into its one or two points, sets its collision
   radius, and shifts it onto the hero's y plane. */
void vidcomic_body_piece_update_points(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 y_shift;
    switch (*(u32 *)(pvars + 0x4C)) {
    case 2:
        moby_point_position(moby, 0x8, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.85f;
        break;
    case 3:
        moby_point_position(moby, 0xB, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.85f;
        break;
    case 4:
        moby_point_position(moby, 0xD, pvars);
        moby_point_position(moby, 0xE, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.75f;
        break;
    case 5:
        moby_point_position(moby, 0x10, pvars);
        moby_point_position(moby, 0x11, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.75f;
        break;
    case 6:
        moby_point_position(moby, 0x3, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.8f;
        break;
    case 0:
    case 1:
    case 7:
        moby_point_position(moby, 0x4, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.6f;
        break;
    case 8:
        moby_point_position(moby, 0x5, pvars);
        moby_point_position(moby, 0x6, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.65f;
        break;
    case 9:
        moby_point_position(moby, 0x7, pvars);
        moby_point_position(moby, 0x9, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 10:
        moby_point_position(moby, 0xA, pvars);
        moby_point_position(moby, 0xC, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 11:
        moby_point_position(moby, 0xD, pvars);
        moby_point_position(moby, 0xF, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 12:
        moby_point_position(moby, 0x10, pvars);
        moby_point_position(moby, 0x12, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 13:
        moby_remove(moby);
        break;
    }
    *(f32 *)(pvars + 0x50) = vidcomic_body_piece_part_radii[*(s32 *)(pvars + 0x4C)];
    y_shift = hero_position_y[0] - *(f32 *)(pvars + 4);
    *(f32 *)(moby + 0x14) = *(f32 *)(moby + 0x14) + y_shift;
    *(f32 *)(pvars + 4) = *(f32 *)(pvars + 4) + y_shift;
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + y_shift;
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
extern f32 vidcomic_l36_boss_yaw_negative_x;
extern f32 vidcomic_l36_boss_yaw_positive_x;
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
extern u8 hero[];
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void vidcomic_boss_body_burst(u8 *, u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void vidcomic_boss_body_shed_pieces(u8 *, u8 *, f32, f32);
extern f32 moby_anim_frame_number(u8 *);
extern void moby_point_position(u8 *, s32, u8 *);
extern void vidcomic_hero_segment_damage(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
/* Handles hits on the body (health, sound, hit reaction, shedding or bursting), updates its
   loose pieces and hurts the hero with its limbs and attacks. */
void vidcomic_boss_body_damage_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    vu0_v4 push;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 b;
    f32 anim_frame;
    s32 i;
    u8 *ratchet;

    timer_tick(pvars + 0x7C);
    moby_colour_pulse_update(moby, pvars + 0x40);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        *(u8 *)(moby + 0xA8) = 0xFF;
        if (0.0f < *(f32 *)(hit + 0x2C) && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) != 0x167E
            && *(u8 *)(moby + 0x20) != 0x42 && *(u8 *)(moby + 0x20) != 0xB && *(s32 *)(pvars + 0x7C) <= 0) {
            *(s32 *)(pvars + 0x7C) = vidcomic_l36_boss_hit_cooldown_frames;
            *(f32 *)pvars = *(f32 *)pvars - *(f32 *)(hit + 0x2C);
            push = *(vu0_v4 *)(hit + 0x10);
            *(u8 *)(pvars + 0x47) = 0xFF;
            moby_hit_flash_start_front(moby, pvars + 0x40);
            if (*(f32 *)pvars <= 0.0f) {
                moby_play_sound(5, 0, moby);
                vidcomic_boss_body_burst(moby, (u8 *)&push, hit);
                moby_set_state(moby, 0x42, -1);
            } else if (*(u8 *)(moby + 0x20) != 2) {
                if (1.0f < *(f32 *)(hit + 0x2C)) {
                    moby_play_sound(6, 0, moby);
                    vec_set_length(&push, &push, vidcomic_l36_boss_heavy_hit_push);
                    if (*(u8 *)(moby + 0x20) != 2) {
                        moby_set_state(moby, 9, -1);
                    }
                } else {
                    moby_play_sound(6, 0, moby);
                    vec_set_length(&push, &push, vidcomic_l36_boss_light_hit_push);
                    if (*(u8 *)(moby + 0x20) != 2) {
                        moby_set_state(moby, 8, -1);
                    }
                }
            }
            vec_add_ab(pvars + 0x60, pvars + 0x60, &push);
            vidcomic_boss_body_shed_pieces(moby, (u8 *)&push, *(f32 *)pvars + *(f32 *)(hit + 0x2C), *(f32 *)pvars);
        } else {
            vidcomic_boss_body_shed_pieces(moby, D_L36_001D66B0, *(f32 *)pvars, *(f32 *)pvars);
        }
    }
    if (*(u8 *)(moby + 0x20) != 5) {
        for (i = 0; i < 13; i++) {
            if (((u8 **)(pvars + 0x8C))[i] != 0) {
                vidcomic_body_piece_update(((u8 **)(pvars + 0x8C))[i]);
            }
        }
    }
    if (*(s32 *)(pvars + 0x70) != 0) {
        *(f32 *)(moby + 0xF8) = vidcomic_l36_boss_yaw_negative_x;
    } else {
        *(f32 *)(moby + 0xF8) = vidcomic_l36_boss_yaw_positive_x;
    }
    ratchet = hero;
    *(f32 *)(moby + 0x14) = *(f32 *)(ratchet + 0x84);
    if (*(u8 *)(moby + 0x20) == 0x42 || *(u8 *)(moby + 0x20) == 9 || *(u8 *)(moby + 0x20) == 8) {
        return;
    }
    if (*(u8 *)(moby + 0x94) == 8 && *(u16 *)(moby + 0x96) < vidcomic_l36_boss_hit_grace_frames) {
        return;
    }
    if (*(u8 *)(moby + 0x20) == 0xB) {
        return;
    }
    vec_sub_ab(&push, ratchet + 0x80, moby + 0x10);
    vec_set_length(&push, &push, 1.0f);
    if ((u32)(*(u8 *)(moby + 0x20) - 1) < 2) {
        anim_frame = moby_anim_frame_number(moby);
        if ((vidcomic_l36_boss_first_hit_start_frame <= anim_frame && anim_frame <= vidcomic_l36_boss_first_hit_end_frame) || (vidcomic_l36_boss_second_hit_start_frame <= anim_frame && anim_frame <= vidcomic_l36_boss_second_hit_end_frame)) {
            moby_point_position(moby, 1, (u8 *)&a);
            moby_point_position(moby, 0, (u8 *)&b);
            a.z = *(f32 *)(moby + 0x18) + vidcomic_l36_boss_attack_point_height;
            vec_sub_ab(&c, &a, &b);
            vec_scale((u8 *)&c, (u8 *)&c, vidcomic_l36_boss_attack_reach_scale);
            vec_add_ab(&a, &c, &b);
            vidcomic_hero_segment_damage(moby, &push, (f32)*(u8 *)(pvars + 0x15), vidcomic_l36_boss_attack_hit_radius, 0, -1, 0, (s32)&a, 0);
        }
    }
    vidcomic_hero_segment_damage(moby, &push, (f32)*(u8 *)(pvars + 0x14), vidcomic_l36_boss_joint5_hit_radius, 5, 4, 0, 0, 0);
    vidcomic_hero_segment_damage(moby, &push, (f32)*(u8 *)(pvars + 0x14), vidcomic_l36_boss_joints13_18_hit_radius, 0xD, 0xF, 0, 0, 0);
    vidcomic_hero_segment_damage(moby, &push, (f32)*(u8 *)(pvars + 0x14), vidcomic_l36_boss_joints13_18_hit_radius, 0x10, 0x12, 0, 0, 0);
}
/* localdecomp:end func_L36_00354D88 */

/* localdecomp:start func_L36_00355210 */
extern u8 D_L36_001D66B0[8];
extern void vidcomic_boss_body_shed_pieces(u8 *, u8 *, f32, f32);
/* Resets the body to whole: all six breakable parts shown, no loose pieces, timers and velocity
   cleared. */
void vidcomic_boss_body_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 *slot;
    f32 health = *(f32 *)pvars;
    *(s32 *)(pvars + 0x80) = 0x3F;
    vidcomic_boss_body_shed_pieces(moby, D_L36_001D66B0, health, health);
    for (i = 12, slot = (s32 *)(pvars + 0xBC); i >= 0; i--) {
        *slot-- = 0;
    }
    *(s32 *)(pvars + 0x7C) = 0;
    *(s32 *)(pvars + 0x70) = 1;
    *(s32 *)(pvars + 0x74) = 0;
    *(s32 *)(pvars + 0x78) = 0;
    qzero(pvars + 0x60);
}
/* localdecomp:end func_L36_00355210 */
