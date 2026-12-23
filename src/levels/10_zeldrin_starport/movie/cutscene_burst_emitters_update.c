#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_003B5B48 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;     /* 0x00 */
    vu0_v4 vel;     /* 0x10 */
    s32 life;       /* 0x20 */
    s32 delay;      /* 0x24 */
    s32 pad28[2];
} CutsceneBurstEmitter;

typedef struct {
    f32 x, y, z;
    u8 padC[0x10];
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
} Mark_003B5B48;

extern f32 D_L10_001DEC58;
__asm__(".extern D_L10_001DEC58, 16");
typedef struct { u8 pad[0x34]; s32 state; } CutsceneScene;
extern CutsceneScene cutscene_scene;
extern Mark_003B5B48 *D_L10_001E0154;
extern Mark_003B5B48 *D_L10_001E0158;
extern u8 D_L10_0023A300[];
typedef struct { u8 pad[0x184]; u8 *p184; } S_21EB98;
extern S_21EB98 particle_texture_lists_zeldrin;
extern CutsceneBurstEmitter cutscene_burst_emitters[4];
extern s32 cutscene_burst_box_center;
extern s32 cutscene_burst_box_extent;

/* Copies all 16 bytes of the vector s to d with one quadword load and store. */
static __inline__ void vcopy_3B5B48(vu0_v4 *d, vu0_v4 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Cutscene effect. On frame 1 it takes the bounding box of the matching point records and sets
   up four emitters along its x extent; from frame 59 each emitter repeatedly bursts into sparks
   and debris with a sound. It also ramps the value at D_L10_001DEC58 up and back down around
   frames 329 to 343. */
void cutscene_burst_emitters_update(void *moby) {
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec_jitter(void *, f32);
    extern s32 class_sound_play(s32, s32, void *, s32);
    s32 cutscene_frame;
    s32 i;

    cutscene_frame = cutscene_scene.state;
    if (cutscene_frame == 1) {
        vu0_v4 box_min;
        vu0_v4 box_max;
        vu0_v4 point;
        vu0_v4 center;
        vu0_v4 extent;
        Mark_003B5B48 *mark;
        s32 mark_count;

        mark_count = 0;
        for (mark = D_L10_001E0154; mark < D_L10_001E0158; mark++) {
            mark->b1C = 0xFF;
            if (D_L10_0023A300[0x1834] == mark->b1D) {
                mark_count++;
            }
        }
        box_max.z = box_max.y = box_max.x = -9999.0f;
        box_min.z = box_min.y = box_min.x = 9999.0f;
        if (mark_count != 0) {
            Mark_003B5B48 *member;
            for (member = D_L10_001E0154; member < D_L10_001E0158; member++) {
                if (D_L10_0023A300[0x1834] == member->b1D) {
                    point.x = member->x;
                    point.y = member->y;
                    point.z = member->z;
                    if (point.x > box_max.x) box_max.x = point.x;
                    if (point.y > box_max.y) box_max.y = point.y;
                    if (point.z > box_max.z) box_max.z = point.z;
                    if (point.x < box_min.x) box_min.x = point.x;
                    if (point.y < box_min.y) box_min.y = point.y;
                    if (point.z < box_min.z) box_min.z = point.z;
                }
            }
        }
        center = box_max;
        extent = box_max;
        center.x = box_min.x;
        vec_sub_ab(&cutscene_burst_box_extent, &extent, &center);
        center.y = (box_max.y + box_min.y) * 0.5f;
        center.z = (box_max.z + box_min.z) * 0.5f;
        *(vu0_v4 *)&cutscene_burst_box_center = center;
        for (i = 0; i < 4; i++) {
            cutscene_burst_emitters[i].life = 0;
            cutscene_burst_emitters[i].delay = 0;
        }
    } else if ((u32)(cutscene_frame - 0x149) < 5) {
        D_L10_001DEC58 = (f32)(cutscene_frame - 0x149) / 5.0f;
    } else if ((u32)(cutscene_frame - 0x14E) < 10) {
        D_L10_001DEC58 = (f32)(0x157 - cutscene_frame) / 10.0f;
        if (1.0f < D_L10_001DEC58) {
            D_L10_001DEC58 = 1.0f;
        }
    }
    if (cutscene_scene.state < 0x3B) {
        return;
    }
    for (i = 0; i < 4; i++) {
                vu0_v4 position;
        vu0_v4 velocity;
        u8 *particle;

        if (cutscene_burst_emitters[i].life == 0 && cutscene_burst_emitters[i].delay == 0) {
            s32 spark_count;
            s32 k;
            f32 speed_scale;
            f32 kick_length, kick_angle;

            cutscene_burst_emitters[i].life = rand_int(20, 25);
            cutscene_burst_emitters[i].delay = rand_int(10, 5);
            vec_scale(&position, &cutscene_burst_box_extent, rand_range(0.0f, 1.8f));
            vec_add_ba(&cutscene_burst_emitters[i].pos, &cutscene_burst_box_center, &position);
            qzero(&cutscene_burst_emitters[i].vel);
            kick_length = rand_range(25.0f, 30.0f);
            kick_angle = rand_range(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles(&cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].vel, kick_length, kick_angle, rand_range(-3.1415927f, 3.1415927f));
            cutscene_burst_emitters[i].vel.x = 0.0f;
            vec_add_ab(&cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].vel);
            vec_set_length(&cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].vel, rand_range(4.0f, 6.0f));
            spark_count = rand_int(20, 30);
            speed_scale = rand_range(0.0f, 0.25f);
            for (k = 0; k < spark_count; k++) {
                s32 lifetime;
                f32 start_size, end_size, distance, angle;

                lifetime = (rand_int(90, 120) * 5 + 2) / 6;
                start_size = rand_range(15.0f, 18.0f);
                end_size = start_size + start_size;
                vcopy_3B5B48(&position, &cutscene_burst_emitters[i].pos);
                distance = rand_range(10.0f, 14.0f);
                angle = rand_range(-3.1415927f, 3.1415927f);
                vec_add_dir_from_angles(&position, &position, distance, angle, rand_range(-3.1415927f, 3.1415927f));
                vec_sub_ab(&velocity, &position, &cutscene_burst_emitters[i].pos);
                vec_set_length(&velocity, &velocity, speed_scale);
                velocity.z += rand_range(0.0f, 0.2f);
                particle = particle_spawn_spinning_sprite(&position, &velocity, lifetime, rand_int(-1, 1), 0x7F407FFF, 0x1020FF,
                                        start_size * 210000.0f, end_size * 210000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle[9] = 0xF2;
                    particle[2] = particle_texture_lists_zeldrin.p184[3];
                    if (rand_below(2) == 0) {
                        particle[3] = 0x44;
                    }
                }
                if (rand_below(2) == 0) {
                    s32 lt2, sprite_lifetime;

                    vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f));
                    lt2 = rand_range_signed(2.0f, 5.0f);
                    sprite_lifetime = (rand_int(40, 65) * 5 + 2) / 6;
                    particle = particle_spawn_sprite(&position, &velocity, sprite_lifetime, 0x7F407FFF, lt2, 0x7F, 0x7F,
                                            rand_range(2.0f, 5.0f) * 210000.0f, 0.0f, 0.0f, 1);
                    if (particle != 0) {
                        particle[9] = 0xF2;
                        if (rand_below(2) == 0) {
                            particle[3] = 0x44;
                        }
                    }
                }
            }
            class_sound_play(0, 0, moby, 0x1F7B);
        } else if (cutscene_burst_emitters[i].life > 0) {
            cutscene_burst_emitters[i].life--;
            if (cutscene_burst_emitters[i].life >= 11) {
                s32 lifetime;
                f32 start_size, end_size, fade;

                position = cutscene_burst_emitters[i].pos;
                qzero(&velocity);
                vec_jitter(&velocity, 0.15f);
                velocity.z += rand_range(0.0f, 0.2f);
                lifetime = (rand_int(50, 70) * 5 + 2) / 6;
                start_size = rand_range(16.0f, 20.0f);
                end_size = start_size + start_size;
                fade = (f32)cutscene_burst_emitters[i].life / 20.0f * 0.8f + 0.2f;
                start_size *= fade;
                end_size *= fade;
                particle = particle_spawn_spinning_sprite(&position, &velocity, lifetime, rand_int(-1, 1), 0x7F407FFF, 0x1020FF,
                                        start_size * 210000.0f, end_size * 210000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle[9] = 0xF2;
                    particle[2] = particle_texture_lists_zeldrin.p184[3];
                    if (rand_below(2) == 0) {
                        particle[3] = 0x44;
                    }
                }
                vec_add_ab(&cutscene_burst_emitters[i].pos, &cutscene_burst_emitters[i].vel, &cutscene_burst_emitters[i].pos);
            }
        } else {
            cutscene_burst_emitters[i].delay--;
        }
    }
}
/* localdecomp:end func_L10_003B5B48 */

/* localdecomp:start func_L10_003B64C8 */
typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; long d[0x20]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x1000]; s8 c[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 u[0x400]; f32 f[0x400]; void *p[0x400]; long d[0x200]; u128_t q[0x100]; } Pv;
typedef union G_ { u8 b[0x4000]; s8 c[0x4000]; s16 h[0x2000]; u16 uh[0x2000]; s32 i[0x1000]; u32 u[0x1000]; f32 f[0x1000]; void *p[0x1000]; long d[0x800]; u128_t q[0x400]; } G;
typedef union { f32 f[4]; s32 i[4]; s8 c[16]; u8 b[16]; s16 h[8]; u16 uh[8]; u128_t q; } __attribute__((aligned(16))) U16;
extern s32 *level_splines[];
extern f32 armed_walker_grow_step;
__asm__(".extern D_L10_001DE75C, 4");
extern f32 armed_walker_jump_takeoff_frame;
__asm__(".extern D_L10_001DE764, 4");
extern f32 armed_walker_jump_apex_frame;
__asm__(".extern D_L10_001DE768, 4");
extern f32 armed_walker_jump_land_frame;
__asm__(".extern D_L10_001DE76C, 4");
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void game_spring(void *, f32, void *, f32, f32, f32);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void spawn_lobbed_projectile(void *, void *, void *, f32);
extern s32 armed_walker_common_update(u8 *);
extern void armed_walker_remove_weapon(void *, s32);
extern void armed_walker_tick(u8 *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern s32 armed_walker_has_line_of_fire(void *);
#include "vu0.h"
/* Update for an enemy that carries a separate weapon moby. After the shared health and damage
   pass it runs idle reactions by animation group, then its state machine: aiming and lobbing
   shots at the target, following spline paths, growing in and leaping into place, and walking
   back to its spot. */
void armed_walker_update(Mo *moby) {
    U16 muzzle;
    U16 shot_velocity;
    f32 ground_z;
    f32 new_grow;
    f32 grow;
    f32 first_distance;
    f32 start_distance;
    void *temp_16_3;
    s32 *temp_16_6;
    s32 *temp_17_11;
    s32 *temp_17_3;
    s32 *temp_17_4;
    s32 *temp_17_5;
    s32 *temp_17_6;
    s32 temp_2_10;
    s32 temp_2_3;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 temp_3_2;
    s32 temp_3_3;
    s32 temp_5;
    void *temp_16;
    void *temp_16_10;
    void *temp_16_11;
    void *temp_16_12;
    void *temp_16_13;
    void *temp_16_14;
    void *temp_16_16;
    void *temp_16_17;
    void *temp_16_18;
    void *temp_16_19;
    void *temp_16_22;
    void *temp_16_2;
    void *temp_16_4;
    void *temp_16_5;
    void *temp_16_7;
    void *temp_16_8;
    void *temp_17_2;
    void *temp_17_7;
    void *temp_17_8;
    void *temp_17_9;
    Pv *pvars;
    void *temp_2_8;
    void *temp_2_9;
    void *temp_3_4;
    void *temp_4_3;
    void *temp_4_4;
    void *temp_4_5;
    void *temp_4_6;
    void *temp_4_7;
    void *temp_4_8;
    void *temp_4_9;
    void *waypoint;
    void *var_21;
    void *var_21_2;

    pvars = moby->p[0x68/4];
    if ((pvars->i[0x33C/4] != 0) && (moby->b[0x20] == 0x1D)) {
        return;
    }
    if (armed_walker_common_update(moby->b) != 0) {
        return;
    }
    switch (moby->b[0x95]) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->h[0x2D6/2] = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->h[0x234/2] == 1) {
                armed_walker_anim_blend(moby, 6, 0, 8);
                moby_set_state(moby, 9, 2);
                temp_3_2 = pvars->i[0x310/4];
                if (temp_3_2 != -1) {
                    moby_set_state(moby, 0xC, 2);
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    if (pvars->i[0x320/4] != 0) {
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                        if (moby->b[0x43] != 6) {
                            moby_anim_blend(moby->b, 6, 0, 8);
                        }
                        moby_set_state(moby, 0x11, -1);
                    }
                } else if (pvars->i[0x314/4] != temp_3_2) {
                    moby_set_state(moby, 0xD, 2);
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    if (pvars->i[0x320/4] != 0) {
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                        if (moby->b[0x43] != 6) {
                            moby_anim_blend(moby->b, 6, 0, 8);
                        }
                        moby_set_state(moby, 0xF, -1);
                    }
                }
                if (pvars->i[0x328/4] != 0) {
                    moby_set_state(moby, 0xE, -1);
                    armed_walker_anim_blend(moby, 0xD, 0, 2);
                    moby_anim_blend(pvars->p[0x2DC/4], 2, 0, 8);
                    if (pvars->i[0x320/4] != 0) {
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                        moby_set_state(moby, 0x10, -1);
                    }
                    if (pvars->i[0x310/4] != -1) {
                        moby_anim_blend(pvars->p[0x2DC/4], 2, 0, 8);
                        moby_set_state(moby, 0x10, -1);
                    }
                }
        } else if ((pvars->i[0x2D8/4] != 0) && (timer_tick_short(pvars->b + 0x2D6) != 0)) {
            pvars->i[0x2D8/4] = 0;
            if (pvars->i[0x2D0/4] < 0xFA) {
                pvars->i[0x2D0/4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234/2] == 1) {
            moby_set_state(moby, 9, 2);
        } else if (pvars->i[0x2D0/4] == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if ((pvars->h[0x234/2] != 1) && (moby->b[0x20] != 0x10) && (moby->b[0x20] != 0xE)) {
            armed_walker_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 2, 1);
            pvars->i[0x2D0/4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
            s32 r = enemy_knockback_update(moby, pvars->b + 0x160);
            if (pvars->f[0x30/4] <= 0.0f) {
                armed_walker_remove_weapon(moby, 0);
                moby_play_sound(4, 0, moby);
                explosion_spawn(moby->b + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_remove(moby);
                return;
            }
            if (r & 2) {
                if (pvars->h[0x234/2] == 1) {
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    moby_set_state(moby, 9, 2);
                } else {
                    armed_walker_anim_blend(moby, 0, 0, 8);
                    moby_set_state(moby, 2, 1);
                    pvars->i[0x2D0/4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 5:
        break;
    }
                switch (moby->b[0x20]) {                   /* switch 2 */
                case 1:
                    break;
                case 12:                            /* switch 2 */
                    angle_spring(pvars->p[0x2DC/4] + 0xF8, moby->f[0xF8/4], pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    if (walker_follow_path_by_index(moby, pvars->i[0x310/4]) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if ((vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) < 10.0f) && ((u16) moby->uh[0x96/2] >= 5U) && (pvars->i[0x348/4] == 0)) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    temp_16 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (walker_follow_path_by_index(moby, pvars->i[0x310/4]) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) < 8.0f) {
                        if ((u16) moby->uh[0x96/2] >= 5U) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                    }
                    if ((moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 5);
                        moby_set_state(moby, 0x13, -1);
                    }
                    break;
                case 19:                            /* switch 2 */
                    temp_16_2 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_2, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((G *)(pvars->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(moby, 0x11, 2);
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 5);
                    }
                    if ((walker_follow_path_by_index(moby, pvars->i[0x310/4]) != 0) && (moby->b[0x43] != 9)) {
                        moby_anim_blend(moby->b, 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_3 = pvars->p[0x2DC/4];
                        if (((G *)temp_4_3)->b[0x42] == 0xA) {
                            moby_point_position(temp_4_3, 0, &muzzle);
                            if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    temp_17_2 = moby->b + 0x10;
                    temp_16_3 = (u8 *)level_splines[pvars->i[0x314/4]] + 0x10;
                    vec_spring(temp_17_2, temp_16_3, pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_17_2, temp_16_3) < 0.25f) {
                        if (pvars->i[0x32C/4] == 0) {
                            armed_walker_anim_blend(moby, 0xE, 0, 8);
                            moby_set_state(moby, 8, -1);
                            pvars->i[0x334/4] = 0;
                        } else {
                            moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                            moby_set_state(moby, 0x1B, -1);
                        }
                    }
                    break;
                case 16:                            /* switch 2 */
                    temp_16_4 = moby->b + 0x10;
                    temp_17_3 = level_splines[pvars->i[0x310/4]];
                    vec_spring(temp_16_4, (u8 *)temp_17_3 + ((pvars->i[0x334/4] * 0x10) + 0x10), pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_16_4, (u8 *)temp_17_3 + ((pvars->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_3 = pvars->i[0x334/4] + 1;
                        pvars->i[0x334/4] = temp_2_3;
                        if (temp_2_3 >= *temp_17_3) {
                            if (pvars->i[0x32C/4] == 0) {
                                armed_walker_anim_blend(moby, 0xE, 0, 8);
                                moby_set_state(moby, 8, -1);
                                pvars->i[0x334/4] = 0;
                            } else {
                                moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                                moby_set_state(moby, 0x1B, -1);
                            }
                        }
                    }
                    if (((u16) moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0) && (((G *)(pvars->p[0x2DC/4]))->b[0x42] == 9)) {
                        moby_set_state(moby, 0x14, -1);
                        moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 3);
                    }
                    break;
                case 20:                            /* switch 2 */
                    temp_16_5 = moby->b + 0x10;
                    temp_17_4 = level_splines[pvars->i[0x310/4]];
                    var_21_2 = temp_16_5;
                    vec_spring(temp_16_5, (u8 *)temp_17_4 + ((pvars->i[0x334/4] * 0x10) + 0x10), pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_16_5, (u8 *)temp_17_4 + ((pvars->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_10 = pvars->i[0x334/4] + 1;
                        pvars->i[0x334/4] = temp_2_10;
                        temp_3_3 = *temp_17_4;
                        if (temp_2_10 >= temp_3_3) {
                            pvars->i[0x334/4] = (s32) (temp_3_3 - 1);
                        }
                    }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_4 = pvars->p[0x2DC/4];
                        if (((G *)temp_4_4)->b[0x42] == 0xA) {
                            moby_point_position(temp_4_4, 0, &muzzle);
                            if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    if (((G *)(pvars->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(moby, 0x10, 2);
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 5);
                    }
                    break;
                case 24:                            /* switch 2 */
                    pvars->i[0xA8/4] = (s32) (pvars->i[0xA8/4] | 4);
                    temp_16_6 = level_splines[pvars->i[0x314/4]];
                    waypoint = (u8 *)temp_16_6 + (pvars->i[0x334/4] * 0x10);
                    game_spring(moby->b + 0x18, ((G *)waypoint)->f[0x18/4], pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (walker_follow_path_by_index(moby, pvars->i[0x314/4]) != 0) {
                        temp_2_5 = pvars->i[0x334/4] + 1;
                        pvars->i[0x334/4] = temp_2_5;
                        if (temp_2_5 >= *temp_16_6) {
                            moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                            moby_set_state(moby, 0x1B, -1);
                        }
                    }
                    break;
                case 25:                            /* switch 2 */
                    game_spring(moby->b + 0x18, ((G *)((u8 *)level_splines[pvars->i[0x314/4]] + (pvars->i[0x334/4] << 4)))->f[0x18/4], pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    pvars->i[0xA8/4] = (s32) (pvars->i[0xA8/4] | 4);
                    if (walker_follow_path_by_index(moby, pvars->i[0x314/4]) != 0) {
                        temp_16_7 = moby->b + 0x10;
                        temp_17_5 = level_splines[pvars->i[0x314/4]];
                        first_distance = vec_distance_xy(temp_16_7, (u8 *)temp_17_5 + 0x10);
                        if (vec_distance_xy(temp_16_7, (u8 *)temp_17_5 + (*temp_17_5 * 0x10)) < first_distance) {
                            walker_set_path(moby, level_splines[pvars->i[0x314/4]], 0, *temp_17_5 - 1);
                        } else {
                            walker_set_path(moby, level_splines[pvars->i[0x314/4]], *temp_17_5 - 1, 0);
                        }
                    }
                    if (((u16) moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_set_state(moby, 0x1A, -1);
                        moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 3);
                    }
                    break;
                case 26:                            /* switch 2 */
                    pvars->i[0xA8/4] = (s32) (pvars->i[0xA8/4] | 4);
                    temp_17_6 = level_splines[pvars->i[0x314/4]];
                    temp_16_8 = moby->b + 0x10;
                    var_21_2 = temp_16_8;
                    vec_spring(temp_16_8, (u8 *)temp_17_6 + ((pvars->i[0x334/4] * 0x10) + 0x10), pvars->b + 0x2E8, 0.0032000002f, 0.014400001f, 0.080000006f);
                    if (vec_distance(temp_16_8, (u8 *)temp_17_6 + ((pvars->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_6 = pvars->i[0x334/4] + 1;
                        pvars->i[0x334/4] = temp_2_6;
                        temp_5 = *temp_17_6;
                        if (temp_2_6 >= temp_5) {
                            pvars->i[0x334/4] = (s32) (temp_5 - 1);
                        }
                    }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_5 = pvars->p[0x2DC/4];
                        if (((G *)temp_4_5)->b[0x42] == 0xA) {
                            moby_point_position(temp_4_5, 0, &muzzle);
                            if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    if (((G *)(pvars->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(moby, 0x10, 2);
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 5);
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        pvars->i[0x338/4] = 1;
                        if (pvars->i[0x314/4] != -1) {
                            moby_set_state(moby, 0x18, -1);
                            armed_walker_anim_blend(moby, 0xD, 0, 5);
                            pvars->i[0x334/4] = 1;
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (anim_frame_reached(moby, 8.0f) != 0) {
                        pvars->i[0x338/4] = 0;
                        moby_set_state(moby, 0x1B, -1);
                        armed_walker_anim_blend(moby, 9, 0, 8);
                    }
                    if (moby_anim_frame_number(moby) > 4.0f) {
                        ground_z = raycast_down_height_front((moby->b + 0x10), 0, 0, 0.5f);
                        muzzle.q = moby->q[0x10/16];
                        muzzle.f[2] = ground_z;
                        vec_spring((moby->b + 0x10), &muzzle, pvars->b + 0x2E8, 0.0072000003f, 0.010400001f, 0.28000003f);
                    }
                    break;
                case 13:                            /* switch 2 */
                    angle_spring(pvars->p[0x2DC/4] + 0xF8, moby->f[0xF8/4], pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    temp_17_7 = moby->b + 0x10;
                    temp_16_10 = (u8 *)level_splines[pvars->i[0x314/4]] + 0x10;
                    walker_step_facing_point(moby, temp_16_10);
                    if (vec_distance_xy(temp_17_7, temp_16_10) < 0.5f) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if ((vec_distance_xy(temp_17_7, ((G *)pvars->p[0x230/4])->b + 0x10) < 10.0f) && ((u16) moby->uh[0x96/2] >= 5U)) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    temp_17_8 = moby->b + 0x10;
                    temp_16_11 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_11, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    temp_16_12 = (u8 *)level_splines[pvars->i[0x314/4]] + 0x10;
                    walker_step_facing_point(moby, temp_16_12);
                    if (vec_distance_xy(temp_17_8, temp_16_12) < 0.5f) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (vec_distance_xy(temp_17_8, ((G *)pvars->p[0x230/4])->b + 0x10) < 8.0f) {
                        if ((u16) moby->uh[0x96/2] >= 5U) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                    }
                    if ((moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 5);
                        moby_set_state(moby, 0x12, -1);
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_16_13 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_13, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((G *)(pvars->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(moby, 0xF, 2);
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 5);
                    }
                    temp_17_9 = moby->b + 0x10;
                    var_21 = temp_17_9;
                    temp_16_14 = (u8 *)level_splines[pvars->i[0x314/4]] + 0x10;
                    walker_step_facing_point(moby, temp_16_14);
                    if ((vec_distance_xy(temp_17_9, temp_16_14) < 0.5f) && (moby->b[0x43] != 9)) {
                        moby_anim_blend(moby->b, 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_6 = pvars->p[0x2DC/4];
                        if (((G *)temp_4_6)->b[0x42] == 0xA) {
                            moby_point_position(temp_4_6, 0, &muzzle);
                            if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    angle_spring(pvars->p[0x2DC/4] + 0xF8, moby->f[0xF8/4], pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10);
                    if (walker_follow_path_by_index(moby, pvars->i[0x314/4]) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    break;
                case 22:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->i[0x2D8/4] = 0;
                    }
                    temp_16_16 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_16, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (walker_follow_path_by_index(moby, pvars->i[0x314/4]) != 0) {
                        armed_walker_anim_blend(moby, 9, 0, 8);
                        moby_set_state(moby, 0x1B, 2);
                    }
                    if (((u16) moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 5);
                        moby_set_state(moby, 0x17, -1);
                    }
                    break;
                case 23:                            /* switch 2 */
                    temp_16_17 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_17, ang, pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0); }
                    if (((G *)(pvars->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(moby, 0x16, 2);
                        moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 5);
                    }
                    if ((walker_follow_path_by_index(moby, pvars->i[0x314/4]) != 0) && (moby->b[0x43] != 9)) {
                        moby_anim_blend(moby->b, 9, 0, 8);
                    }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_7 = pvars->p[0x2DC/4];
                        if (((G *)temp_4_7)->b[0x42] == 0xA) {
                            moby_point_position(temp_4_7, 0, &muzzle);
                            if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            } else {
                                u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                                vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                            }
                            shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                            spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                        }
                    }
                    break;
                case 27:                            /* switch 2 */
                    temp_16_18 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_18, ang, pvars->b + 0x330, 0.0050265486f, 0.0050265486f, 0.25132743f, 0); }
                    if (((u16) moby->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(moby) != 0)) {
                        if (moby->b[0x42] == 0xD) {
                            moby_anim_blend(pvars->p[0x2DC/4], 0xA, 0, 8);
                            moby_set_state(moby, 0xA, -1);
                        } else {
                            armed_walker_anim_blend(moby, 0xA, 0, 8);
                            moby_set_state(moby, 0xA, -1);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    armed_walker_anim_blend(moby, 6, 0, 8);
                    angle_spring(pvars->p[0x2DC/4] + 0xF8, moby->f[0xF8/4], pvars->b + 0x330, 0.0030717796f, 0.0008377581f, 0.15358898f, 0);
                    walker_step_facing_point(moby, pvars->b + 0x220);
                    if (((vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) < 14.0f) || (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) > 3.0f)) && (angle_between(moby->f[0xF8/4], fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < 0.5235988f)) {
                        armed_walker_anim_blend(moby, 0xA, 0, 8);
                        moby_set_state(moby, 0xA, -1);
                    }
                    break;
                case 10:                            /* switch 2 */
                    temp_16_19 = pvars->p[0x2DC/4] + 0xF8;
                    { f32 ang = fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]); angle_spring(temp_16_19, ang, pvars->b + 0x330, 0.0050265486f, 0.0050265486f, 0.25132743f, 0); }
                    if (anim_frame_reached(pvars->p[0x2DC/4], 5.0f) != 0) {
                        moby_point_position(pvars->p[0x2DC/4], 0, &muzzle);
                        if (fabs_asm(moby->f[0x18/4] - pvars->f[0x228/4]) < 2.0f) {
                            u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                            vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                        } else {
                            u8 *src = pvars->p[0x2DC/4] + 0xC0; U16 *dst = &shot_velocity;
                            vec_set_length(dst, src, (vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) / 1.3f) * 0.020000001f);
                        }
                        shot_velocity.f[2] = ballistic_launch_vz(&muzzle, pvars->b + 0x220, 0, vec_distance_xy(moby->b + 0x10, ((G *)pvars->p[0x230/4])->b + 0x10) * 0.020000001f, -0.0044f);
                        spawn_lobbed_projectile(&muzzle, &shot_velocity, moby, 5.0f);
                    }
                    temp_4_8 = pvars->p[0x2DC/4];
                    if (((G *)temp_4_8)->b[0x60] & 2) {
                        if (pvars->i[0x32C/4] == 0) {
                            armed_walker_anim_blend(moby, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        } else {
                            moby_anim_blend(temp_4_8, 9, 0, 8);
                            moby_set_state(moby, 0x1B, 2);
                        }
                        if (pvars->i[0x314/4] != -1) {
                            temp_16_22 = moby->b + 0x10;
                            moby_set_state(moby, 0x15, -1);
                            armed_walker_anim_blend(moby, 6, 0, 8);
                            temp_17_11 = level_splines[pvars->i[0x314/4]];
                            start_distance = vec_distance_xy(temp_16_22, (u8 *)temp_17_11 + 0x10);
                            if (vec_distance_xy(temp_16_22, (u8 *)temp_17_11 + (*temp_17_11 * 0x10)) < start_distance) {
                                walker_set_path(moby, level_splines[pvars->i[0x314/4]], 0, *temp_17_11 - 1);
                            } else {
                                walker_set_path(moby, level_splines[pvars->i[0x314/4]], *temp_17_11 - 1, 0);
                            }
                            if (pvars->i[0x324/4] != 0) {
                                moby_anim_blend(pvars->p[0x2DC/4], 9, 0, 8);
                                moby_set_state(moby, 0x16, -1);
                            }
                            if (pvars->i[0x32C/4] != 0) {
                                if (pvars->i[0x338/4] == 0) {
                                    moby_set_state(moby, 3, -1);
                                    armed_walker_anim_blend(moby, 0xC, 0, 5);
                                    pvars->i[0x334/4] = 1;
                                } else {
                                    moby_set_state(moby, 0x18, -1);
                                    armed_walker_anim_blend(moby, 0xD, 0, 5);
                                    pvars->i[0x334/4] = 1;
                                }
                            }
                        }
                    }
                    break;
                /* Scales the body and weapon up to full size while the jump plays. */
                case 30:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        pvars->f[0x1B8/4] = 2.0f;
                        pvars->f[0x1BC/4] = 2.0f;
                    }
                    grow = pvars->f[0x2F8/4];
                    if (grow < 1.0f) {
                        new_grow = grow + armed_walker_grow_step;
                        pvars->f[0x2F8/4] = new_grow;
                        if (new_grow > 1.0f) {
                            pvars->f[0x2F8/4] = 1.0f;
                        }
                        moby->f[0x2C/4] = (f32) (((G *)(moby->p[0x24/4]))->f[0x24/4] * pvars->f[0x2F8/4]);
                        temp_3_4 = pvars->p[0x2DC/4];
                        ((G *)temp_3_4)->f[0x2C/4] = (f32) (((G *)(((G *)temp_3_4)->p[0x24/4]))->f[0x24/4] * pvars->f[0x2F8/4]);
                    }
                    temp_2_8 = pvars->p[0x2F4/4];
                    if (temp_2_8 != 0) {
                        ((G *)temp_2_8)->i[0x98/4] = 0;
                    }
                    if (walker_jump_step(moby, armed_walker_jump_takeoff_frame, armed_walker_jump_apex_frame, armed_walker_jump_land_frame) != 0) {
                        moby->f[0x48/4] = 1.0f;
                        ((G *)(pvars->p[0x2DC/4]))->f[0x48/4] = 1.0f;
                        walker_step_in_place(moby);
                        pvars->f[0x1BC/4] = 0.75f;
                        pvars->f[0x1B8/4] = 0.2f;
                        if (pvars->i[0x2F0/4] != 0) {
                            moby_set_state(moby, 0x1F, 5);
                            armed_walker_anim_blend(moby, 4, 0, 8);
                        } else {
                            moby_set_state(moby, 1, 0);
                            armed_walker_anim_blend(moby, 0, 0, 8);
                        }
                    } else {
                        temp_2_9 = pvars->p[0x2DC/4];
                        if (temp_2_9 != 0) {
                            ((G *)temp_2_9)->f[0x48/4] = (f32) moby->f[0x48/4];
                        }
                    }
                    temp_4_9 = pvars->p[0x2F4/4];
                    if (temp_4_9 != 0) {
                        ((G *)temp_4_9)->i[0x98/4] = (s32) ((G *)(((G *)temp_4_9)->p[0x24/4]))->i[0x10/4];
                    }
                    break;
                case 31:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
                    }
                    if (vec_distance_xy(moby->b + 0x10, (pvars->b + 0x300)) > 0.5f) {
                        walker_step_facing_point(moby, (pvars->b + 0x300));
                    } else {
                        walker_step(moby, (pvars->b + 0x300), pvars->f[0x2FC/4]);
                    }
                    if (pvars->h[0x234/2] == 1) {
                        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
                        moby_set_state(moby, 2, 1);
                        armed_walker_anim_blend(moby, 0, 0, 8);
                        pvars->i[0x2D0/4] = (s32) ((s32) ((rand_int(0x244, 0x258) * 5) + 2) / 6);
                    } else if (vec_distance_xy(moby->b + 0x10, (pvars->b + 0x300)) <= pvars->f[0xA4/4]) {
                        if (pvars->f[0xA0/4] < fabs_asm(angle_between(moby->f[0xF8/4], pvars->f[0x2FC/4]))) {
                            walker_turn_towards(moby, pvars->f[0x2FC/4]);
                        } else {
                            walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
                            moby_set_state(moby, 1, 0);
                            armed_walker_anim_blend(moby, 0, 0, 8);
                        }
                    }
                    break;
                }
            armed_walker_tick(moby->b);
}
/* localdecomp:end func_L10_003B64C8 */

/* localdecomp:start func_L10_003B85A0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B85A0;
__asm__(".extern D_L10_001DE774, 4");
__asm__(".extern D_L10_001DE778, 4");
extern f32 armed_walker_stun_bob_amplitude;
extern f32 armed_walker_stun_bob_step_degrees;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern s32 armed_walker_init(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_angle(void);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void armed_walker_remove_weapon(void *, s32);
extern int moby_process_hit(u8 *, void *, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep for the armed enemy: initializes it on state 0, handles the electric stun
   effect and its sound, keeps the weapon moby attached and facing with the body, applies hits
   and infection, and updates target search. Returns 1 when the caller should stop, having
   initialized or removed the enemy. */
s32 armed_walker_common_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3B85A0 point_1;
    V4_3B85A0 point_2;
    u8 *slot;
    s32 sound_slot;
    s32 sequence;

    if (moby[0x20] == 0 && armed_walker_init(moby) != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0x338) != 0 && moby[0x95] != 4) {
        {
            s32 k = *(s32 *)(pvars + 0x34C);
            if (k == -1 || *(u8 **)((slot = sound_slots_base + (k << 7)) + 0xDC) != *(u8 **)(pvars + 0x2DC) || slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x34C) = moby_play_sound(7, 4, *(u8 **)(pvars + 0x2DC));
            }
        }
        moby_bob(moby, pvars + 0x340, pvars + 0x344, armed_walker_stun_bob_amplitude, armed_walker_stun_bob_step_degrees * 0.017453292f * 0.020000001f, -1.0f);
        sequence = moby[0x43];
        if (sequence != 0xE) {
            if (sequence != 0xD) {
                moby_anim_blend(moby, 0xD, 0, 8);
            }
        }
        pvars[0x171] = 0xFF;
        pvars[0x172] = 0xFF;
        *(f32 *)(pvars + 0x1BC) = 2.0f;
        *(f32 *)(pvars + 0x1B8) = 2.0f;
        moby_point_position(*(u8 **)(pvars + 0x2DC), 1, &point_1);
        moby_point_position(*(u8 **)(pvars + 0x2DC), 2, &point_2);
        particle_spawn_ember(&point_1, zero_vector_zeldrin, 0xC, 0x40, 0x406080, (s32)rand_angle(), 73500.0f, 200.0f, 0.95f, 0.010000001f, 0.0f);
        particle_spawn_ember(&point_2, zero_vector_zeldrin, 0xC, 0x40, 0x406080, (s32)rand_angle(), 73500.0f, 200.0f, 0.95f, 0.010000001f, 0.0f);
    } else {
        sound_slot = *(s32 *)(pvars + 0x34C);
        if (sound_slot != -1) {
            slot = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars[0x171] = 0x11;
        *(s32 *)(pvars + 0x34C) = -1;
        pvars[0x172] = 0x11;
        *(f32 *)(pvars + 0x1BC) = 0.75f;
        *(f32 *)(pvars + 0x1B8) = 0.2f;
    }
    moby_point_position(moby, 0, *(u8 **)(pvars + 0x2DC) + 0x10);
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0xF0) = *(f32 *)(moby + 0xF0);
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0xF4) = *(f32 *)(moby + 0xF4);
    mat3_from_euler_vu0(*(u8 **)(pvars + 0x2DC) + 0xC0, *(u8 **)(pvars + 0x2DC) + 0xF0);
    if (pvars[0x3E] == 2) {
        armed_walker_remove_weapon(moby, 0);
        return 1;
    }
    if (moby_process_hit(moby, pvars + 0x160, 0) != 0) {
        enemy_group_alert_same_class(moby);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        if ((*(unsigned long *)(moby + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) {
                enemy_roster_add(moby, 5);
            }
        }
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        if ((*(unsigned long *)(moby + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(moby + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) {
                enemy_roster_add(moby, 3);
            }
        }
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L10_003B85A0 */

/* localdecomp:start func_L10_003B8A80 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8A80;
extern s32 *level_splines[];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Initializes the armed enemy: fills in its movement, targeting and collision parameters, spawns
   the weapon moby (class 0x1611) as its child and picks the starting state, hiding both when it
   waits to be spawned. Returns 0. */
s32 armed_walker_init(u8 *moby) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_follow_parent(void *, void *);
    extern void moby_sounds_stop(void *, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 one = 1;

    pvars[0x171] = 0x11;
    *(f32 *)(pvars + 0x180) = 0.120000005f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1CC] = 6;
    pvars[0x1CD] = 0xC;
    *(f32 *)(pvars + 0x74) = 0.5f;
    pvars[0x170] = 0x1C;
    pvars[0x1A8] = 3;
    *(s32 *)(pvars + 0x334) = one;
    *(s32 *)(pvars + 0x338) = 0;
    pvars[0x1D7] = 0;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    *(s16 *)(pvars + 0x198) = 0;
    pvars[0x172] = 0x11;
    *(f32 *)(pvars + 0x17C) = 0.64000005f;
    *(f32 *)(pvars + 0x184) = 0.0088f;
    *(f32 *)(pvars + 0x188) = 0.014800001f;
    *(f32 *)(pvars + 0x18C) = 0.016f;
    *(f32 *)(pvars + 0x19C) = 0.4f;
    pvars[0x1CE] = 6;
    pvars[0x1CF] = 0xC;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 0xA;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    pvars[0x39] = one;
    pvars[0x3E] = one;
    *(f32 *)(pvars + 0x40) = 2.0f;
    *(u8 **)(pvars + 0x2DC) = moby_spawn(0x1611, 0x80);
    moby_follow_parent(*(u8 **)(pvars + 0x2DC), moby);
    moby[0x30] = (*(u8 **)(pvars + 0x2DC))[0x30];
    *(u16 *)(moby + 0x32) = *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x32);
    *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x34) |= 0x100;
    moby_point_position(moby, 0, *(u8 **)(pvars + 0x2DC) + 0x10);
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0xF0) = *(f32 *)(moby + 0xF0);
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0xF4) = *(f32 *)(moby + 0xF4);
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0xF8) = *(f32 *)(moby + 0xF8);
    mat3_from_euler_vu0(*(u8 **)(pvars + 0x2DC) + 0xC0, *(u8 **)(pvars + 0x2DC) + 0xF0);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.5f;
    *(f32 *)(*(u8 **)(pvars + 0x2DC) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x2DC) + 0x24) + 0x24) * 1.5f;
    if (*(s32 *)(pvars + 0x2EC) != 0) {
        *(V4_3B8A80 *)(pvars + 0x300) = *(V4_3B8A80 *)(moby + 0x10);
        *(f32 *)(pvars + 0x2FC) = *(f32 *)(moby + 0xF8);
        moby_set_state(moby, 0x1D, 4);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x34) &= 0xEFFF;
        *(s32 *)(*(u8 **)(pvars + 0x2DC) + 0x98) = 0;
        moby_sounds_stop(*(u8 **)(pvars + 0x2DC), 1);
    } else if (*(s32 *)(pvars + 0x328) != 0) {
        if (*(s32 *)(pvars + 0x310) != -1) {
            armed_walker_anim_blend(moby, 0xD, 0, 0);
            *(V4_3B8A80 *)(moby + 0x10) = *(V4_3B8A80 *)((u8 *)level_splines[*(s32 *)(pvars + 0x310)] + 0x10);
            moby_set_state(moby, 1, 0);
            *(s32 *)(pvars + 0x338) = one;
        } else {
            armed_walker_anim_blend(moby, 0xD, 0, 0);
            moby_set_state(moby, 1, 0);
            *(s32 *)(pvars + 0x338) = one;
        }
    } else {
        moby_set_state(moby, 1, 0);
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_anim_blend(*(u8 **)(pvars + 0x2DC), 0, 0, 0);
    }
    if (*(s32 *)(pvars + 0x33C) != 0) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(pvars + 0x2DC) + 0x34) &= 0xEFFF;
        *(s32 *)(*(u8 **)(pvars + 0x2DC) + 0x98) = 0;
        moby_sounds_stop(*(u8 **)(pvars + 0x2DC), 1);
        moby_set_state(moby, 0x1D, 4);
    }
    return 0;
}
/* localdecomp:end func_L10_003B8A80 */

LINKER_REMNANT("asm/levels", func_L10_003B8EC0);

/* localdecomp:start func_L10_003B8ED0 */
void moby_remove(void *);
void moby_killed(void *, s32, s32);

/* Removes the enemy's weapon moby. Unless skip_kill is set, an enemy with no health left is also
   reported as killed. */
void armed_walker_remove_weapon(void *moby, s32 skip_kill) {
    s32 weapon;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = *(s32 *)((u8 *)pvars + 0x2DC);
    if (weapon != 0) {
        moby_remove((void *)weapon);
        *(s32 *)((u8 *)pvars + 0x2DC) = 0;
    }
    if (((*(f32 *)((u8 *)pvars + 0x30)) <= 0.0f) && (skip_kill == 0)) {
        moby_killed(moby, 0, 3);
    }
}
/* localdecomp:end func_L10_003B8ED0 */

/* localdecomp:start func_L10_003B8F50 */
extern void timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);

/* Ticks the armed enemy's two timers in pvars, counts the frames spent in the current state
   (saturating) and updates the joint layer at pvars+0x240. */
void armed_walker_tick(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 state_frames;

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    state_frames = *(u16 *)(moby + 0x96);
    if (state_frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = state_frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 1, 1, 2.5f);
}
/* localdecomp:end func_L10_003B8F50 */
