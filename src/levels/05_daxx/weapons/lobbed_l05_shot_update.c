#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/weapons/lobbed_l05_shot_update.h"

/* localdecomp:start func_L05_003619F0 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C4, 4");
__asm__(".extern D_L05_001DD9C8, 4");
__asm__(".extern D_L05_001DD9D0, 4");
__asm__(".extern D_L05_001DD9E0, 4");
__asm__(".extern D_L05_001DD9E4, 4");
__asm__(".extern D_L05_001DD9E8, 4");
__asm__(".extern D_L05_001DD9EC, 4");
__asm__(".extern D_L05_001DD9F0, 1");
__asm__(".extern D_L05_001DD9F4, 4");
__asm__(".extern D_L05_001DD9F8, 4");
__asm__(".extern D_L05_001DD9FC, 4");
__asm__(".extern D_L05_001DDA00, 4");
__asm__(".extern D_L05_001DDA04, 4");
__asm__(".extern D_L05_001DDA08, 4");
__asm__(".extern D_L05_001DDA0C, 4");
__asm__(".extern D_L05_001DDA10, 4");
__asm__(".extern D_L05_001DDA14, 4");
__asm__(".extern D_L05_001DDA18, 4");
__asm__(".extern D_L05_001DDA1C, 4");
__asm__(".extern D_L05_001DDA20, 4");
__asm__(".extern D_L05_001DDA24, 4");
extern f32 lobbed_shot_roll_speed;
extern f32 lobbed_shot_marker_spin_speed;
extern f32 lobbed_shot_blast_radius;
extern f32 lobbed_shot_burst_height;
extern s32 lobbed_shot_flash_life;
extern s32 lobbed_shot_ember_count;
extern s32 lobbed_shot_sprite_count;
extern u8 lobbed_shot_particle_alpha;
extern s32 lobbed_shot_particle_color;
extern f32 lobbed_shot_flash_size;
extern f32 lobbed_shot_flash_growth;
extern f32 lobbed_shot_ember_drag;
extern f32 lobbed_shot_ember_gravity;
extern f32 lobbed_shot_sprite_gravity;
extern f32 lobbed_shot_ember_speed;
extern f32 lobbed_shot_sprite_speed;
extern s32 lobbed_shot_particle_life;
extern f32 lobbed_shot_ember_size;
extern f32 lobbed_shot_sprite_size;
extern f32 lobbed_shot_scatter_radius;
extern f32 lobbed_shot_min_pitch_turns;
extern u8 *coll_hit_moby __attribute__((section(".data")));
extern u8 triple_beam_aim_offset_from[8];

extern void moby_set_state(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_remove(void *);
extern void vec_jitter(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void lobbed_shot_marker_draw(u8 *);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);

typedef struct {
    s32 owner;
    u8 *target;
    s16 timer;
    s16 pad_a;
    f32 t_per_frame;
    vu0_v4 end_point;
    vu0_v4 start_point;
    vu0_v4 p30;
    vu0_v4 p40;
    f32 spin;
    s32 burst_at_end;
    f32 damage;
} LobbedShotVars;

/* Update of the lobbed shot (class 0x169C): it flies along a cubic curve to its end point,
   trailing smoke and testing for collisions. On a hit, or on arrival when it has a target or the
   burst flag, it explodes into embers and sprites, damages what is around it and is removed. */
void lobbed_l05_shot_update(u8 *moby) {
    vu0_v4 point;
    vu0_v4 delta;
    vu0_v4 trail_point;
    vu0_v4 drift_axis; /* never written: retail reads its stack slot (sp+0x30) uninitialised too */
    vu0_v4 smoke_velocity;
    vu0_v4 random_dir;
    LobbedShotVars *shot;
    u8 *struck;
    s32 owner;
    s32 hit;
    s32 i;
    s32 j;

    shot = *(LobbedShotVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby_set_state((s32)moby, 1, -1);
        class_sound_play(0, 4, moby, 0x169C);
        break;
    case 1:
        if (*(f32 *)(moby + 0x18) < 0.0f) {
            moby_remove(moby);
        }
        if (--shot->timer <= 0 && (shot->target != 0 || shot->burst_at_end == 1)) {
            *(vu0_q *)&point = *(vu0_q *)&shot->end_point;
            vec_jitter(&point, 0.045f);
            if (shot->target != 0) {
                moby_set_triggered(shot->target, 1);
            }
            moby_set_state((s32)moby, 2, -1);
            break;
        }
        *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
        vec_cubic(moby + 0x10, &shot->end_point, &shot->start_point, &shot->p30, &shot->p40,
                          (f32)shot->timer * shot->t_per_frame);
        vec_sub_ba(&delta, moby + 0x10, &point);
        shot->spin = angle_add(shot->spin, lobbed_shot_marker_spin_speed * 0.017453292f * 0.020000001f);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), lobbed_shot_roll_speed * 0.017453292f * 0.020000001f);
        *(f32 *)(moby + 0xF8) = fast_atan2(delta.x, delta.y);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_distance_xy(&point, moby + 0x10), delta.z);
        *(vu0_q *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        random_dir.z = rand_range(-1.0f, 1.0f);
        *(vu0_q *)&smoke_velocity = *(vu0_q *)&random_dir;
        vec_set_length(&smoke_velocity, &smoke_velocity, rand_range(0.1f, 0.2f) * 0.020000001f);
        vec_set_length(&trail_point, &drift_axis, -rand_range(0.002f, 0.020000001f));
        vec_add_ba(&smoke_velocity, &smoke_velocity, &trail_point);
        vec_set_length(&trail_point, &drift_axis, rand_range(0.0f, 1.0f) * vec_length(&delta));
        vec_add_ab(&trail_point, &trail_point, moby + 0x10);
        particle_spawn_smoke_puff(&trail_point, &smoke_velocity, 0x6F00AFFF, 0x100000FF, (rand_int(0x1C, 0x28) * 5 + 2) / 6, 0x28, rand_int(0x28, 0x46), 1);
        owner = shot->owner;
        moby_list_coll_on();
        hit = coll_line(&point, moby + 0x10, 0, owner, 0);
        if (hit != 0) {
            struck = coll_hit_moby;
            if (struck != 0 && *(s16 *)(struck + 0xAA) == 0x186D && struck[0x20] != 2 && struck[0x20] != 5) {
                struck[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (shot->target != 0 && coll_hit_moby == shot->target) {
                moby_set_triggered(coll_hit_moby, 1);
            }
            moby_set_state((s32)moby, 2, -1);
        } else if (shot->target != 0 || shot->burst_at_end == 1) {
            draw_callback_add(lobbed_shot_marker_draw, moby);
        }
        break;
    case 2:
        /* State 2 is the explosion. */
        class_sound_play(1, 0, moby, 0x169C);
        *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
        point.z += lobbed_shot_burst_height;
        particle_spawn_ember(&point, triple_beam_aim_offset_from, (lobbed_shot_flash_life * 5 + 2) / 6, lobbed_shot_particle_alpha, lobbed_shot_particle_color, 0,
                          lobbed_shot_flash_size * 210000.0f, lobbed_shot_flash_size * lobbed_shot_flash_growth, 0.0f,
                          lobbed_shot_ember_gravity * 0.00040000002f, 0.0f);
        for (i = 0; i < lobbed_shot_ember_count; i++) {
            *(vu0_q *)&delta = *(vu0_q *)&point;
            vec_jitter(&delta, lobbed_shot_scatter_radius);
            dir_from_angles(&trail_point, lobbed_shot_ember_speed * 0.020000001f, rand_angle(), rand_range(lobbed_shot_min_pitch_turns * 3.1415927f, 3.1415927f));
            particle_spawn_ember(&delta, &trail_point, (lobbed_shot_particle_life * 5 + 2) / 6, lobbed_shot_particle_alpha, lobbed_shot_particle_color, rand_below(2) ? -1 : 1,
                              lobbed_shot_ember_size * 210000.0f, 0.0f, lobbed_shot_ember_drag, lobbed_shot_ember_gravity * 0.00040000002f, 0.0f);
        }
        for (j = 0; j < lobbed_shot_sprite_count; j++) {
            *(vu0_q *)&delta = *(vu0_q *)&point;
            vec_jitter(&delta, lobbed_shot_scatter_radius);
            dir_from_angles(&trail_point, lobbed_shot_sprite_speed * 0.020000001f, rand_angle(), rand_range(lobbed_shot_min_pitch_turns * 3.1415927f, 3.1415927f));
            particle_spawn_sprite(&delta, &trail_point, (lobbed_shot_particle_life * 5 + 2) / 6, lobbed_shot_particle_color, rand_below(2) ? -1 : 1, lobbed_shot_particle_alpha, 0, lobbed_shot_sprite_size * 210000.0f,
                              lobbed_shot_sprite_size * 0.5f * 210000.0f, lobbed_shot_sprite_gravity * 0.00040000002f, 0);
        }
        ball_damage_pushed(moby, moby + 0x10, 0x08000001, lobbed_shot_blast_radius, shot->damage, 1.0f, 0, 1, 0);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_003619F0 */

/* localdecomp:start func_L05_00362148 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C0, 4");
__asm__(".extern D_L05_001DD9D4, 4");
typedef struct { u8 pad[0x32]; s16 f32; } M_362148;
extern f32 lobbed_shot_scale;
extern f32 lobbed_shot_curve_pull;
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Spawns a lobbed shot from start to end that takes flight_frames frames, shaping the two
   control points of its curve from the horizontal and vertical offsets. Returns the new moby, or
   0. */
u8 *lobbed_shot_spawn(u8 *owner, vu0_v4 *start, vu0_v4 *end, s32 target, s32 flight_frames, u8 burst_at_end, f32 damage) {
    u8 *moby;
    u8 *pvars;
    vu0_v4 offset;
    moby = moby_spawn(0x169C, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        moby[0x20] = 0;
        ((M_362148 *)moby)->f32 = 0xFF;
        moby[0x31] = 1;
        *(s32 *)(pvars + 4) = target;
        *(s32 *)(pvars + 0) = (s32)owner;
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)start;
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(owner + 0xF0);
        *(f32 *)(moby + 0x2C) = lobbed_shot_scale;
        *(f32 *)(pvars + 0xC) = 1.0f / (f32)flight_frames;
        *(s32 *)(pvars + 0x54) = burst_at_end;
        *(f32 *)(pvars + 0x58) = damage;
        *(s16 *)(pvars + 8) = flight_frames;
        *(s32 *)(pvars + 0x50) = 0;
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)start;
        *(vu0_q *)(pvars + 0x10) = *(vu0_q *)end;
        vec_sub_ba(&offset, pvars + 0x10, pvars + 0x20);
        offset.z = 0;
        vec_scale(&offset, &offset, lobbed_shot_curve_pull);
        vec_add_ba(pvars + 0x40, pvars + 0x20, &offset);
        vec_set_length(&offset, &offset, -1.0f);
        offset.z = *(f32 *)(pvars + 0x18) - *(f32 *)(pvars + 0x28);
        vec_add_ab(pvars + 0x30, pvars + 0x10, &offset);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L05_00362148 */

/* localdecomp:start func_L05_003622D0 */
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} CutscenePlaybackState;
__asm__(".extern D_L05_001DD9CC, 4");
__asm__(".extern D_L05_001DD9D8, 4");
__asm__(".extern D_L05_001DD9DC, 4");
extern f32 lobbed_shot_marker_half_size;
extern s32 lobbed_shot_marker_color_from;
extern s32 lobbed_shot_marker_color_to;
extern void mat4_identity(void *);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback of the lobbed shot: draws a spinning square around its end point, whose size is
   fixed and whose color blends as the shot gets closer. */
void lobbed_shot_marker_draw(u8 *moby) {
    CutscenePlaybackState quad;
    vu0_v4 matrix[4];
    u8 *pvars;
    s32 i;
    f32 progress;
    f32 sin_spin;
    f32 cos_spin;
    f32 blend;
    f32 x;
    f32 y;

    pvars = *(u8 **)(moby + 0x68);
    progress = 1.0f - (f32)*(s16 *)(pvars + 8) * *(f32 *)(pvars + 0xC);
    mat4_identity(matrix);
    quad.x78 = fx_tex0(0x27);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    sin_spin = fast_cos(*(f32 *)(pvars + 0x50));
    cos_spin = fast_sin(*(f32 *)(pvars + 0x50));
    for (i = 0; i < 4; i++) {
        blend = progress * 1.5f;
        quad.x50 = 0.0f;
        quad.x54 = 0.0f;
        quad.x58 = 0.0f;
        quad.x5C = 1.0f;
        quad.x60 = 1.0f;
        quad.x64 = 0.0f;
        quad.x68 = 1.0f;
        quad.x6C = 1.0f;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        quad.c[i] = colour_lerp(lobbed_shot_marker_color_from, lobbed_shot_marker_color_to, blend);
        x = -1.0f;
        *(vu0_q *)&quad.m[i] = *(vu0_q *)(pvars + 0x10);
        if ((i & 1) == 0) {
            x = 1.0f;
        }
        y = (i >= 2) ? -1.0f : 1.0f;
        quad.m[i].x += (x * sin_spin - y * cos_spin) * lobbed_shot_marker_half_size;
        quad.m[i].y += (y * sin_spin + x * cos_spin) * lobbed_shot_marker_half_size;
    }
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L05_003622D0 */

/* localdecomp:start func_L05_003624B0 */
__asm__(".extern D_L05_001DDA28, 4");
__asm__(".extern D_L05_001DDA2C, 4");
__asm__(".extern D_L05_001DDA30, 4");
__asm__(".extern D_L05_001DDA34, 4");
extern f32 tether_link_length;
extern f32 tether_link_gravity;
extern f32 tether_link_stiffness_first;
extern f32 tether_link_stiffness_second;
void moby_links_init(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);

/* Update of a moby placed between the two mobys linked in its pvars. Depending on the flag at
   pvars +0x10 it either rides on the second linked moby's source (or is pulled toward a fixed
   distance from both, sagging), turning toward the other one, or it copies the placement of
   whichever linked moby has class 0x16C7. */
void tether_link_update(u8 *moby) {
    vu0_v4 offset_a;
    vu0_v4 offset_b;
    vu0_v4 step;
    u8 *pvars;
    u8 *linked;
    f32 horizontal;
    f32 angle;

    moby_links_init(moby);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] != 1) {
        return;
    }
    if (pvars[0x10] == 0) {
        linked = *(u8 **)(pvars + 8);
        if ((*(u8 **)(linked + 0x68))[0x10] == 1) {
            vec_set_length(&offset_a, linked + 0xC0, tether_link_length);
            vec_add_ba(moby + 0x10, *(u8 **)(pvars + 8) + 0x10, &offset_a);
            horizontal = vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10);
            angle = fast_atan2(horizontal, *(f32 *)(*(u8 **)(pvars + 0xC) + 0x18) - *(f32 *)(moby + 0x18));
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), angle_sub(-angle, *(f32 *)(moby + 0xF4)) * 0.1f);
            angle = fast_atan2(*(f32 *)(*(u8 **)(pvars + 0xC) + 0x10) - *(f32 *)(moby + 0x10),
                                *(f32 *)(*(u8 **)(pvars + 0xC) + 0x14) - *(f32 *)(moby + 0x14));
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), angle_sub(angle, *(f32 *)(moby + 0xF8)) * 0.1f);
        } else {
            vec_sub_ba(&offset_a, *(u8 **)(pvars + 0xC) + 0x10, moby + 0x10);
            vec_set_length(&offset_a, &offset_a, (vec_length(&offset_a) - tether_link_length) * tether_link_stiffness_second);
            vec_sub_ba(&offset_b, *(u8 **)(pvars + 8) + 0x10, moby + 0x10);
            vec_set_length(&offset_b, &offset_b, (vec_length(&offset_b) - tether_link_length) * tether_link_stiffness_first);
            vec_add_ba(&step, &offset_a, &offset_b);
            step.z -= tether_link_gravity * 0.00040000002f;
            vec_add_ab(moby + 0x10, moby + 0x10, &step);
            horizontal = vec_distance_xy(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10);
            angle = fast_atan2(horizontal, *(f32 *)(*(u8 **)(pvars + 0xC) + 0x18) - *(f32 *)(moby + 0x18));
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), angle_sub(-angle, *(f32 *)(moby + 0xF4)) * 0.1f);
            angle = fast_atan2(*(f32 *)(*(u8 **)(pvars + 0xC) + 0x10) - *(f32 *)(moby + 0x10),
                                *(f32 *)(*(u8 **)(pvars + 0xC) + 0x14) - *(f32 *)(moby + 0x14));
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), angle_sub(angle, *(f32 *)(moby + 0xF8)) * 0.1f);
        }
    } else {
        linked = *(u8 **)(pvars + 0xC);
        if (*(s16 *)(linked + 0xAA) == 0x16C7) {
            vec_set_length(&offset_a, linked + 0xD0, tether_link_length);
            vec_add_ba(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10, &offset_a);
            *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(*(u8 **)(pvars + 0xC) + 0xF0);
            *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 1.5707964f);
        }
        if (*(s16 *)(*(u8 **)(pvars + 8) + 0xAA) == 0x16C7) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(*(u8 **)(pvars + 8) + 0x10);
            *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(*(u8 **)(pvars + 8) + 0xF0);
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 1.5707964f);
        }
    }
}
/* localdecomp:end func_L05_003624B0 */

/* localdecomp:start func_L05_003627A0 */
extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern u8 *moby_array_sda;
__asm__(".extern D_L05_001DFB9C, 16");
__asm__(".extern D_001DFB9C_sda, 4");

/* On the first frame, turns the two moby indices in the pvars into moby pointers at +8 and +0xC
   (0 for index -1) and moves to state 1. */
void moby_links_init(void *moby) {
    u8 *pvars;
    s32 index;

    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        pvars = *(u8 **)((u8 *)moby + 0x68);
        index = *(s32 *)pvars;
        *(s32 *)(pvars + 0x8) = 0;
        *(s32 *)(pvars + 0xC) = 0;
        if (index != -1) {
            *(u8 **)(pvars + 0x8) = moby_array + (index << 8);
        }
        index = *(s32 *)(pvars + 0x4);
        if (index != -1) {
            *(u8 **)(pvars + 0xC) = moby_array_sda + (index << 8);
        }
        moby_set_state((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L05_003627A0 */

/* localdecomp:start func_L05_00362810 */
typedef struct P_362810 {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} P_362810;

typedef struct S_362810 {
    char pad0[0x18];
    f32 z;
    char pad1[0x20 - 0x1C];
    u8 state;
    char pad2[0x68 - 0x21];
    P_362810 *pvars;
} S_362810;

struct S_362968;
void moby_rise_init(struct S_362968 *a0);
s32 moby_play_sound(void *, s32, void *);
void sound_stop(s32);
void approach_eased(f32 *, void *, f32, f32, f32, f32);

extern u8 sound_slots_base[];
__asm__(".extern D_001A30B0, 16");
extern f32 D_001DDA38_sda;
extern f32 D_001DDA3C_sda;
__asm__(".extern D_001DDA38_sda, 4");
__asm__(".extern D_001DDA3C_sda, 4");

/* Update of a rising moby: in state 2 it accelerates its height toward the goal while holding a
   looping sound, then stops the sound and moves to state 3. */
void moby_rise_update(S_362810 *moby) {
    P_362810 *pvars;
    u8 *slot;
    s32 sound;
    s32 state;
    f32 acceleration;
    f32 max_speed;

    moby_rise_init(moby);
    pvars = moby->pvars;
    state = moby->state;
    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                moby_set_state((s32) moby, 2, -1);
            }
        }
    } else {
        if (moby->z < pvars->goal_z) {
            if (pvars->sound_slot == -1) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            } else {
                slot = sound_slots_base + (pvars->sound_slot << 7);
                if (*(void **) (slot + 0xDC) != moby || slot[0xD0] == 0) {
                    pvars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
            acceleration = D_001DDA38_sda * 1.44f;
            max_speed = D_001DDA3C_sda * 1.2f;
            approach_eased(&moby->z, &pvars->z_speed, pvars->goal_z, acceleration, acceleration, max_speed);
        } else {
            sound = pvars->sound_slot;
            if (sound != -1) {
                slot = sound_slots_base + (sound << 7);
                if (*(void **) (slot + 0xDC) == moby && slot[0xD0] != 0) {
                    sound_stop(sound);
                }
            }
            pvars->sound_slot = -1;
            moby_set_state((s32) moby, 3, -1);
        }
    }
}
/* localdecomp:end func_L05_00362810 */

/* localdecomp:start func_L05_00362968 */
typedef struct MobyRiseVars {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} MobyRiseVars;

typedef struct S_362968 {
    char pad0[0x18];
    f32 z;
    char pad1[0x20 - 0x1C];
    u8 state;
    char pad2[0x68 - 0x21];
    MobyRiseVars *pvars;
} S_362968;

s32 moby_set_state_00362968(void *, s32, s32);

/* First-frame setup of the rising moby: the goal height is the current height plus the rise in
   its pvars, with no speed and no sound yet; moves to state 1. */
void moby_rise_init(S_362968 *moby) {
    MobyRiseVars *pvars;
    f32 goal;
    f32 rise;

    pvars = moby->pvars;
    if (moby->state == 0) {
        rise = pvars->rise_height;
        pvars->sound_slot = -1;
        goal = moby->z + rise;
        pvars->z_speed = 0;
        pvars->goal_z = goal;
        moby_set_state_00362968(moby, 1, -1);
    }
}
/* localdecomp:end func_L05_00362968 */
