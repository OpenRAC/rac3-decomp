#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0032B408 (src/levels/shared/L01_0032B408.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032AFB0 */
typedef struct {
    vu0_v4 oldp; vu0_v4 pos; vu0_v4 vel; void *self; void *p34; s32 w38; f32 f3C; f32 f40; f32 f44;
    s32 w48; s32 w4C; s32 w50; s32 w54; s32 w58; f32 f5C;
} ThrownTurretSweep;
typedef struct { s32 w0; s32 w4; } SweepIgnoreClasses;
extern s32 miniturret_next_platform_slot_us;
__asm__(".extern D_L01_001DCE8C, 4");
extern f32 miniturret_gravity_us;
__asm__(".extern D_L01_001DCE70, 4");
extern f32 miniturret_bounce_keep_us;
__asm__(".extern D_L01_001DCE78, 4");
extern s32 water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern s32 water_tile_count_us;
extern u8 *carry_platform_us;
extern s32 hero_state_us[];
extern vu0_v4 hero_position_us;
typedef struct { u8 pad[0x100]; s32 w100[0x40]; } MiniturretActiveList;
extern MiniturretActiveList D_L01_00276EE0_0032AFB0;
extern u8 *miniturret_platform_mobys_us[];
typedef struct { f32 x, y, z; } PlatformOffset;
extern PlatformOffset miniturret_platform_offsets_us[];
extern void gravity_up(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003890D8(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, f32, void *);
extern s32 shot_bounce_resolve(void *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(s32);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void func_00388E78(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void miniturret_target_find(u8 *);
extern void miniturret_target_aim(u8 *);
extern void miniturret_turret_fire_us(u8 *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void miniturret_turret_sink_us(u8 *);
extern void miniturret_sink_bubbles_us(u8 *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern s32 joint_layer_alloc(void *, s32);
extern void moby_list_remove(void *, s32);
extern void func_003BD360(void *);
extern void miniturret_turn_step(void *);
extern s32 timer_tick_seconds(void *);
extern s32 func_00388398(void *);
extern void miniturret_shot_hit(void *);
extern void miniturret_joint_collision_check(u8 *);
extern void miniturret_ride_moby(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void miniturret_turret_expire(u8 *);
extern void miniturret_turret_draw();
extern void draw_callback_add(void *, void *);
extern void func_003888C8(void *, void *, void *);

static __inline__ void set_v3_0032B408(PlatformOffset *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void get_v3_0032B408(vu0_v4 *dst, PlatformOffset *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

void miniturret_turret_update_us(u8 *m) {
    vu0_v4 old;
    SweepIgnoreClasses v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    ThrownTurretSweep desc;
    vu0_v4 vF0;
    vu0_v4 v100[4];
    u8 *st;
    s32 r;
    s32 n;
    f32 f20;
    u8 *hit;
    s32 id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 r2;

    st = *(u8 **)(m + 0x68);
    switch (m[0x20]) {
    case 0:
        m[0x20] = 1;
        n = miniturret_next_platform_slot_us;
        *(s32 *)(st + 0x6C) = n;
        miniturret_next_platform_slot_us = (n + 1) % 100;
        *(s32 *)(m + 0x98) = 0;
    case 1:
        pos = m + 0x10;
        gravity_up(pos, &v20);
        half = 0.5f;
        func_00388830(&v30, m + 0xE0, 1.0f);
        one = 1;
        func_00388758(&v50, &v30, &v20);
        two = 2;
        f20 = func_00388730(&v30, &v20) * half;
        func_003886E8(&v40, &v50, func_00388978(f20));
        v40.w = func_00388960(f20);
        func_003890D8(&v40, v60);
        func_00388EB8(m + 0xC0, v60, m + 0xC0);
        old = *(vu0_v4 *)(m + 0x10);
        vec_add_ab(m + 0x10, m + 0x10, st);
        projectile_curve_update(*(s8 *)(st + 0x4F), st, 0);
        projectile_gravity(pos, miniturret_gravity_us * 0.00027777778f, st);
        v10.w0 = 0;
        v10.w4 = 0xC5A;
        desc.oldp = old;
        desc.pos = *(vu0_v4 *)(m + 0x10);
        desc.vel = *(vu0_v4 *)st;
        desc.self = m;
        desc.p34 = &v10;
        desc.w38 = two;
        desc.f3C = 0.1f;
        desc.f40 = miniturret_bounce_keep_us;
        desc.f44 = 0.5555556f;
        desc.w48 = 0;
        desc.w4C = 0;
        desc.w58 = one;
        desc.w50 = one;
        desc.f5C = 0.074f;
        r = shot_bounce_resolve(&desc, -1);
        *(vu0_v4 *)(m + 0x10) = desc.pos;
        *(vu0_v4 *)st = desc.vel;
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(pos, pos);
        }
        if (r == two) {
            if (desc.self != 0) {
                id = *(s16 *)((u8 *)desc.self + 0xAA);
                if (id == 0xCB || id == 0x1366 || id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(st);
            hit = (u8 *)desc.self;
            *(u8 **)(st + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(st + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(st + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(st + 0x7C) = *(f32 *)(hit + 0x18);
            }
            r2 = material_class(desc.w54);
            if (r2 == r) {
                *(f32 *)(st + 8) = -0.0250000022f;
                m[0x20] = 7;
                if (desc.w54 == 0) {
                    u8 *q;
                    water_grid_disturb((void *)water_tiles_us, water_tile_count_us, 1, *(f32 *)(m + 0x10), *(f32 *)(m + 0x14), half, -0.35f);
                    q = fx_ring_spawn_level(pos, 3, 2.0f, 1.025f);
                    if (q != 0) {
                        q[0x23] = 0x70;
                    }
                }
            } else if (r2 == one) {
                m[0x20] = 8;
            } else {
                st[0x4E] = moby_list_add(&D_L01_00276EE0_0032AFB0, m);
                miniturret_list_pick_nearest();
                if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] != 0) {
                    m[0x20] = r;
                    func_0039FE80(1, 0, m);
                    moby_anim_blend_flags(m, 1, 0, 0, 0);
                } else {
                    m[0x20] = 6;
                }
            }
            projectile_curve_release(*(s8 *)(st + 0x4F));
            miniturret_platform_mobys_us[*(s32 *)(st + 0x6C)] = carry_platform_us;
            if (carry_platform_us != 0) {
                vec_sub_ab(&vF0, m + 0x10, carry_platform_us + 0x10);
                func_00388E78(v100, miniturret_platform_mobys_us[*(s32 *)(st + 0x6C)] + 0xC0);
                func_003888F0(&vF0, &vF0, v100);
                set_v3_0032B408(&miniturret_platform_offsets_us[*(s32 *)(st + 0x6C)], &vF0);
            }
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        }
        break;
    bounce:
        func_003886E8(st, st, 1.1f);
        break;
    case 2:
        if (6.0f <= moby_anim_frame_number(m)) {
            moby_anim_blend_flags(m, 2, 0, 0, 0);
            m[0x20] = 3;
        }
        break;
    case 3:
        miniturret_target_find(m);
        goto tail34;
    case 4:
        miniturret_target_aim(m);
        miniturret_turret_fire_us(m);
    tail34:
        hit = *(u8 **)(st + 0x70);
        if (hit != 0) {
            if (hit[0x20] == 0xFE) {
                goto reset;
            }
            if (hit[0x20] == 0xFD) {
            reset:
                *(s32 *)(m + 0x98) = 0;
                st[0x4F] = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(st + 0x70) = 0;
            }
        }
        break;
    case 5: {
        f32 speed = 1.0f;
        if (moby_anim_frame_number(m) <= speed) {
            moby_anim_blend_flags(m, 0, 0, 0, 0);
            m[0x20] = 6;
            *(f32 *)(m + 0x48) = speed;
        }
        break;
    }
    case 6:
        if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] != 0) {
            m[0x20] = 2;
            func_0039FE80(1, 0, m);
            moby_anim_blend_flags(m, 1, 0, 0, 0);
            *(s32 *)(st + 0x48) = joint_layer_alloc(m, 0);
        }
        break;
    case 7:
        miniturret_turret_sink_us(m);
        miniturret_sink_bubbles_us(m);
        break;
    case 8:
        func_0039FE80(3, 0, m);
        small_blast_spawn_us(m, m + 0x10, -1, 0.5f, 13.0f);
        m[0x20] = 9;
        *(u16 *)(m + 0x34) |= 0x41;
        break;
    case 9:
        if (*(s16 *)(st + 0x66) == 0) {
            if (*(s32 *)(st + 0x48) != -1) {
                joint_layer_free(*(s32 *)(st + 0x48));
            }
            if ((s8)st[0x4E] != -1) {
                moby_list_remove(&D_L01_00276EE0_0032AFB0, (s8)st[0x4E]);
            }
            func_003BD360(m);
            return;
        }
        break;
    }
    if (m[0x20] >= 2) {
        if (miniturret_platform_mobys_us[*(s32 *)(st + 0x6C)] != 0) {
            get_v3_0032B408(&v20, &miniturret_platform_offsets_us[*(s32 *)(st + 0x6C)]);
            func_003888C8(&v20, &v20, miniturret_platform_mobys_us[*(s32 *)(st + 0x6C)] + 0xC0);
            vec_add_ab(m + 0x10, miniturret_platform_mobys_us[*(s32 *)(st + 0x6C)] + 0x10, &v20);
        }
    }
    if ((u8)(m[0x20] - 3) < 2) {
        miniturret_turn_step(m);
    }
    timer_tick_seconds(st + 0x5C);
    if (func_00388398(st + 0x40) != 0 || hero_state_us[0] == 0x74) {
        if (m[0x20] != 9) {
            m[0x20] = 8;
        }
    }
    miniturret_shot_hit(m);
    if ((u8)(m[0x20] - 3) < 2) {
        miniturret_joint_collision_check(m);
        if (D_L01_00276EE0_0032AFB0.w100[(s8)st[0x4E]] == 0) {
            moby_anim_blend_flags(m, 1, 9, 0, 0);
            *(f32 *)(m + 0x48) = -1.0f;
            m[0x20] = 5;
            joint_layer_free(*(s32 *)(st + 0x48));
            *(s32 *)(st + 0x48) = -1;
            *(s16 *)(st + 0x4C) = 1;
            *(s32 *)(st + 0x50) = 0;
            *(s32 *)(st + 0x44) = 0;
            *(s32 *)(st + 0x68) = 0;
            *(vu0_v4 *)(st + 0x30) = *(vu0_v4 *)(st + 0x10);
            *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(st + 0x10);
        }
    }
    if (m[0x20] < 8) {
        if (*(s32 *)(st + 0x70) != 0) {
            miniturret_ride_moby(m);
        }
    }
    if (900.0f < vec_distance_squared(m + 0x10, &hero_position_us)) {
        miniturret_turret_expire(m);
    }
    draw_callback_add(miniturret_turret_draw, m);
}
/* localdecomp:end func_L01_0032AFB0 */
