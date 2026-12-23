#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D26C0 */
extern void shot_hit_test(u8 *, void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void shot_draw();

/* Update of the shot: moves it by the velocity at the start of its pvars, tests for hits and
   removes it once it has hit or its timer at pvars+0x10 runs out. Registers its draw callback. */
void shot_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 old_pos;
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
    case 1:
        old_pos = *(vu0_v4 *)(moby + 0x10);
        vec_add_ba(moby + 0x10, pvars, moby + 0x10);
        shot_hit_test(moby, &old_pos);
        if (timer_tick(pvars + 0x10)) {
            moby[0x20] = 2;
        }
        break;
    case 2:
        moby_remove(moby);
        return;
    }
    draw_callback_add(shot_draw, moby);
}
/* localdecomp:end func_L19_003D26C0 */

/* localdecomp:start func_L19_003D2788 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2788;
typedef struct { V4_3D2788 dir; s32 x10; s32 x14; s32 x18; f32 x1C; void *x20; s32 x24; } ThranShotVars;
typedef struct {
    u8 pad0[0x10]; V4_3D2788 pos; u8 x20; u8 pad21[0xF]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x34];
    ThranShotVars *x68; u8 pad6C[0x54]; V4_3D2788 xC0; V4_3D2788 xD0; V4_3D2788 xE0;
} ThranShotMoby;
__asm__(".extern D_L19_001DEB50, 4");
__asm__(".extern D_L19_001DEB54, 4");
__asm__(".extern D_L19_001DEB58, 4");
__asm__(".extern D_L19_001DEB5C, 4");
__asm__(".extern D_L19_001DEB60, 4");
__asm__(".extern D_L19_001DEB80, 4");
__asm__(".extern D_L19_001DEBA0, 4");
__asm__(".extern D_L19_001DEBC0, 4");
extern f32 thran_shot_ray_width;
extern f32 thran_shot_ray_tail_width;
extern f32 thran_shot_ray_length;
extern f32 thran_shot_ray_start_width_factor;
extern s32 thran_shot_muzzle_colours;
extern s32 thran_shot_ray_end_colour;
extern f32 thran_shot_muzzle_sizes;
extern f32 thran_shot_muzzle_start_sizes;
extern s32 D_L19_001DEBC0;
extern u8 zero_vector[8];
extern void gravity_direction(void *, void *, s32);
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Spawns a shot (class 0x1DE0) at pos flying along dir, with its muzzle particles. Stores the
   owner, the damage and a flag that, when zero, halves the push on whatever it hits. Returns the
   moby, or 0. */
ThranShotMoby *shot_spawn(void *owner, u8 *pos, V4_3D2788 *dir, f32 damage, s32 full_push) {
    V4_3D2788 up;
    V4_3D2788 forward;
    V4_3D2788 ray_velocity;
    ThranShotMoby *shot;
    ThranShotVars *pvars;
    s32 i;

    gravity_direction(pos, &up, 1);
    shot = (ThranShotMoby *)moby_spawn(0x1DE0, 0x30);
    if (shot != 0) {
        pvars = shot->x68;
        pvars->x10 = 0x14D;
        shot->x30 = 0xFF;
        shot->x32 = 0xFF;
        shot->x20 = 0;
        shot->pos = *(V4_3D2788 *)pos;
        pvars->dir = *dir;
        pvars->x1C = damage;
        pvars->x18 = 0;
        pvars->x14 = 0;
        vec_set_length(&forward, dir, 1.0f);
        shot->xC0 = forward;
        vec3_cross(&shot->xD0, &shot->xC0, &up);
        vec_set_length(&shot->xD0, &shot->xD0, 1.0f);
        vec3_cross(&shot->xE0, &shot->xD0, &shot->xC0);
        shot->xC0.w = shot->xD0.w = shot->xE0.w = 0.0f;
        pvars->x20 = owner;
        pvars->x24 = full_push;
        for (i = 0; i < 10; i++) {
            rand_direction(&ray_velocity, 0.100000009f, 0.200000018f);
            particle_spawn_moving_ray(pos, &ray_velocity, (rand_int(10, 0x19) * 5 + 2) / 6, thran_shot_ray_width, thran_shot_ray_tail_width,
                              thran_shot_ray_length, thran_shot_ray_start_width_factor, thran_shot_muzzle_colours, thran_shot_ray_end_colour, 0, 0);
        }
        for (i = 0; i < 4; i++)
            particle_spawn_sparkle(pos, 0xC, (&thran_shot_muzzle_sizes)[i], (&thran_shot_muzzle_start_sizes)[i], (&thran_shot_muzzle_colours)[i],
                              2, 1, zero_vector, 0.0f, 1);
        for (; i < 7; i++)
            particle_spawn_burst(pos, 0x11, (&thran_shot_muzzle_sizes)[i], (&thran_shot_muzzle_start_sizes)[i], (&thran_shot_muzzle_colours)[i], 2, 2,
                              zero_vector, 0, (&D_L19_001DEBC0)[i - 4], 6, 1);
    }
    return shot;
}
/* localdecomp:end func_L19_003D2788 */

/* localdecomp:start func_L19_003D2A40 */
typedef struct { u8 p0[0x18]; u8 *f18; } S_3D2A40g;
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue_add(s32, s32, s32, s32, s32, f32);
extern void impact_burst_spawn(void *, s32, s32, s32, void *);
extern u8 *coll_hit_moby[];
extern S_3D2A40g coll_hit_result;
__asm__(".extern D_L19_001DEBCC, 4");
extern f32 thran_shot_push_strength;
__asm__(".extern D_L19_001DEBD0, 4");
extern f32 thran_shot_push_lift;
__asm__(".extern D_L19_001DEBD4, 4");
extern f32 thran_shot_hit_radius;

/* Tests the shot's path from its old position for a hit. A damageable moby of another class than
   the owner gets damage queued; any hit ends the shot with an impact burst, except on a moby
   that cannot be damaged. */
void shot_hit_test(u8 *moby, void *old_pos) {
    u8 *pvars;
    u8 *position;
    s32 line_hit;
    u8 *other;
    u8 *hit_moby;
    f32 push[4];
    position = moby + 0x10;
    pvars = *(u8 **)(moby + 0x68);
    moby_list_coll_on();
    line_hit = coll_line(old_pos, position, 0, moby, 0);
    if (line_hit != 0) {
        other = coll_hit_moby[0];
        if (other != 0 && *(s16 *)(other + 0xAA) == 0x186D && other[0x20] != 2 && other[0x20] != 5) {
            other[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (line_hit == 0) {
        if (coll_sphere_push(moby + 0x10, 0, moby, thran_shot_hit_radius) == 0) {
            return;
        }
    }
    hit_moby = coll_hit_result.f18;
    if (hit_moby != 0) {
        other = *(u8 **)(pvars + 0x20);
        if (hit_moby != other && (*(u16 *)(hit_moby + 0x34) & 0x4000) && *(s16 *)(hit_moby + 0xAA) != *(s16 *)(other + 0xAA)) {
            f32 f = thran_shot_push_strength;
            if (*(s32 *)(pvars + 0x24) == 0) {
                f = f * 0.5f;
            }
            vec_set_length(push, pvars, f);
            push[2] = thran_shot_push_lift;
            push[3] = 5627.9248f;
            damage_queue_add((s32)coll_hit_result.f18, (s32)moby, 0x10001, (s32)(moby + 0x10), (s32)push, *(f32 *)(pvars + 0x1C));
            impact_burst_spawn(moby + 0x10, 0xA, 2, 1, moby);
        }
        if (coll_hit_result.f18 != 0) {
            moby[0x20] = 2;
            return;
        }
    }
    impact_burst_spawn(moby + 0x10, 0xF, 5, 0, moby);
    moby[0x20] = 2;
}
/* localdecomp:end func_L19_003D2A40 */

/* localdecomp:start func_L19_003D2BF8 */
typedef int u128_t_3D2BF8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2BF8;
__asm__(".extern D_L19_001DEBE8, 4");
__asm__(".extern D_L19_001DEBD8, 4");
__asm__(".extern D_L19_001DEC18, 4");
__asm__(".extern D_L19_001DEC28, 4");
__asm__(".extern D_L19_001DEBF8, 4");
__asm__(".extern D_L19_001DEC08, 4");
extern u32 thran_shot_billboard_colour_0;
extern u32 thran_shot_billboard_colour_1;
extern u32 thran_shot_billboard_colour_2;
extern f32 thran_shot_billboard_size_0;
extern f32 thran_shot_billboard_size_1;
extern f32 thran_shot_billboard_size_2;
extern u32 thran_shot_trail_head_colour_0;
extern u32 thran_shot_trail_head_colour_1;
extern u32 thran_shot_trail_head_colour_2;
extern s32 thran_shot_trail_tail_colour_0;
extern s32 thran_shot_trail_tail_colour_1;
extern s32 thran_shot_trail_tail_colour_2;
extern f32 thran_shot_trail_width_0;
extern f32 thran_shot_trail_width_1;
extern f32 thran_shot_trail_width_2;
extern f32 thran_shot_trail_length_0;
typedef struct { f32 a; f32 b; } P_3D2BF8;
__asm__(".extern D_L19_001DEC0C, 16");
extern P_3D2BF8 thran_shot_trail_lengths_1_2;
extern f32 vec_length(void *);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void fx_moby_quad(void *, void *, s32, u32, s32, s32, f32, f32, f32);

/* Draw callback of the shot: three camera-facing quads at random rolls and, once it has flown
   more than one unit, three scrolling trails. */
void shot_draw(u8 *moby) {
    u8 *pvars;
    V4_3D2BF8 offset;

    *(u128_t_3D2BF8 *)&offset = 0;
    pvars = *(u8 **)(moby + 0x68);
    offset.w = 1.0f;
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) - 0.1f;
    if (*(f32 *)(pvars + 0x14) <= -8.0f)
        *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + 8.0f;
    *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + vec_length(pvars);
    fx_billboard(moby + 0x10, 0x31, thran_shot_billboard_colour_0, 1, thran_shot_billboard_size_0, 0.0f, rand_angle());
    fx_billboard(moby + 0x10, 0x31, thran_shot_billboard_colour_1, 0, thran_shot_billboard_size_1, 0.0f, rand_angle());
    fx_billboard(moby + 0x10, 0x2F, thran_shot_billboard_colour_2, 1, thran_shot_billboard_size_2, 0.0f, rand_angle());
    if (1.0f < *(f32 *)(pvars + 0x18)) {
        fx_moby_quad(moby, &offset, 1, thran_shot_trail_head_colour_0, thran_shot_trail_tail_colour_0, 0x17, thran_shot_trail_width_0, thran_shot_trail_length_0, *(f32 *)(pvars + 0x14));
        fx_moby_quad(moby, &offset, 1, thran_shot_trail_head_colour_1, thran_shot_trail_tail_colour_1, 0x17, thran_shot_trail_width_1, thran_shot_trail_lengths_1_2.a, *(f32 *)(pvars + 0x14));
        fx_moby_quad(moby, &offset, 1, thran_shot_trail_head_colour_2, thran_shot_trail_tail_colour_2, 0x17, thran_shot_trail_width_2, thran_shot_trail_lengths_1_2.b, *(f32 *)(pvars + 0x14));
    }
}
/* localdecomp:end func_L19_003D2BF8 */

/* localdecomp:start func_L19_003D2DD8 */
typedef int u128_t_3D2DD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2DD8;
__asm__(".extern D_L19_001DEC38, 4");
__asm__(".extern D_L19_001DEC40, 4");
__asm__(".extern D_L19_001DEC44, 4");
__asm__(".extern D_L19_001DEC48, 4");
__asm__(".extern D_L19_001DEC4C, 4");
__asm__(".extern D_L19_001DEC50, 4");
__asm__(".extern D_L19_001DEC54, 4");
__asm__(".extern D_L19_001DEC58, 4");
extern s32 thran_impact_colour;
extern s32 thran_impact_glow_end_colour;
extern f32 thran_impact_spark_speed_min;
extern f32 thran_impact_spark_speed_max;
extern f32 thran_impact_spark_rise_min;
extern f32 thran_impact_spark_rise_max;
extern f32 thran_impact_spark_gravity;
extern f32 thran_impact_spark_size_min;
extern f32 thran_impact_spark_size_max;
extern V4_3D2DD8 camera_position;
extern V4_3D2DD8 hero_gravity_down;
extern u8 *thran_particle_texture_table[];
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, f32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: sparks thrown within 60 degrees of the direction to the camera,
   puffs of dark smoke and two glows. The glows move the caller's point towards the camera as
   they are placed. A non-zero flag picks the lower of two ranges for one glow argument (probably
   its life). The last argument is unused. */
void impact_burst_spawn(void *position, s32 smoke_count, s32 spark_count, s32 flag, void *moby) {
    V4_3D2DD8 *point = position;
    V4_3D2DD8 axis;
    V4_3D2DD8 velocity;
    V4_3D2DD8 to_camera;
    V4_3D2DD8 spawn;
    V4_3D2DD8 offset;
    V4_3D2DD8 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    u8 *smoke;
    u8 *smoke_data;
    u8 *glow;

    *(u128_t_3D2DD8 *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&to_camera, &camera_position, point);
    for (i = 0; i < spark_count; i++) {
        {
            spawn = *point;
            spawn.x += rand_range_signed(0.0f, 0.05f);
            spawn.y += rand_range_signed(0.0f, 0.05f);
            spawn.z += rand_range_signed(0.0f, 0.05f);
            spin = rand_below(2);
            if (spin == 0)
                spin--;
            vec_rotate_axis(&velocity, rand_range(-1.0471976f, 1.0471976f), &to_camera, &axis);
            vec_set_length(&velocity, &velocity, rand_range(thran_impact_spark_speed_min, thran_impact_spark_speed_max) * 0.020000001f);
            velocity.z = rand_range(thran_impact_spark_rise_min, thran_impact_spark_rise_max) * 0.020000001f;
            particle_spawn_sparkle((u8 *)&spawn, 0x32, rand_range(thran_impact_spark_size_min, thran_impact_spark_size_max), thran_impact_spark_size_max,
                              thran_impact_colour, 0, spin, &velocity, thran_impact_spark_gravity * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            vec_scale(&spawn, &hero_gravity_down, -(rand_range(0.1f, 1.5f) * 0.020000001f));
            k = (s32)rand_range_signed(1.0f, 2.0f);
            size = rand_range(0.15f, 0.35f) * 210000.0f;
            offset.x = point->x + rand_range_signed(0.0f, 0.1f);
            offset.y = point->y + rand_range_signed(0.0f, 0.1f);
            offset.z = point->z + rand_range_signed(0.0f, 0.1f);
            smoke = particle_spawn_smoke(&offset, 0.0f, 1.0f, 1.01f, size, k, &spawn, 0x7F202020, 0);
            if (smoke != 0) {
                *(s16 *)(smoke + 0xA) = 0x4B;
                smoke_data = smoke + 0x20;
                smoke[0x3] = 0x44;
                smoke[0x9] = 0x44;
                *(f32 *)(smoke_data + 0x1C) = 4.0f;
                *(s32 *)(smoke_data + 0x4) = 3;
                smoke_data[0xA] = 0x30;
                smoke_data[0xB] = smoke[0xA];
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = rand_range(-0.9599311f, -1.3962634f);
        yaw = rand_angle();
        dir_from_angles(&spawn, rand_range(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&offset, &camera_position, point);
        vec_set_length(&offset, &offset, 0.3f);
        vec_add_ba(point, point, &offset);
        size = rand_range(20000.0f, 75000.0f);
        glow_pos.x = point->x + rand_range_signed(0.0f, 0.02f);
        glow_pos.y = point->y + rand_range_signed(0.0f, 0.02f);
        glow_pos.z = point->z + rand_range_signed(0.01f, 0.05f);
        if (flag)
            glow = particle_spawn_glow(&glow_pos, &spawn, thran_impact_colour, thran_impact_glow_end_colour, size, 0.1f, rand_int(8, 0x11), 1, 1, -1, one);
        else
            glow = particle_spawn_glow(&glow_pos, &spawn, thran_impact_colour, thran_impact_glow_end_colour, size, 0.1f, rand_int(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow[2] = thran_particle_texture_table[0x16C / 4][1];
    }
}
/* localdecomp:end func_L19_003D2DD8 */
