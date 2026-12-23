#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/flame_enemy_update.h"

typedef struct {
    u8 pad00[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x21];
    u8 b42;
    u8 anim_seq;
    u8 pad44[0x24];
    struct FlameEnemyVars *d;
    u8 pad6C[0x29];
    u8 substate;
    u16 state_frames;
} FlameEnemyMoby;
typedef struct FlameEnemyVars {
    u8 pad00[0x44];
    u8 stream_damage;
    u8 shot_damage;
    u8 pad46[0x160 - 0x46];
    u8 a160[0xC0];
    f32 target_pos[4];
    u8 pad230[0x298 - 0x230];
    s32 i298;
    u8 pad29C[2];
    s16 h29E;
    s32 i2A0;
    s32 i2A4;
    u8 pad2A8[4];
    s32 path_index;
    u8 pad2B0[0x3B4 - 0x2B0];
    s32 i3B4;
    u8 pad3B8[0x444 - 0x3B8];
    s32 sound_slot;
    u8 pad448[4];
    s32 i44C;
    u8 pad450[4];
    s32 shot_cooldown;
    s32 i458;
} FlameEnemyVars;
typedef struct {
    u8 pad00[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *fDC;
    u8 padE0[0x20];
} Ent_0034FC78;
typedef struct {
    s32 n;
} FlameEnemyPath;
typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 i28;
    s32 i2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 i48;
} FlameEnemyCamera;
typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} FlameEnemyTextureTable;

/* localdecomp:start func_L07_0034FC78 */
/* `flame_enemy_update` (levels 07, 16). Case 3's 0x32 store goes through $a3 because sched1 issues the
   `moby_break_apart` argument moves before it: `zero_vector` is an 8-byte object, so its address is
   one `la` (adjacent lui/addiu) instead of a split %hi that took an ALU slot. The trailing stub call
   names its level-07 place: the catalogue pairs the 8-byte stub copies of levels 07 and 16 the other
   way round (level 16 calls the copy it files under func_L01_00356C90). */
#include "vu0.h"


extern u8 sound_slots_base[];
extern s32 level_current;
extern FlameEnemyPath *map_path_table_annihilation[];
extern FlameEnemyCamera annihilation_camera;
extern u8 zero_vector[8];
extern FlameEnemyTextureTable particle_texture_lists_l07;

extern void flame_enemy_upkeep(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below(s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void explosion_mini_spawn(f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 ball_damage_pushed(void *, void *, f32, f32, s32, f32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern void flame_enemy_aim_update(void *);
extern void func_L07_00351568(void *);

/* Update of the class 0x161E enemy (probably): patrols and chases along its path, sprays a
   damaging stream of particles when its target is close, otherwise lobs shots, and reacts to
   hits and death. */
void flame_enemy_update(FlameEnemyMoby *self) {
    FlameEnemyVars *vars;
    vu0_v4 joint_matrix[4];
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 group_clear;
    s32 path_index;
    s32 r;
    s32 cnt0;
    s32 cnt1;
    s32 k;
    s32 k4;
    FlameEnemyPath *path;
    u8 *sound_slot;
    u8 *particle;

    vars = self->d;
    flame_enemy_upkeep(self);
    switch (self->substate) {
    case 0:
        if (moby_substate_entered(self)) {
            vars->h29E = rand_below(30);
        }
        if (vars->i44C == -1) {
            group_clear = 1;
        } else {
            r = moby_group_count(vars->i44C, -1, 1);
            group_clear = 1;
            if (r) group_clear = 0;
        }
        if (vars->i2A0 == 1 && timer_tick_short(&vars->h29E) && group_clear) {
            if (vars->path_index != -1) {
                path = map_path_table_annihilation[vars->path_index];
                walker_set_path(self, path, path->n - 1, 0);
            }
            if (self->anim_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_set_state(self, 3, 2);
        } else if (vars->i2A4 != 0) {
            moby_set_state(self, 2, 1);
            vars->i2A4 = 0;
            if (vars->i298 < 250) {
                vars->i298 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (vars->i3B4 == 1 || vars->i2A0 == 1) {
            if (vars->path_index != -1) {
                path = map_path_table_annihilation[vars->path_index];
                walker_set_path(self, path, path->n - 1, 0);
            }
            moby_set_state(self, 3, 2);
        }
        break;
    case 2:
        if (vars->i2A0 != 1 && vars->i3B4 != 1) {
            moby_set_state(self, 2, 1);
            vars->i298 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        r = enemy_knockback_update(self, vars->a160);
        if (r & 1) {
            moby_play_sound(4, 0, self);
            explosion_mini_spawn(1.0f, self->pos, 0, 0x2D, 0x28, 0x28, 0x28, 0x2D, 1, 1, 1);
            annihilation_camera.f40 = 0.1f;
            annihilation_camera.i48 = 0x4B;
            annihilation_camera.f20 = 0.2f;
            annihilation_camera.i28 = 0x32;
            annihilation_camera.i2C = 0;
            moby_break_apart(self, 0x3FF, zero_vector, 3, 0x28, 1.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            moby_killed(self, 0, 3);
            moby_remove(self);
            return;
        }
        if (r & 2) {
            if (vars->i2A0 == 1 || vars->i3B4 == 1) {
                if (self->anim_seq != 2) {
                    moby_anim_blend(self, 2, 0, 8);
                }
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                vars->i298 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        } else {
            if (moby_state_entered(self)) {
                moby_play_sound(3, 0, self);
            }
        }
        break;
    }

    switch (self->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (moby_state_entered(self)) {
            if (vars->sound_slot == -1 || *(void **)((sound_slot = sound_slots_base + (vars->sound_slot << 7)) + 0xDC) != self || sound_slot[0xD0] == 0) {
                vars->sound_slot = moby_play_sound(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && walker_follow_path_by_index(self, path_index)) {
            if (vars->sound_slot != -1) {
                sound_slot = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby_set_state(self, 4, -1);
            path = map_path_table_annihilation[vars->path_index];
            walker_set_path(self, path, 0, path->n - 1);
        }
        if (vec_distance_xy(self->pos, vars->target_pos) < 12.0f) {
            vars->i458 = 0;
            if (self->anim_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_joint_matrix(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            vec_set_length(&v70, &v50, -0.85f);
            vec_set_length(&v80, &v50, -2.6f);
            vec_set_length(&v90, &v50, -5.0f);
            vec_set_length(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length(&vB0, &joint_matrix[1], -(rand_range(15.0f, 25.0f) * 0.0200000007f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            for (cnt0 = 0; cnt0 < 3; cnt0++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range(0.4f, 0.6f) * 210000.0f,
                                  rand_range(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k = 0; k < 3; k++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle = particle_spawn_flame(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range(0.4f, 0.6f) * 210000.0f,
                                      rand_range(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (particle != 0) {
                    particle[2] = *particle_texture_lists_l07.p5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (timer_tick(&vars->shot_cooldown)) {
                if (self->anim_seq != 1) {
                    moby_anim_blend(self, 1, 0, 8);
                }
            } else {
                if (self->anim_seq != 0) {
                    moby_anim_blend(self, 0, 0, 8);
                }
            }
            if (anim_frame_reached(self, 0.5f) && self->b42 == 1) {
                moby_point_position(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], vars->target_pos, &joint_matrix[0]);
                vec_set_length(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                moby_play_sound(5, 0, self);
                glow_shot_spawn(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->shot_damage, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
                if (level_current == 7) {
                    vars->i458++;
                    if (vars->i458 >= 10) {
                        vars->i458 = 0x4B;
                    } else {
                        vars->i458 = 0x25;
                    }
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            if (vars->sound_slot == -1 || *(void **)((sound_slot = sound_slots_base + (vars->sound_slot << 7)) + 0xDC) != self || sound_slot[0xD0] == 0) {
                vars->sound_slot = moby_play_sound(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && walker_follow_path_by_index(self, path_index)) {
            path = map_path_table_annihilation[vars->path_index];
            walker_set_path(self, path, path->n - 1, 0);
            if (vars->sound_slot != -1) {
                sound_slot = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby_set_state(self, 3, -1);
        }
        if (vec_distance_xy(self->pos, vars->target_pos) < 7.0f) {
            if (self->anim_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_joint_matrix(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            vec_set_length(&v70, &v50, -0.85f);
            vec_set_length(&v80, &v50, -2.6f);
            vec_set_length(&v90, &v50, -5.0f);
            vec_set_length(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length(&vB0, &joint_matrix[1], -(rand_range(15.0f, 25.0f) * 0.0200000007f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            for (cnt1 = 0; cnt1 < 3; cnt1++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range(0.4f, 0.6f) * 210000.0f,
                                  rand_range(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k4 = 0; k4 < 3; k4++) {
                vec_jitter(&v60, 0.1f);
                vec_jitter(&vB0, 0.02f);
                particle = particle_spawn_flame(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range(0.4f, 0.6f) * 210000.0f,
                                      rand_range(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (particle != 0) {
                    particle[2] = *particle_texture_lists_l07.p5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = sound_slots_base + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    sound_stop(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (timer_tick(&vars->shot_cooldown)) {
                if (self->anim_seq != 1) {
                    moby_anim_blend(self, 1, 0, 8);
                }
            } else {
                if (self->anim_seq != 0) {
                    moby_anim_blend(self, 0, 0, 8);
                }
            }
            if (anim_frame_reached(self, 0.5f) && self->b42 == 1) {
                moby_point_position(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], vars->target_pos, &joint_matrix[0]);
                vec_set_length(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                moby_play_sound(5, 0, self);
                glow_shot_spawn(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->shot_damage, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
            }
        }
        break;
    case 5:
        path_index = vars->path_index;
        if (path_index != -1) {
            walker_follow_path_by_index(self, path_index);
        }
        if (self->state_frames > 0xB4) {
            if (self->anim_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            moby_set_state(self, 3, -1);
        }
        break;
    }
    flame_enemy_aim_update(self);
    func_L07_00351568(self);
}
/* localdecomp:end func_L07_0034FC78 */

/* localdecomp:start func_L07_00350DD8 */
/* from rac2-decomp's func_L16_0040CD88 (store order) */
typedef int u128_00350DD8 __attribute__((mode(TI)));

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void enemy_reset_to_start(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void enemy_group_alert(void *);
extern s32 enemy_find_target(void *, s32, f32, f32, void *, s32, s32, s32, s32, f32, s32, s32, s32);

/* Common per-frame work of this enemy: sets up its pvars on the first frame, probes the ground
   when near the camera, removes it once killed, alerts its group when hit and searches for
   targets. */
void flame_enemy_upkeep(void *self) {
    u8 *moby = self;
    u8 *vars;
    f32 speed;

    vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        speed = *(f32 *)(vars + 0x440);
        *(s32 *)(vars + 0x74) = 0;
        *(s32 *)(vars + 0x9C) = 0;
        vars[0x170] = 6;
        vars[0x1A8] = 3;
        *(f32 *)(vars + 0x19C) = 0.15f;
        *(f32 *)(vars + 0x70) = 1.868f;
        *(f32 *)(vars + 0x190) = 0.5f;
        *(f32 *)(vars + 0x194) = 0.5f;
        *(f32 *)(vars + 0x78) = 0.5f;
        *(f32 *)(vars + 0x7C) = 0.5f;
        *(f32 *)(vars + 0x80) = 3.1415927f;
        *(f32 *)(vars + 0xA0) = 0.5235988f;
        walker_set_params(moby, (speed + speed) * 0.00040000002f, speed * 0.020000001f, 0.00062831858f, 0.041887905f);
        *(s32 *)(vars + 0xA8) |= 2;
        if (*(s16 *)(vars + 0x34) == 0) {
            *(s16 *)(vars + 0x34) = 1;
            *(f32 *)(vars + 0x30) = 1.0f;
        }
        vars[0x3F] = 0;
        vars[0x3E] = 1;
        vars[0x64] = 0;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.3f;
        vars[0x58] = 0x12;
        vars[0x5A] = 0x10;
        *(f32 *)(vars + 0x3B8) = *(f32 *)(moby + 0x18);
        *(u128_00350DD8 *)(vars + 0x260) = *(u128_00350DD8 *)(moby + 0x10);
        *(u128_00350DD8 *)(vars + 0x270) = *(u128_00350DD8 *)(moby + 0xF0);
        if (level_current != 0x10) {
            enemy_reset_to_start(moby);
        } else {
            moby_set_state(moby, 1, 0);
        }
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(&annihilation_camera, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (vars[0x3E] == 2) {
        moby_play_sound(4, 0, moby);
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return;
    }
    if (func_L01_00452FB0(moby, vars + 0x160, 0, 0, 0) != 0) {
        enemy_group_alert(moby);
    }
    *(s32 *)(vars + 0x2A0) = enemy_find_target(moby, *(s32 *)(vars + 0x290), *(f32 *)(vars + 0x294), 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    *(s32 *)(vars + 0x3B4) = enemy_find_target(moby, *(s32 *)(vars + 0x3B0), 0.0f, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    *(f32 *)(moby + 0x18) = *(f32 *)(vars + 0x3B8);
}
/* localdecomp:end func_L07_00350DD8 */
