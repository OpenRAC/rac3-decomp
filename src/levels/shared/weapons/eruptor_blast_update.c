#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/eruptor_blast_update.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q[5];
} EruptorLightTemplate;

/* localdecomp:start func_L01_0038BB10 */
#include "vu0.h"
#include "structs/hero.h"
typedef union { f32 f[4]; vu0_q q; } V_VH;
typedef struct {
    f32 x, y, z, w;
    u8 p10[0x10];
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 p30[0x10];
    f32 f40;
    s32 f44;
    s32 f48;
} __attribute__((aligned(16))) S_2A40_38BB10;
typedef struct { u8 pad[0x140]; f32 x, y; } EruptorCameraView;
typedef struct { u8 pad[0x5C]; u8 *f5C; u8 pad2[0x184 - 0x60]; s32 f184; } EruptorParticleTextures;
typedef struct { u8 pad[0x6C]; f32 f6C; u8 pad2[0xF0 - 0x70]; } __attribute__((aligned(16))) S_5600_38BB10;
typedef struct { u8 pad[0x77]; u8 f77; } S_25C0_38BB10;
typedef struct { u8 pad[0x30]; u8 *f30; u8 pad2[0x60 - 0x34]; } S_0820_38BB10;
typedef struct {
    V_VH v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 i20;
    u8 p24[0xC];
} EruptorHit;
extern struct Hero hero_0038BB10;
extern S_25C0_38BB10 item_weapon_rows;
extern S_2A40_38BB10 camera_transform_0038BB10;
extern EruptorCameraView game_camera;
extern u8 *ball_touched_mobys[];
extern EruptorParticleTextures particle_type_textures;
extern u8 eruptor_rumble_pattern[];
extern S_5600_38BB10 weapon_table_l01[];
extern S_0820_38BB10 D_L01_00290820[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 eruptor_warp_timer;
extern f32 eruptor_ring_scale, D_L01_001DDF34, eruptor_grow_radius, eruptor_dome_scale_y, eruptor_dome_scale_x;
extern s32 eruptor_warp_duration;
__asm__(".extern D_L01_001DDF30, 4");
__asm__(".extern D_L01_001DDF34, 4");
__asm__(".extern D_L01_001DDF38, 4");
__asm__(".extern D_L01_001DDF44, 4");
__asm__(".extern D_L01_001DDF48, 4");
__asm__(".extern D_L01_001DDF4C, 4");
extern s32 hero_ground_carry_check(u8 *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick(s32 *);
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void frame_draw_callback_add(void (*)(u8 *), u8 *);
extern void eruptor_draw_dome();
extern void eruptor_draw_gather(u8 *);
extern void eruptor_draw_grow(u8 *);
extern void eruptor_flash();
extern void eruptor_draw_rings();
extern void eruptor_warp();
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos_0038BB10(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void particle_spawn_streak(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, u32, s32, s32, void *, s32, s32, s32, s32);
extern void eruptor_light(u8 *);
extern f32 vec_length(void *);
extern s32 rumble_start(void *, s32);
extern void dir_from_angles_0038BB10(void *, f32, f32, f32);
extern void debris_spawn(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ball_damage(void *, s32, u8 *, s32, f32);
extern f32 vec_distance(void *, void *);
extern s32 moby_damage_record(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void enemy_bullet_spawn(u8 *, void *, void *, s32, f32);
extern f32 rand_angle(void);
extern s32 sphere_frustum_classify(void *, f32);
extern void damage_info_fill(void *, u8 *, u32, f32, void *);
extern void damage_queue(u8 *, void *);
extern void func_L01_0031B090(u8 *, s32, s32);
extern void moby_remove(u8 *);
typedef struct {
    u8 pad[0x10];
    V_VH v;
    u8 pad2[0x4];
    s32 timer;
    f32 scale;
    s32 damage_timer;
    s32 alpha;
    u8 gap[4];
    s32 rumble;
    s32 intro_timer;
} EruptorBlastVars;
extern void gravity_up(void *, void *);

/* Updates the Eruptor's blast through four phases: gathering, then the explosion (particles,
   rumble, camera shake and fragments thrown at nearby damageable mobys and at random), a short
   shower of sparks, then growing rings that damage what they touch while the damage timer runs,
   and finally removal. */
void eruptor_blast_update(u8 *moby) {
    V_VH a, b, c;
    EruptorHit hit;
    EruptorBlastVars *vars = *(EruptorBlastVars **)(moby + 0x68);
    u8 *pos;

    if (hero_ground_carry_check(moby)) vec_copy_unless_flag(moby + 0x10, moby + 0x10);
    if (timer_tick(&vars->intro_timer) == 0) {
        if (vars->intro_timer >= 0xD) {
            eruptor_dome_scale_y += 0.8f;
            eruptor_dome_scale_x += 0.4f;
        } else {
            eruptor_dome_scale_y -= 0.5f;
            eruptor_dome_scale_x -= 0.3f;
        }
        draw_callback_add(eruptor_draw_dome, moby);
    }
    /* Phase 0: draw the gathering effect until the timer drops below 76, then explode. */
    if (moby[0x20] == 0) {
        s32 i, j, k, m, n, t, bullets_left;
        f32 heading;
        timer_tick(&vars->timer);
        vars->scale -= 0.1f;
        if (vars->timer >= 0x4C) {
            draw_callback2_add(eruptor_draw_gather, moby);
            return;
        }
        draw_callback2_add(eruptor_draw_grow, moby);
        heading = fast_atan2(camera_transform_0038BB10.x - *(f32 *)(moby + 0x10),
                                camera_transform_0038BB10.y - *(f32 *)(moby + 0x14));
        pos = moby + 0x10;
        for (i = 0; i < 50; i++) {
            f32 r1, sz;
            s32 k;
            r1 = angle_add(heading, rand_range_signed(0.0f, 2.268928f));
            a.f[0] = fast_cos_0038BB10(r1) * (rand_range(18.0f, 27.0f) * 0.020000001f);
            a.f[1] = fast_sin(r1) * (rand_range(18.0f, 27.0f) * 0.020000001f);
            a.f[2] = 0.0f;
            a.f[2] = rand_range(0.0f, 14.0f) * 0.020000001f;
            sz = rand_range(0.8f, 1.2f);
            k = rand_int(25, 35);
            particle_spawn_streak(pos, &a, 0x19, 0x3F8080FF, 0x8080FF, (k * 5 + 2) / 6, 0,
                              0.04f, sz, 2.7f, 2.5f);
        }
        particle_spawn_sparkle(pos, 0x1C, 21.0f, 0.1f, 0xBF204080, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 15.0f, 0.1f, 0xBF2040A0, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 10.5f, 0.1f, 0xC0FFFFFF, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 7.5f, 0.1f, 0xB0FFFFFF, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_burst(pos, 0x21, 3.6f, 2.8f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
        particle_spawn_burst(pos, 0x21, 6.8f, 2.8f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
        particle_spawn_burst(pos, 0x21, 8.0f, 6.0f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
        eruptor_light(moby);
        vec_sub_ab(&a, &camera_transform_0038BB10, moby + 0x10);
        {
            s32 d = (s32)(30.0f - vec_length(&a));
            eruptor_warp_duration = d;
            if (d >= 0x1F) eruptor_warp_duration = 0x1E;
            else if (d < 0xF) eruptor_warp_duration = 0xF;
        }
        vars->rumble = rumble_start(eruptor_rumble_pattern, 0);
        camera_transform_0038BB10.f20 = 0.4f;
        camera_transform_0038BB10.f40 = 0.15f;
        camera_transform_0038BB10.f28 = 0x15;
        camera_transform_0038BB10.f48 = 0x15;
        camera_transform_0038BB10.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 r1, r2;
            s32 k;
            r2 = rand_range(0.08726646f, 0.5235988f);
            r1 = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
            dir_from_angles_0038BB10(&b, rand_range(8.0f, 15.0f) * 0.020000001f, r1, r2);
            k = rand_int(0x53, 0x6C);
            debris_spawn(pos, &b, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            s32 ri = (s32)rand_range_signed(2.0f, 6.0f);
            f32 sz, sp, ang;
            s32 k;
            u8 *p;
            b.f[0] = *(f32 *)(moby + 0x10) + rand_range(-0.2f, 0.2f);
            b.f[1] = *(f32 *)(moby + 0x14) + rand_range(-0.2f, 0.2f);
            b.f[2] = *(f32 *)(moby + 0x18) + rand_range(-0.2f, 0.2f);
            sz = rand_range(0.15f, 0.2f);
            sp = rand_range(7.0f, 10.0f);
            ang = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
            c.f[0] = fast_cos_0038BB10(ang) * (sp * 0.020000001f);
            c.f[1] = fast_sin(ang) * (sp * 0.020000001f);
            c.f[2] = 0.0f;
            c.f[2] = rand_range(0.0f, 12.0f) * 0.020000001f;
            k = (rand_int(0x5A, 0x96) * 5 + 2) / 6;
            sz *= 210000.0f;
            p = particle_spawn_sprite(&b, &c, k, 0x273538, ri, 0x7F, 0x7F, sz, sz, 0.00584f, 1);
            if (p != 0) {
                k = rand_below(3);
                p[2] = *(u8 *)(k + particle_type_textures.f184 + 0xA);
                p[3] = 0x44;
            }
        }
        n = ball_damage(pos, 0, moby, 0, 13.0f);
        bullets_left = 10;
        if (n > 10) n = 10;
        if (n > 0) {
            u8 **list = ball_touched_mobys;
            s32 cnt = n;
            for (; cnt != 0; cnt--, list++) {
                if (moby_damage_record(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                if (*list == (u8 *)hero_0038BB10.body_moby) continue;
                if (!(8.0f < vec_distance(pos, *list + 0x10))) continue;
                vec_sub_ab(&b, *list + 0x10, moby + 0x10);
                vec_set_length(&b, &b, rand_range(20.0f, 30.0f) * 0.020000001f);
                enemy_bullet_spawn(moby, pos, &b, 0x10000, 10.0f);
                bullets_left--;
            }
        }
        k = bullets_left + 5;
        for (t = 0; t < k; t++) {
            f32 r2, ang;
            r2 = rand_range(-0.34906584f, 0.2617994f);
            ang = rand_angle();
            dir_from_angles_0038BB10(&b, rand_range(20.0f, 30.0f) * 0.020000001f, ang, r2);
            enemy_bullet_spawn(moby, pos, &b, 0x10000, 10.0f);
        }
        moby[0x20] = 1;
        return;
    }
    if (moby[0x20] == 1) {
        s32 i;
        f32 heading;
        timer_tick(&vars->timer);
        if (vars->timer >= 0x49) {
            pos = moby + 0x10;
            draw_callback2_add(eruptor_flash, moby);
            for (i = 0; i < 100; i++) {
                f32 ang;
                s32 k;
                u8 *p;
                heading = fast_atan2(hero_0038BB10.pos.x - game_camera.x,
                                        hero_0038BB10.pos.y - game_camera.y);
                rand_range_signed(1.0f, 2.0f);
                gravity_up(pos, &b);
                vec_set_length(&b, &b, 0.3f);
                vec_add_ab(&a, &vars->v, &b);
                ang = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
                c.f[0] = fast_cos_0038BB10(ang) * 0.3f;
                c.f[1] = fast_sin(ang) * 0.3f;
                c.f[2] = 0.0f;
                k = (rand_int(0x14, 0x28) * 5 + 2) / 6;
                p = particle_spawn_sprite(&a, &c, k, 0x4080FF, rand_int(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (p != 0) p[2] = *particle_type_textures.f5C;
            }
        } else {
            moby[0x20] = 2;
        }
        return;
    }
    /* Phase 2: grow and damage; the hit radius widens from 3 units as the damage timer counts
       down. */
    if (moby[0x20] == 2) {
        s32 n;
        vars->scale += 0.5f;
        D_L01_001DDF34 += 0.5f;
        eruptor_grow_radius += 0.7f;
        if (1.6f < vars->scale) vars->scale = 1.6f;
        if (timer_tick(&vars->damage_timer) == 0) {
            a.q = ((V_VH *)(moby + 0x10))->q;
            a.f[3] = 2.0f;
            if (sphere_frustum_classify(&a, 100.0f) != -1) {
                if (timer_tick(&eruptor_warp_timer) == 0) frame_draw_callback_add(eruptor_warp, moby);
                eruptor_ring_scale += 0.8f;
                vars->alpha -= 4;
                if (vars->alpha < 0) vars->alpha = 0;
                draw_callback2_add(eruptor_draw_rings, moby);
                draw_callback2_add(eruptor_draw_grow, moby);
            }
            n = ball_damage(moby + 0x10, 0, moby, 0,
                              (1.0f - (f32)vars->damage_timer / 25.0f) * 8.0f + 3.0f);
            if (n > 0) {
                u8 **list = ball_touched_mobys;
                s32 cnt = n;
                for (; cnt != 0; cnt--, list++) {
                    s32 weapon_row;
                    if (moby_damage_record(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                    if (*list == (u8 *)hero_0038BB10.body_moby && *(s16 *)(*list + 0xAA) != 0x1068) continue;
                    if (*(s16 *)(*list + 0xAA) == 0xA5A) continue;
                    vec_sub_ba(&b, *list + 0x10, moby + 0x10);
                    vec_set_length(&b, &b, 1.5f);
                    vec_set_length(&hit, &hit, 2.0f);
                    weapon_row = item_weapon_rows.f77;
                    damage_info_fill(&hit, moby, 0x1030000, weapon_table_l01[weapon_row].f6C, &b);
                    hit.v.q = b.q;
                    hit.b19 = 3;
                    hit.b18 = 5;
                    hit.i20 = 1;
                    hit.v.f[3] = 5627.9248f;
                    hit.h1A = *(u16 *)(*list + 0xAA);
                    damage_queue(*list, &hit);
                    func_L01_0031B090(*list, 0x77, *(s32 *)(moby + 0xB8));
                }
            }
        } else {
            moby[0x20] = 3;
        }
        return;
    }
    if (moby[0x20] == 3) {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            S_0820_38BB10 *e = &D_L01_00290820[i];
            if (e->f30 == moby) e->f30 = 0;
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0038BB10 */

/* localdecomp:start func_L01_0038C9A0 */
/* Sets the moby's phase byte (+0x20) to 3, the phase in which the Eruptor's blast removes
   itself. */
void eruptor_blast_end(u8 *moby) {
    moby[32] = 3;
}
/* localdecomp:end func_L01_0038C9A0 */

/* localdecomp:start func_L01_0038C9B0 */
typedef int s128_9B0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_38C9B0;
typedef struct { f32 x, y, z; } EruptorBandPoint;
typedef struct { f32 u, v; } EruptorBandUv;
extern EruptorBandPoint eruptor_band_points[];
extern s32 eruptor_band_colors[];
extern EruptorBandUv eruptor_band_uvs[];
/* the file's earlier blocks declare it with a 32-bit value; these calls pass the full 64-bit GS register */
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long fx_tex0(s32 a);
extern void fx_strip_vu1_setup(void);
extern f32 angle_wrap_front(f32 a);
extern void fast_cos(f32 a);
extern void dir_from_angles(V4_38C9B0 *v, f32 a, f32 b, f32 c);
extern void vec4_transform(void *a, void *b, void *c);
extern void fx_strip(s32 n, void *a, void *b, void *c, s32 d);

/* eruptor_band: a band of the unit ball, 21 pairs of points, u along it */
void eruptor_band(s128_9B0 *matrix, f32 span, f32 from_lat, f32 to_lat, s32 texture, f32 unused_f, s32 colour, s32 added) {
    V4_38C9B0 point;
    V4_38C9B0 world_point;
    f32 step, longitude, u, to_radians, twenty;
    s32 i, pair;

    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(6, fx_tex0(texture));
    if (added != 0) {
        packet_set_gs_register(0x42, 0x8000000048UL);
    } else {
        packet_set_gs_register(0x42, 0x8000000041UL);
    }
    to_radians = 0.0174532924f;
    fx_strip_vu1_setup();
    twenty = 20.0f;
    step = span * to_radians / twenty;
    for (i = 0; i < 42; i += 2) {
        pair = i / 2;
        longitude = angle_wrap_front((f32)pair * step);
        fast_cos(longitude);
        u = (f32)pair / twenty;
        eruptor_band_colors[i] = colour;
        eruptor_band_colors[i + 1] = colour;
        eruptor_band_uvs[i].u = u;
        eruptor_band_uvs[i].v = 0.0f;
        eruptor_band_uvs[i + 1].u = u;
        eruptor_band_uvs[i + 1].v = 1.0f;
        dir_from_angles(&point, 1.0f, longitude, from_lat * to_radians);
        point.w = 1.0f;
        vec4_transform(&world_point, &point, matrix);
        eruptor_band_points[i].x = world_point.x;
        eruptor_band_points[i].y = world_point.y;
        eruptor_band_points[i].z = world_point.z;
        dir_from_angles(&point, 1.0f, longitude, to_lat * to_radians);
        point.w = 1.0f;
        vec4_transform(&world_point, &point, matrix);
        eruptor_band_points[i + 1].x = world_point.x;
        eruptor_band_points[i + 1].y = world_point.y;
        eruptor_band_points[i + 1].z = world_point.z;
    }
    fx_strip(0x2A, eruptor_band_points, eruptor_band_colors, eruptor_band_uvs, 1);
}
/* localdecomp:end func_L01_0038C9B0 */

/* localdecomp:start func_L01_0038CC38 */
typedef struct {
    S_38C110v velocity;
    u8 pad10[0x2C];
    s32 alpha;
} EruptorDomeVars;
typedef struct {
    u8 pad0[0x10];
    S_38C110v position;
    u8 state;
    u8 pad21[0x47];
    EruptorDomeVars *vars;
    u8 pad6C[0x3E];
    s16 class_id;
} EruptorDomeMoby;
extern f32 eruptor_dome_scale_x, eruptor_dome_scale_y, eruptor_dome_scale_z;
extern s32 eruptor_dome_texture;
__asm__(".extern D_L01_001DDF48, 4");
__asm__(".extern D_L01_001DDF44, 4");
__asm__(".extern D_L01_001DDF40, 4");
__asm__(".extern D_L01_001DDF3C, 4");
extern f32 eruptor_texture_scroll;
/* Draws the blast's dome, a textured ring fan 5 units ahead of the moby along its velocity, with
   alpha from the vars and a scrolling texture. Does nothing unless the moby is a live one of
   class 0x1888. */
void eruptor_draw_dome(EruptorDomeMoby *moby) {
    extern f32 vec_length_xy(S_38C110v *);
    extern f32 fast_atan2(f32,f32);
    extern void matrix_from_angles(s128 *,S_38C110v *);
    extern void vec_scale(s128 *,s128 *,f32);
    extern void fx_ring_fan(s128 *,s32,u32,s32,s32,f32);
    s128 matrix[4];
    S_38C110v pos,velocity,angles,offset;
    EruptorDomeVars *vars;
    long state;
    if (moby != 0 && (state=moby->state) != 0xFE && state != 0xFD && moby->class_id == 0x1888) {
    pos=moby->position;
    vars=moby->vars;
    velocity=vars->velocity;
    angles.x=0.0f;
    angles.y=-fast_atan2(vec_length_xy(&velocity),velocity.z) + -1.5707963705062866f;
    angles.z=fast_atan2(velocity.x,velocity.y);
    angles.w=1.0f;
    matrix_from_angles(matrix,&angles);
    offset=vars->velocity;
    vec_scale((s128 *)&offset,(s128 *)&offset,5.0f);
    vec_add_ab(&pos,&pos,&offset);
    *(S_38C110v *)&matrix[3]=pos;
    vec_scale(&matrix[0],&matrix[0],eruptor_dome_scale_x);
    vec_scale(&matrix[1],&matrix[1],eruptor_dome_scale_y);
    vec_scale(&matrix[2],&matrix[2],eruptor_dome_scale_z);
    eruptor_texture_scroll += 0.2f;
    if (eruptor_texture_scroll >= 7.0f) eruptor_texture_scroll -= 7.0f;
    fx_ring_fan(matrix,eruptor_dome_texture,(vars->alpha * 3 << 24) | 0x008080FF,4,1,eruptor_texture_scroll);
    }
}
/* localdecomp:end func_L01_0038CC38 */

/* localdecomp:start func_L01_0038CDC8 */
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
} EruptorWarpMoby;

/* The warp's timer, set at the spawn from the last burst's 30 less its distance from the camera,
   kept within 15 to 30 (0x1E1F9C on NTSC-U) */
extern s32 eruptor_warp_timer;
extern void eruptor_warp_draw(void *position, s32 texture, s32 alpha, f32 a, f32 b, f32 c, f32 d);

/* eruptor_warp: the screen warp while its timer runs, as the Shock Cannon's: texture 66 at
   5 x the timer; the four floats (1, 0, 0, 0.9) aren't read */
void eruptor_warp(EruptorWarpMoby *blast) {
    eruptor_warp_draw(blast->position, 0x42, eruptor_warp_timer * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_0038CDC8 */

/* localdecomp:start func_L01_0038CE18 */
extern s32 video_wide_buffer;
extern s16 screen_state[];
extern s32 eruptor_warp_texture;
__asm__(".extern D_L01_001DDF50, 4");
extern s32 eruptor_warp_copy_color;
__asm__(".extern D_L01_001DDF54, 4");
extern s32 eruptor_warp_blend_a;
__asm__(".extern D_L01_001DDF58, 4");
extern s32 eruptor_warp_blend_b;
__asm__(".extern D_L01_001DDF5C, 4");
extern s32 eruptor_warp_blend_c;
__asm__(".extern D_L01_001DDF60, 4");
extern s32 eruptor_warp_blend_d;
__asm__(".extern D_L01_001DDF64, 4");
extern s32 eruptor_warp_copy_blend_a;
__asm__(".extern D_L01_001DDF68, 4");
extern s32 eruptor_warp_copy_blend_b;
__asm__(".extern D_L01_001DDF6C, 4");
extern s32 eruptor_warp_copy_blend_c;
__asm__(".extern D_L01_001DDF70, 4");
extern s32 eruptor_warp_copy_blend_d;
__asm__(".extern D_L01_001DDF74, 4");
extern s32 eruptor_warp_copy_u0;
__asm__(".extern D_L01_001DDF78, 4");
extern s32 eruptor_warp_copy_v0;
__asm__(".extern D_L01_001DDF7C, 4");
extern s32 eruptor_warp_copy_u1;
__asm__(".extern D_L01_001DDF80, 4");
extern s32 eruptor_warp_copy_v1;
__asm__(".extern D_L01_001DDF84, 4");
extern s32 eruptor_warp_copy_texture;
__asm__(".extern D_L01_001DDF88, 4");
extern void gs_alpha_blend_state_add(void);
/* the file's earlier blocks declare it with a 32-bit value; these calls pass the full 64-bit GS register */
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long fx_tex0(s32 a);
extern void fx_screen_rect_textured(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, long i, long j);

/* eruptor_warp_draw: the screen warp, texture 66 into the frame's alpha in four mirrored quarters, then the frame's copy mixed in */
void eruptor_warp_draw(void *position, s32 texture, s32 alpha, f32 a, f32 b, f32 c, f32 d) {
    long tex, col;

    gs_alpha_blend_state_add();
    if (video_wide_buffer != 0) {
        eruptor_warp_copy_texture = -1;
        eruptor_warp_copy_u1 = 0xEC;
        eruptor_warp_copy_v1 = 0xF0;
    }
    ((void (*)(s32, long))packet_set_gs_register)(0x47, 0x513F1);
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)eruptor_warp_blend_a | ((long)eruptor_warp_blend_b << 2) | ((long)eruptor_warp_blend_c << 4) | ((long)eruptor_warp_blend_d << 6)) | (0x8000L << 24));
    tex = fx_tex0(eruptor_warp_texture);
    col = (s32)((alpha << 24) | 0x7F7F7F);
    fx_screen_rect_textured(0, 0, (s32)((f32)screen_state[0xA8] * 0.5f), (s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(screen_state[0xA8], 0, -(s32)((f32)screen_state[0xA8] * 0.5f), (s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(0, screen_state[0xA9], (s32)((f32)screen_state[0xA8] * 0.5f), -(s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    fx_screen_rect_textured(screen_state[0xA8], screen_state[0xA9], -(s32)((f32)screen_state[0xA8] * 0.5f), -(s32)((f32)screen_state[0xA9] * 0.5f), 0, 0, 0xFF, 0xFF, col, tex);
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)eruptor_warp_blend_a | ((long)eruptor_warp_blend_b << 2) | ((long)eruptor_warp_blend_c << 4) | ((long)eruptor_warp_blend_d << 6)) | (0x8000L << 24));
    ((void (*)(s32, long))packet_set_gs_register)(0x42, ((long)eruptor_warp_copy_blend_a | ((long)eruptor_warp_copy_blend_b << 2) | ((long)eruptor_warp_copy_blend_c << 4) | ((long)eruptor_warp_copy_blend_d << 6)) | (0x8000L << 24));
    fx_screen_rect_textured(0, 0, screen_state[0xA8], screen_state[0xA9], eruptor_warp_copy_u0, eruptor_warp_copy_v0, eruptor_warp_copy_u1, eruptor_warp_copy_v1, eruptor_warp_copy_color, fx_tex0(eruptor_warp_copy_texture));
}
/* localdecomp:end func_L01_0038CE18 */

/* localdecomp:start func_L01_0038D108 */
extern void eruptor_ring_narrow_0038D108(void *);
extern void eruptor_draw_rings(void *);

extern void eruptor_ring_wide_0038D108();
/* Draws the Eruptor's wide and narrow rings. */
void eruptor_draw_rings(void *moby) {
    eruptor_ring_wide_0038D108(moby);
    eruptor_ring_narrow_0038D108(moby);
}
/* localdecomp:end func_L01_0038D108 */

/* localdecomp:start func_L01_0038D138 */
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s16 screen_state[];

/* Draws a full-screen rectangle with additive blending: the Eruptor's flash. */
void eruptor_flash(void) {
    packet_set_gs_register(66, 72);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], (s32)0x80808080);
}
/* localdecomp:end func_L01_0038D138 */

/* localdecomp:start func_L01_0038D180 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} EruptorQuadPacket;
typedef struct {
    EruptorQuadPacket draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} EruptorQuadWork;
typedef int u128_0038D180 __attribute__((mode(TI)));
extern vu0_v4 camera_transform;
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length_0038D180(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale_0038D180(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* Draws a camera-facing quad of the given size at position, pulled offset units toward the
   camera and rotated by angle, then draws it again with the frame as its texture, the screen
   coordinates scaled by stretch about the center, which bends what is behind it. */
void eruptor_magnify_quad(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch) {
    EruptorQuadWork work;
    s32 i;
    fx_quad_setup(&work.draw, texture, 1, 0x80);
    work.draw.tag = 0x800000004A;
    work.draw.color[3] = 0x80808080;
    work.draw.color[2] = 0x80808080;
    work.draw.color[1] = 0x80808080;
    work.draw.color[0] = 0x80808080;
    *(u128_0038D180 *)&work.pos = *(u128_0038D180 *)position;
    work.draw.uv[0][0] = 0; work.draw.uv[0][1] = 0;
    work.draw.uv[1][0] = 0; work.draw.uv[1][1] = 1;
    work.draw.uv[2][0] = 1; work.draw.uv[2][1] = 0;
    work.draw.uv[3][0] = 1; work.draw.uv[3][1] = 1;
    vec_sub_ab(&work.basis[0], &camera_transform, &work.pos);
    vec_set_length_0038D180(&work.basis[0], &work.basis[0], 1.0f);
    vec3_cross(&work.basis[1], &work.basis[0], &hero_gravity_down);
    vec_set_length_0038D180(&work.basis[1], &work.basis[1], 1.0f);
    vec3_cross(&work.basis[2], &work.basis[1], &work.basis[0]);
    if (angle != 0.0f) {
        *(u128_0038D180 *)&work.delta = 0;
        work.delta.x = angle;
        mat3_from_euler_vu0(work.matrix, &work.delta);
        matrix_multiply(work.basis, work.basis, work.matrix);
    }
    vec_scale_0038D180(&work.delta, work.basis, offset);
    vec_add_ab(&work.pos, &work.pos, &work.delta);
    for (i = 0; i < 4; i++) {
        vec_scale_0038D180(&work.draw.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&work.draw.v[i], &work.draw.v[i], work.basis);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&work.draw, 0, 0);
    {
        s32 k;
        s32 j;
        *(u128_0038D180 *)&work.matrix[0] = *(u128_0038D180 *)&work.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&work.matrix[0], &work.matrix[0], &work.draw.v[k]);
        vec_scale_0038D180(&work.matrix[0], &work.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ab(&work.matrix[1], &work.draw.v[j], &work.matrix[0]);
            vec_scale_0038D180(&work.matrix[1], &work.matrix[1], stretch);
            vec_add_ab(&work.matrix[1], &work.matrix[0], &work.matrix[1]);
            world_to_screen_uv(&work.matrix[1], &work.draw.uv[j][0], &work.draw.uv[j][1]);
        }
    }
    fx_quad_setup(&work.draw, -1, 1, 0x80);
    work.draw.tag = 0x2000000054;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&work.draw, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0038D180 */

/* localdecomp:start func_L01_0038D498 */


extern void matrix_from_angles(s128 *, S_38C110v *);
extern void mat4_multiply(s128 *, void *, s128 *);
extern void vec_scale(s128 *, s128 *, f32);
extern void eruptor_band(s128 *, f32, f32, f32, s32, f32, s32, s32);

/* Builds a matrix that turns by spin about the z axis in the given orientation, scales it by
   radius and places it at position, then draws the latitude band from from_lat to to_lat degrees
   of a sphere with it, additively. */
void eruptor_band_place(S_38C110v *position, void *orientation, f32 spin, f32 radius, f32 from_lat, f32 to_lat, s32 texture, s32 colour, f32 unused, f32 span) {
    S_38C110v angles;
    s128 m1[4];
    s128 m2[4];

    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = spin;
    angles.w = 1.0f;
    matrix_from_angles(m1, &angles);
    mat4_multiply(m2, orientation, m1);
    vec_scale(&m2[0], &m2[0], radius);
    vec_scale(&m2[1], &m2[1], radius);
    vec_scale(&m2[2], &m2[2], radius);
    *(S_38C110v *)&m2[3] = *position;
    eruptor_band(m2, span, from_lat, to_lat, texture, unused, colour, 1);
}
/* localdecomp:end func_L01_0038D498 */

/* localdecomp:start func_L01_0038D5C0 */
#include "vu0.h"
extern u8 *hero_moby[];
extern f32 eruptor_texture_scroll;
extern f32 eruptor_band_angle_2_0038D5C0;
__asm__(".extern D_L01_001E1F24_0038D5C0, 4");
extern f32 eruptor_band_angle_6_0038D5C0;
__asm__(".extern D_L01_001E1F34_0038D5C0, 4");
extern f32 eruptor_band_angle_9;
__asm__(".extern D_L01_001E1F40, 4");
extern f32 eruptor_band_angle_10;
__asm__(".extern D_L01_001E1F44, 4");
extern f32 eruptor_band_angle_11;
__asm__(".extern D_L01_001E1F48, 4");
extern f32 eruptor_band_angle_1;
extern f32 eruptor_grow_radius;
__asm__(".extern D_L01_001DDF38, 4");
extern f32 eruptor_spin_angle_1;
__asm__(".extern D_L01_001DDF94, 4");
extern f32 eruptor_spin_angle_2;
__asm__(".extern D_L01_001DDF98, 4");
extern f32 eruptor_spin_angle_3;
__asm__(".extern D_L01_001DDF9C, 4");
extern f32 eruptor_spin_angle_4;
__asm__(".extern D_L01_001DDFA0, 4");
extern f32 eruptor_spin_angle_5;
__asm__(".extern D_L01_001DDFA4, 4");
extern f32 eruptor_spin_angle_6;
__asm__(".extern D_L01_001DDFA8, 4");
extern f32 eruptor_band_angle_3;
__asm__(".extern D_L01_001E1F28, 4");
extern f32 eruptor_band_angle_4;
__asm__(".extern D_L01_001E1F2C, 4");
extern f32 eruptor_band_angle_5;
__asm__(".extern D_L01_001E1F30, 4");
extern s32 eruptor_band_outer_texture;
__asm__(".extern D_L01_001DDF90, 4");
extern f32 eruptor_band_angle_7;
extern f32 eruptor_band_angle_8;
extern f32 eruptor_band_angle_12;
extern s32 D_L01_001DDF8C_0038D5C0;
__asm__(".extern D_L01_001DDF8C_0038D5C0, 4");
typedef struct { u8 pad[40]; f32 scale; s32 damage_timer; } EruptorGatherVars;
/* Draws the Eruptor's gathering ball: spinning billboards and masked discs sized by the blast's
   scale, two magnifying quads, and twelve rotating sphere bands in two colors. */
void eruptor_draw_gather(u8 *moby) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(s128 *, S_38C110v *);
    extern void fx_masked_disc(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32);
    extern void eruptor_magnify_quad(void *, s32, f32, f32, f32, f32);
    extern void eruptor_band_place(S_38C110v *, void *, f32, f32, f32, f32, s32, s32, f32, f32);
    s128 matrix[4];
    S_38C110v rotation;
    S_38C110v difference;
    EruptorGatherVars *vars = *(EruptorGatherVars **)(moby + 0x68);
    S_38C110v *position = (S_38C110v *)(moby + 0x10);
    s32 color, color2;
    eruptor_spin_angle_1 = angle_add(eruptor_spin_angle_1, rand_range(-1.0f, -2.0f) * 0.01745329238474369f);
    eruptor_spin_angle_4 = angle_add(eruptor_spin_angle_4, rand_range(-2.0f, -4.0f) * 0.01745329238474369f);
    eruptor_spin_angle_2 = angle_add(eruptor_spin_angle_2, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    eruptor_spin_angle_5 = angle_add(eruptor_spin_angle_5, rand_range(-3.0f, -5.0f) * 0.01745329238474369f);
    eruptor_spin_angle_3 = angle_add(eruptor_spin_angle_3, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    eruptor_spin_angle_6 = angle_add(eruptor_spin_angle_6, rand_range(-1.0f, -4.0f) * 0.01745329238474369f);
    fx_billboard(position, 0x49, 0x7F400505, 0, vars->scale * 1.2f, 0.01f, eruptor_spin_angle_5);
    fx_billboard(position, 0x49, 0x7F200505, 0, vars->scale * 1.1f, 0.01f, -eruptor_spin_angle_6);
    fx_billboard(position, 0x49, 0x7F400505, 0, vars->scale * 0.9f, 0.01f, eruptor_spin_angle_4);
    fx_billboard(position, 0x49, 0x7F200505, 0, vars->scale, 0.01f, -eruptor_spin_angle_4);
    fx_billboard(position, 0x4A, 0x7F400505, 0, vars->scale * 1.2f, 0.01f, -eruptor_spin_angle_5);
    fx_billboard(position, 0x4A, 0x7F200505, 0, vars->scale * 1.1f, 0.01f, eruptor_spin_angle_6);
    fx_billboard(position, 0x4A, 0x7F400505, 0, vars->scale * 0.9f, 0.01f, -eruptor_spin_angle_4);
    fx_billboard(position, 0x4A, 0x7F200505, 0, vars->scale, 0.01f, eruptor_spin_angle_4);
    fx_masked_disc(position, 0x47, 0x48, 0x353200FF, vars->scale * 1.4f, 1.0f, 1.0f, eruptor_spin_angle_1, -eruptor_spin_angle_4, 0.0f, 1);
    fx_masked_disc(position, 0x47, 0x48, 0x35204080, vars->scale * 1.4f, 1.0f, 1.0f, -eruptor_spin_angle_2, eruptor_spin_angle_5, 0.05f, 1);
    fx_masked_disc(position, 0x47, 0x48, 0x3520207F, vars->scale * 1.4f, 1.0f, 1.0f, eruptor_spin_angle_3, -eruptor_spin_angle_6, 0.1f, 1);
    eruptor_magnify_quad(position, 0x36, vars->scale * 2.1f, 0.0f, eruptor_spin_angle_5, 0.8f);
    eruptor_magnify_quad(position, 0x36, vars->scale * 2.1f, 0.0f, -eruptor_spin_angle_5, 0.8f);
    vec_sub_ab(&difference, moby + 0x10, hero_moby[0] + 0x10);
    rotation.x = 0.0f;
    rotation.y = fast_atan2(vec_length_xy(&difference), difference.z) + -0.3490658402442932f;
    rotation.z = fast_atan2(difference.x, difference.y);
    rotation.w = 1.0f;
    matrix_from_angles(matrix, &rotation);
    color = ((vars->damage_timer * 6) << 24) | 0x204080;
    eruptor_band_angle_1 = angle_add(eruptor_band_angle_1, 0.296705961227417f);
    eruptor_band_place(position, matrix, eruptor_band_angle_1, vars->scale * 1.5f, 25.0f, 35.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_2_0038D5C0 = angle_add(eruptor_band_angle_2_0038D5C0, 0.3839724361896515f);
    eruptor_band_place(position, matrix, eruptor_band_angle_2_0038D5C0, vars->scale * 1.7f, 10.0f, 20.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_3 = angle_add(eruptor_band_angle_3, 0.4712388813495636f);
    eruptor_band_place(position, matrix, eruptor_band_angle_3, vars->scale + vars->scale, -2.0f, 7.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_4 = angle_add(eruptor_band_angle_4, 0.5061454772949219f);
    eruptor_band_place(position, matrix, eruptor_band_angle_4, vars->scale * 1.8f, -5.0f, -10.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_5 = angle_add(eruptor_band_angle_5, 0.45378559827804565f);
    eruptor_band_place(position, matrix, eruptor_band_angle_5, vars->scale * 1.7f, -12.0f, -18.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_6_0038D5C0 = angle_add(eruptor_band_angle_6_0038D5C0, 0.3839724361896515f);
    eruptor_band_place(position, matrix, eruptor_band_angle_6_0038D5C0, vars->scale * 1.5f, 5.0f, 15.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    color2 = ((vars->damage_timer * 7) << 24) | 0x108080;
    eruptor_band_angle_7 = angle_add(eruptor_band_angle_7, 0.12217304855585098f);
    eruptor_band_place(position, matrix, eruptor_band_angle_7, vars->scale * 1.5f, 25.0f, 35.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
    eruptor_band_angle_8 = angle_add(eruptor_band_angle_8, 0.20943951606750488f);
    eruptor_band_place(position, matrix, eruptor_band_angle_8, vars->scale * 1.7f, 10.0f, 20.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
    eruptor_band_angle_9 = angle_add(eruptor_band_angle_9, 0.296705961227417f);
    eruptor_band_place(position, matrix, eruptor_band_angle_9, vars->scale + vars->scale, -2.0f, 7.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
    eruptor_band_angle_10 = angle_add(eruptor_band_angle_10, 0.33161255717277527f);
    eruptor_band_place(position, matrix, eruptor_band_angle_10, vars->scale * 1.8f, -5.0f, -10.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
    eruptor_band_angle_11 = angle_add(eruptor_band_angle_11, 0.27925267815589905f);
    eruptor_band_place(position, matrix, eruptor_band_angle_11, vars->scale * 1.7f, -12.0f, -18.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
    eruptor_band_angle_12 = angle_add(eruptor_band_angle_12, 0.20943951606750488f);
    eruptor_band_place(position, matrix, eruptor_band_angle_12, vars->scale * 1.5f, 5.0f, 15.0f, eruptor_band_outer_texture, color2, eruptor_texture_scroll, 90.0f);
}
/* localdecomp:end func_L01_0038D5C0 */

/* localdecomp:start func_L01_0038DF00 */
extern u8 *hero_moby[];
extern f32 eruptor_texture_scroll;
extern f32 eruptor_band_angle_1;
extern f32 eruptor_band_angle_2;
extern f32 eruptor_band_angle_6;
extern f32 eruptor_grow_radius;
__asm__(".extern D_L01_001DDF38, 4");
extern f32 eruptor_spin_angle_1;
__asm__(".extern D_L01_001DDF94, 4");
extern f32 eruptor_spin_angle_2;
__asm__(".extern D_L01_001DDF98, 4");
extern f32 eruptor_spin_angle_3;
__asm__(".extern D_L01_001DDF9C, 4");
extern f32 eruptor_spin_angle_4;
__asm__(".extern D_L01_001DDFA0, 4");
extern f32 eruptor_spin_angle_5;
__asm__(".extern D_L01_001DDFA4, 4");
extern f32 eruptor_spin_angle_6;
__asm__(".extern D_L01_001DDFA8, 4");
extern f32 eruptor_band_angle_3;
__asm__(".extern D_L01_001E1F28, 4");
extern f32 eruptor_band_angle_4;
__asm__(".extern D_L01_001E1F2C, 4");
extern f32 eruptor_band_angle_5;
__asm__(".extern D_L01_001E1F30, 4");
extern s32 D_L01_001DDF8C_0038D5C0;
__asm__(".extern D_L01_001DDF8C_0038D5C0, 4");
typedef struct { u8 pad[40]; f32 scale; s32 damage_timer; } EruptorGrowVars;
/* Draws the Eruptor's growing blast: billboards and six rotating sphere bands, sized by the
   blast's scale and a radius that grows each frame. */
void eruptor_draw_grow(u8 *moby) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(s128 *, S_38C110v *);
    extern void eruptor_band_place_0038DF00(S_38C110v *, void *, f32, f32, f32, f32, s32, s32, f32, f32);
    s128 matrix[4];
    S_38C110v rotation;
    S_38C110v difference;
    EruptorGrowVars *vars = *(EruptorGrowVars **)(moby + 0x68);
    S_38C110v *position = (S_38C110v *)(moby + 0x10);
    s32 color;
    eruptor_spin_angle_1 = angle_add(eruptor_spin_angle_1, rand_range(-1.0f, -2.0f) * 0.01745329238474369f);
    eruptor_spin_angle_4 = angle_add(eruptor_spin_angle_4, rand_range(-2.0f, -4.0f) * 0.01745329238474369f);
    eruptor_spin_angle_2 = angle_add(eruptor_spin_angle_2, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    eruptor_spin_angle_5 = angle_add(eruptor_spin_angle_5, rand_range(-3.0f, -5.0f) * 0.01745329238474369f);
    eruptor_spin_angle_3 = angle_add(eruptor_spin_angle_3, rand_range(-1.0f, -3.0f) * 0.01745329238474369f);
    eruptor_spin_angle_6 = angle_add(eruptor_spin_angle_6, rand_range(-1.0f, -4.0f) * 0.01745329238474369f);
    fx_billboard(position, 76, (vars->damage_timer << 26) | 0x200505, 0, eruptor_grow_radius * 1.2f, 0.01f, eruptor_spin_angle_5);
    fx_billboard(position, 76, (vars->damage_timer << 26) | 0xFF0032, 0, vars->scale * 0.5f, 0.01f, -eruptor_spin_angle_4);
    fx_billboard(position, 76, (vars->damage_timer << 26) | 0x300505, 0, vars->scale * 0.2f, 0.01f, eruptor_spin_angle_4);
    fx_billboard(position, 75, 0x2F204080, 0, vars->scale * 0.6f, 0.01f, eruptor_spin_angle_5);
    fx_billboard(position, 57, ((vars->damage_timer * 7) << 24) | 0x2040FF, 1, vars->scale * 3.0f, 0.01f, eruptor_spin_angle_1);
    fx_billboard(position, 57, ((vars->damage_timer * 7) << 24) | 0x2040FF, 1, vars->scale * 3.0f, 0.01f, eruptor_spin_angle_2);
    vec_sub_ab(&difference, position, hero_moby[0] + 0x10);
    rotation.x = 0.0f;
    rotation.y = fast_atan2(vec_length_xy(&difference), difference.z) + -0.3490658402442932f;
    rotation.z = fast_atan2(difference.x, difference.y);
    rotation.w = 1.0f;
    matrix_from_angles(matrix, &rotation);
    color = ((vars->damage_timer * 6) << 24) | 0x204080;
    eruptor_band_angle_1 = angle_add(eruptor_band_angle_1, 0.296705961227417f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_1, (eruptor_grow_radius * 1.5f) * 0.4f, 25.0f, 35.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_2 = angle_add(eruptor_band_angle_2, 0.3839724361896515f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_2, (eruptor_grow_radius * 1.7f) * 0.4f, 10.0f, 20.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_3 = angle_add(eruptor_band_angle_3, 0.4712388813495636f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_3, (eruptor_grow_radius + eruptor_grow_radius) * 0.4f, -2.0f, 7.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_4 = angle_add(eruptor_band_angle_4, 0.5061454772949219f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_4, (eruptor_grow_radius * 1.8f) * 0.4f, -5.0f, -10.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_5 = angle_add(eruptor_band_angle_5, 0.45378559827804565f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_5, (eruptor_grow_radius * 1.7f) * 0.4f, -12.0f, -18.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
    eruptor_band_angle_6 = angle_add(eruptor_band_angle_6, 0.3839724361896515f);
    eruptor_band_place_0038DF00(position, matrix, eruptor_band_angle_6, (eruptor_grow_radius * 1.5f) * 0.4f, 5.0f, 15.0f, D_L01_001DDF8C_0038D5C0, color, eruptor_texture_scroll, 180.0f);
}
/* localdecomp:end func_L01_0038DF00 */

LINKER_REMNANT("asm/levels", func_L01_0038E4C8);

/* localdecomp:start func_L01_0038E4D0 */
typedef struct {
    s128 vertices[4];
    s32 colors[4];
    f32 uv[4][2];
    unsigned long zero, texture, alpha, test;
} EruptorWideRingPacket;
extern s32 eruptor_ring_texture, eruptor_ring_blend_b, eruptor_ring_blend_a;
extern s32 eruptor_ring_blend_c, eruptor_ring_blend_d, eruptor_ring_blend_fix, eruptor_ring_color;
extern f32 eruptor_ring_scale;
__asm__(".extern D_L01_001DDFC0, 4");
__asm__(".extern D_L01_001DDFB0, 4");
__asm__(".extern D_L01_001DDFAC, 4");
__asm__(".extern D_L01_001DDFB4, 4");
__asm__(".extern D_L01_001DDFB8, 4");
__asm__(".extern D_L01_001DDFBC, 4");
__asm__(".extern D_L01_001DDFC4, 4");
__asm__(".extern D_L01_001DDF30, 4");
extern s16 eruptor_ring_quads[][8];
extern s128 eruptor_ring_vertices[];
extern f32 eruptor_ring_uvs_u[][2];
extern f32 eruptor_ring_uvs_v[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } EruptorWideRingHeroView;
extern EruptorWideRingHeroView hero;
__asm__(".extern D_001A4BE0, 16");
static __inline__ s128 *camera_0038E4D0(EruptorWideRingHeroView *base) {
    return (s128 *)(base->moby + 0xC0);
}
/* Draws the Eruptor's wide ring: 64 textured quads turned by the hero's matrix, twice the radius
   at +0x34 of the vars and lifted 0.25 units along the up vector at the blast. */
void eruptor_ring_wide(u8 *moby) {
    extern unsigned long fx_tex0(s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void vec_rotate_by_matrix(s128 *, s128 *, s128 *);
    extern void fx_quad_draw(void *, s32, s32);
    EruptorWideRingPacket packet;
    s128 matrix[3];
    s128 lift;
    f32 *u, *v;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i, j, uv_index;
    packet.texture = fx_tex0(eruptor_ring_texture);
    packet.test = (unsigned long)eruptor_ring_blend_a |
        ((unsigned long)eruptor_ring_blend_b << 2) |
        ((unsigned long)eruptor_ring_blend_c << 4) |
        ((unsigned long)eruptor_ring_blend_d << 6) |
        ((unsigned long)eruptor_ring_blend_fix << 32);
    packet.alpha = 0xFF9000000260UL;
    qzero(&matrix[0]);
    qzero(&matrix[1]);
    qzero(&matrix[2]);
    packet.zero = 0;
    ((f32 *)&matrix[0])[0] = *(f32 *)(vars + 0x34) * 2.0f;
    ((f32 *)&matrix[1])[1] = *(f32 *)(vars + 0x34) * 2.0f;
    ((f32 *)&matrix[2])[2] = *(f32 *)(vars + 0x34) * 0.25f;
    packet.colors[3] = eruptor_ring_color + (*(s32 *)(vars + 0x30) << 24);
    packet.colors[2] = packet.colors[3];
    packet.colors[1] = packet.colors[3];
    packet.colors[0] = packet.colors[3];
    gravity_direction(vars + 0x10, &lift, 1);
    vec_scale(&lift, &lift, 0.25f);
    u = &packet.uv[0][0];
    v = &packet.uv[0][1];
    for (i = 0; i < 64; i++) {
        f32 *vp = v, *up = u;
        s16 *entry = eruptor_ring_quads[i];
        s128 *vertex = packet.vertices;
        j = 3;
        do {
            uv_index = entry[1];
            vec_scale(vertex, &eruptor_ring_vertices[entry[0]], eruptor_ring_scale);
            j--;
            entry += 2;
            *up = eruptor_ring_uvs_u[uv_index][0];
            *vp = eruptor_ring_uvs_v[uv_index][0];
            up += 2;
            vec_rotate_by_matrix(vertex, vertex, matrix);
            vp += 2;
            vec_rotate_by_matrix(vertex, vertex, camera_0038E4D0(&hero));
            vec_add_ab(vertex, vertex, vars + 0x10);
            vec_add_ab(vertex, vertex, &lift);
            vertex++;
        } while (j >= 0);
        fx_quad_draw(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_0038E4D0 */

/* localdecomp:start func_L01_0038E720 */
typedef struct {
    s128 vertices[4];
    s32 colors[4];
    f32 uv[4][2];
    unsigned long zero, texture, alpha, test;
} EruptorNarrowRingPacket;
extern s32 eruptor_ring_texture, eruptor_ring_blend_b, eruptor_ring_blend_a;
extern s32 eruptor_ring_blend_c, eruptor_ring_blend_d, eruptor_ring_blend_fix, eruptor_ring_color;
extern f32 eruptor_ring_scale;
__asm__(".extern D_L01_001DDFC0, 4");
__asm__(".extern D_L01_001DDFB0, 4");
__asm__(".extern D_L01_001DDFAC, 4");
__asm__(".extern D_L01_001DDFB4, 4");
__asm__(".extern D_L01_001DDFB8, 4");
__asm__(".extern D_L01_001DDFBC, 4");
__asm__(".extern D_L01_001DDFC4, 4");
__asm__(".extern D_L01_001DDF30, 4");
extern s16 eruptor_ring_quads[][8];
extern s128 eruptor_ring_vertices[];
extern f32 eruptor_ring_uvs_u[][2];
extern f32 eruptor_ring_uvs_v[][2];
typedef struct { u8 pad[0x25C0]; u8 *moby; } EruptorNarrowRingHeroView;
extern EruptorNarrowRingHeroView hero_0038E720;
__asm__(".extern D_001A4BE0_0038E720, 16");
static __inline__ s128 *camera_0038E720(EruptorNarrowRingHeroView *base) {
    return (s128 *)(base->moby + 0xC0);
}
/* Draws the Eruptor's narrow ring: as the wide one, but at the radius itself and half as tall. */
void eruptor_ring_narrow(u8 *moby) {
    extern unsigned long fx_tex0(s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(s128 *, s128 *, f32);
    extern void vec_rotate_by_matrix(s128 *, s128 *, s128 *);
    extern void fx_quad_draw(void *, s32, s32);
    EruptorNarrowRingPacket packet;
    s128 matrix[3];
    s128 lift;
    f32 *u, *v;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i, j, uv_index;
    packet.texture = fx_tex0(eruptor_ring_texture);
    packet.test = (unsigned long)eruptor_ring_blend_a |
        ((unsigned long)eruptor_ring_blend_b << 2) |
        ((unsigned long)eruptor_ring_blend_c << 4) |
        ((unsigned long)eruptor_ring_blend_d << 6) |
        ((unsigned long)eruptor_ring_blend_fix << 32);
    packet.alpha = 0xFF9000000260UL;
    qzero(&matrix[0]);
    qzero(&matrix[1]);
    qzero(&matrix[2]);
    packet.zero = 0;
    ((f32 *)&matrix[0])[0] = *(f32 *)(vars + 0x34);
    ((f32 *)&matrix[1])[1] = *(f32 *)(vars + 0x34);
    ((f32 *)&matrix[2])[2] = *(f32 *)(vars + 0x34) * 0.125f;
    packet.colors[3] = eruptor_ring_color + (*(s32 *)(vars + 0x30) << 24);
    packet.colors[2] = packet.colors[3];
    packet.colors[1] = packet.colors[3];
    packet.colors[0] = packet.colors[3];
    gravity_direction(vars + 0x10, &lift, 1);
    vec_scale(&lift, &lift, 0.25f);
    u = &packet.uv[0][0];
    v = &packet.uv[0][1];
    for (i = 0; i < 64; i++) {
        f32 *vp = v, *up = u;
        s16 *entry = eruptor_ring_quads[i];
        s128 *vertex = packet.vertices;
        j = 3;
        do {
            uv_index = entry[1];
            vec_scale(vertex, &eruptor_ring_vertices[entry[0]], eruptor_ring_scale);
            j--;
            entry += 2;
            *up = eruptor_ring_uvs_u[uv_index][0];
            *vp = eruptor_ring_uvs_v[uv_index][0];
            up += 2;
            vec_rotate_by_matrix(vertex, vertex, matrix);
            vp += 2;
            vec_rotate_by_matrix(vertex, vertex, camera_0038E720(&hero_0038E720));
            vec_add_ab(vertex, vertex, vars + 0x10);
            vec_add_ab(vertex, vertex, &lift);
            vertex++;
        } while (j >= 0);
        fx_quad_draw(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_0038E720 */

/* localdecomp:start func_L01_0038E968 */

extern EruptorLightTemplate eruptor_light_template;
extern void light_moby_spawn(EruptorLightTemplate *, u8 *, s32, s32);

/* Spawns a light at the moby's position from a fixed template. */
void eruptor_light(u8 *moby) {
    EruptorLightTemplate light = eruptor_light_template;

    light_moby_spawn(&light, moby + 16, 0, 0);
}
/* localdecomp:end func_L01_0038E968 */

/* localdecomp:start func_L01_0038E9C8 */
#include "vu0.h"
extern s32 glow_strand_burst_timer[];
extern u8 D_L01_0038EB80[];
/* Updates a glow-strand effect moby: sets up its strands on the first frame, throws 10 fire
   streaks a frame from its position while a 4-frame timer runs and the word at +8 of its vars is
   0, and adds its draw callback. */
void glow_strand_update(u8 *moby) {
    extern void glow_strands_init(u8 *);
    extern s32 timer_tick(s32 *);
    extern f32 rand_range(f32, f32);
    extern u8 *func_L01_004660F8(void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void draw_callback_add_0038E9C8(void *, void *);
    vu0_v4 velocity;
    u8 *particle;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    if (!moby[0x20]) {
        glow_strands_init(moby);
        moby[0x20] = 1;
        glow_strand_burst_timer[0] = 4;
        *(f32 *)(vars + 4) = 0.5f;
    }
    if (!timer_tick(glow_strand_burst_timer) && !*(s32 *)(vars + 8)) {
        u8 *pos = moby + 0x10;
        for (i = 9; i >= 0; i--) {
            velocity.x = rand_range(-0.3f, 0.3f) * *(f32 *)(vars + 4);
            velocity.y = rand_range(-0.3f, 0.3f) * *(f32 *)(vars + 4);
            velocity.z = rand_range(-0.3f, 0.3f) * *(f32 *)(vars + 4);
            velocity.w = 0.0f;
            particle = func_L01_004660F8(pos, &velocity);
            if (particle) {
                u8 *q = particle + 0x30;
                vec_set_length(&velocity, &velocity, 1.0f);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(*(vu0_v4 *)(particle + 0x10))
                    : "m"(*(vu0_v4 *)(moby + 0x10)), "m"(velocity) : "vf1", "vf2");
                *(vu0_q *)(particle + 0x20) = *(vu0_q *)(moby + 0x10);
                *(f32 *)(q + 0xC) = 1.0f;
                *(f32 *)(particle + 0x1C) = 0.05f;
                *(f32 *)(particle + 0x2C) = 0.25f;
            }
        }
    }
    draw_callback_add_0038E9C8(D_L01_0038EB80, moby);
}
/* localdecomp:end func_L01_0038E9C8 */
