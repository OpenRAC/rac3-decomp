#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0032E2D0 (src/levels/shared/L01_0032C6B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032DE00 */
typedef struct {
    vu0_v4 from, to, velocity;
    u8 *hit;
    s32 *info;
    s32 kind;
    f32 radius, step, scale;
    s32 zero48, zero4c, enabled;
    u8 *surface;
    s32 enabled58;
    f32 skin;
} ShotBounceQuery;

extern s32 miniturret_next_platform_slot_us;
__asm__(".extern D_L01_001DCE8C, 16");
extern f32 megaturret_gravity_us;
__asm__(".extern D_L01_001DCEF0, 4");
extern f32 megaturret_bounce_keep_us;
__asm__(".extern D_L01_001DCEF8, 4");
extern void *water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern void *D_L01_001E1118_0032DE00;
__asm__(".extern D_L01_001E1118_0032DE00, 16");
extern u8 megaturret_list_us[];
extern u8 *miniturret_platform_mobys_us[];
extern f32 miniturret_platform_offsets_us[][3];
extern u8 *carry_platform_us;
extern s32 D_L01_001D673C_0032DE00, D_L01_001D6740_0032DE00;
__asm__(".extern D_L01_001D673C_0032DE00, 16");
__asm__(".extern D_L01_001D6740_0032DE00, 16");
extern u8 *ball_touched_mobys_us[];
extern vu0_v4 hero_position_us;
extern s32 hero_state_us[];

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
extern void projectile_gravity(void *, void *, f32);
extern s32 shot_bounce_resolve(ShotBounceQuery *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(void *);
extern void water_grid_disturb(void *, void *, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void megaturret_list_pick_nearest(void);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void func_00388E78(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void megaturret_target_find(void *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 func_003883C8(void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void megaturret_missile_fire_us(void *);
extern void megaturret_target_aim(void *);
extern s32 joint_layer_alloc(void *, s32);
extern void megaturret_turret_sink_us(void *);
extern void megaturret_sink_bubbles_us(void *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern void moby_list_remove(void *, s32);
extern void func_003BD360(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_fade_move(void *, void *, void *, void *, void *, s32, s32, s32, u32, u32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 megaturret_ground_below(void *, void *, void *, f32);
extern void megaturret_turn_step(void *);
extern s32 func_00388398(u8 *);
extern void megaturret_joint_collision_check(void *);
extern void megaturret_ride_moby(void *);
extern void draw_callback_add(void (*)(void *), void *);
extern void megaturret_turret_draw(void *);

typedef struct { u8 pad[0x100]; s32 slot[16]; } MegaturretList;
extern MegaturretList D_L01_00278A10_0032DE00;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x368 - 0x90]; s16 h368; u8 pad36a[0x25C0 - 0x36A]; u8 *moby; } MegaturretHeroView;
extern MegaturretHeroView D_001A4BE0_0032DE00;
static __inline__ void copy3_0032E2D0(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
void megaturret_turret_update_us(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    vu0_v4 old_position;
    s32 info[2];
    vu0_v4 direction, forward, quaternion, axis, rotation[3];
    ShotBounceQuery query;
    vu0_v4 delta, inverse[4];
    s32 collision, c, idx, n, found;
    f32 angle;
    u8 *o;
    u8 **it;

    switch (m[0x20]) {
    case 0:
        m[0x20] = 1;
        {
            s32 id = miniturret_next_platform_slot_us;
            *(s32 *)(p + 0x6C) = id;
            miniturret_next_platform_slot_us = (id + 1) % 100;
        }
        *(s16 *)(p + 0x90) = 180;
        *(s32 *)(m + 0x98) = 0;
    case 1:
        gravity_up(m + 0x10, &direction);
        func_00388830(&forward, m + 0xE0, 1.0f);
        func_00388758(&axis, &forward, &direction);
        angle = func_00388730(&forward, &direction) * 0.5f;
        func_003886E8(&quaternion, &axis, func_00388978(angle));
        quaternion.w = func_00388960(angle);
        func_003890D8(&quaternion, rotation);
        func_00388EB8(m + 0xC0, rotation, m + 0xC0);
        old_position = *(vu0_v4 *)(m + 0x10);
        vec_add_ba(m + 0x10, m + 0x10, p);
        projectile_curve_update(*(s8 *)(p + 0x4F), p, 0);
        projectile_gravity(m + 0x10, p, megaturret_gravity_us * 0.000277777785f);
        info[0] = 0;
        info[1] = 0xC5A;
        query.from = old_position;
        query.to = *(vu0_v4 *)(m + 0x10);
        query.velocity = *(vu0_v4 *)p;
        query.info = info;
        query.radius = 0.13f;
        query.step = megaturret_bounce_keep_us;
        query.scale = 0.5555556f;
        query.skin = 0.0962f;
        query.hit = m;
        query.kind = 2;
        query.zero48 = 0;
        query.zero4c = 0;
        query.enabled = 1;
        query.enabled58 = 1;
        collision = shot_bounce_resolve(&query, -1);
        *(vu0_v4 *)(m + 0x10) = query.to;
        *(vu0_v4 *)p = query.velocity;
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(m + 0x10, m + 0x10);
        }
        if (collision != 2) {
            break;
        }
        if (query.hit == 0 || (*(s16 *)(query.hit + 0xAA) != 0xCB && *(s16 *)(query.hit + 0xAA) != 0x1366 &&
                               *(s16 *)(query.hit + 0xAA) != 0x1367)) {
            u8 *hit;
            qzero(p);
            hit = query.hit;
            *(u8 **)(p + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(p + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(p + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(p + 0x7C) = *(f32 *)(hit + 0x18);
            }
            c = material_class(query.surface);
            if (c == collision) {
                *(f32 *)(p + 8) = -0.0250000022f;
                m[0x20] = 7;
                if (query.surface == 0) {
                    u8 *effect;
                    water_grid_disturb(water_tiles_us, D_L01_001E1118_0032DE00, 1, *(f32 *)(m + 0x10), *(f32 *)(m + 0x14), 0.5f, -0.35f);
                    effect = fx_ring_spawn_level(m + 0x10, 3, 2.0f, 1.025f);
                    if (effect != 0) {
                        effect[0x23] = 0x70;
                    }
                }
            } else if (c == 1) {
                m[0x20] = 8;
            } else {
                *(s8 *)(p + 0x4E) = moby_list_add(&D_L01_00278A10_0032DE00, m);
                megaturret_list_pick_nearest();
                if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] != 0) {
                    m[0x20] = 2;
                    class_sound_play(1, 0, m, 0x1367);
                    moby_anim_blend_flags(m, 1, 0, 0, 0);
                } else {
                    m[0x20] = 6;
                }
            }
            projectile_curve_release(*(s8 *)(p + 0x4F));
            miniturret_platform_mobys_us[*(s32 *)(p + 0x6C)] = carry_platform_us;
            if (carry_platform_us != 0) {
                vec_sub_ab(&delta, m + 0x10, carry_platform_us + 0x10);
                func_00388E78(inverse, miniturret_platform_mobys_us[*(s32 *)(p + 0x6C)] + 0xC0);
                func_003888F0(&delta, &delta, inverse);
                copy3_0032E2D0(miniturret_platform_offsets_us[*(s32 *)(p + 0x6C)], (f32 *)&delta);
            }
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        } else {
            func_003886E8(p, p, 1.1f);
        }
        break;
    case 2:
        if (6.5f <= moby_anim_frame_number(m)) {
            moby_anim_blend_flags(m, 2, 0, 0, 0);
            m[0x20] = 3;
        }
        break;
    case 3:
        megaturret_target_find(m);
        o = *(u8 **)(p + 0x70);
        if (o != 0) {
            if (o[0x20] == 0xFE) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            } else if (o[0x20] == 0xFD) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            }
        }
        if (D_001A4BE0_0032DE00.h368 == 0 && D_L01_001D673C_0032DE00 == 0 && D_L01_001D6740_0032DE00 == 0) {
            if (400.0f < dist2_xy(&D_001A4BE0_0032DE00.pos, m + 0x10) && func_003883C8(p + 0x90) != 0) {
                s32 j;
                found = 0;
                n = func_003CF790(&D_001A4BE0_0032DE00.pos, 1, D_001A4BE0_0032DE00.moby, 0, 20.0f);
                for (j = 0; j < n; j++) {
                    o = ball_touched_mobys_us[j];
                    if (o != 0 && *(u8 **)(o + 0x24) != 0 && (*(u8 **)(o + 0x24))[0x46] == 5) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    *(s16 *)(p + 0x90) = func_0037E208(180, 240);
                    moby_set_state(m, 10, -1);
                }
            }
        }
        break;
    case 4:
        megaturret_target_aim(m);
        megaturret_missile_fire_us(m);
        o = *(u8 **)(p + 0x70);
        if (o != 0) {
            if (o[0x20] == 0xFE) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            } else if (o[0x20] == 0xFD) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (moby_anim_frame_number(m) <= 1.0f) {
            moby_anim_blend_flags(m, 0, 0, 0, 0);
            *(f32 *)(m + 0x48) = 1.0f;
            m[0x20] = 6;
        }
        break;
    case 6:
        if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] != 0) {
            m[0x20] = 2;
            class_sound_play(1, 0, m, 0x1367);
            moby_anim_blend_flags(m, 1, 0, 0, 0);
            *(s32 *)(p + 0x48) = joint_layer_alloc(m, 0);
        }
        break;
    case 7:
        megaturret_turret_sink_us(m);
        megaturret_sink_bubbles_us(m);
        break;
    case 8:
        class_sound_play(3, 0, m, 0x1367);
        small_blast_spawn_us(m, m + 0x10, -1, 0.5f, 13.0f);
        m[0x20] = 9;
        *(u16 *)(m + 0x34) = *(u16 *)(m + 0x34) | 0x41;
        break;
    case 9:
        if (*(s32 *)(p + 0x48) != -1) {
            joint_layer_free(*(s32 *)(p + 0x48));
        }
        if (*(s8 *)(p + 0x4E) != -1) {
            moby_list_remove(&D_L01_00278A10_0032DE00, *(s8 *)(p + 0x4E));
        }
        func_003BD360(m);
        return;
    case 11:
        if (*(s16 *)(p + 0x9E) == 2) {
            moby_set_state(m, 3, -1);
            break;
        }
        if ((*(unsigned long *)(p + 0x98) & 0xFFFFFFFF00000000UL) == 0x0001002800000000UL) {
            func_0039FE80(5, 0, m);
        }
        moby_fade_move(m, p + 0x9C, p + 0x9E, p + 0x80, m + 0xF0, 2, 3, 45, 0xFF8040, 0x8F1010);
        break;
    case 10:
        func_0037E2F0(&delta, 3.0f, 6.5f);
        vec_add_ab(&delta, &delta, &hero_position_us);
        if (delta.z < hero_position_us.z) {
            delta.z = hero_position_us.z;
        }
        delta.z = func_003BE7F0(&delta, 0, 0, 0.5f) + 1.0f;
        if (megaturret_ground_below(p + 0x80, &delta, m, 10.0f) != 0 &&
            400.0f < dist2_xy(&hero_position_us, m + 0x10) && hero_ground_carry_check() == 0) {
            moby_set_state(m, 11, -1);
            func_0039FE80(5, 0, m);
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0x9C) = 45;
            break;
        }
        moby_set_state(m, 3, -1);
        break;
    case 12:
        break;
    default:
        break;
    }
    if (m[0x20] >= 2 && miniturret_platform_mobys_us[*(s32 *)(p + 0x6C)] != 0) {
        copy3_0032E2D0((f32 *)&direction, miniturret_platform_offsets_us[*(s32 *)(p + 0x6C)]);
        direction.w = 0.0f;
        func_003888C8(&direction, &direction, miniturret_platform_mobys_us[*(s32 *)(p + 0x6C)] + 0xC0);
        vec_add_ab(m + 0x10, miniturret_platform_mobys_us[*(s32 *)(p + 0x6C)] + 0x10, &direction);
    }
    if (m[0x20] == 3 || m[0x20] == 4) {
        megaturret_turn_step(m);
    }
    timer_tick_seconds(p + 0x5C);
    if (func_00388398(p + 0x40) != 0 || hero_state_us[0] == 0x74) {
        if (m[0x20] != 9) {
            m[0x20] = 8;
        }
    }
    if (m[0x20] == 3 || m[0x20] == 4) {
        megaturret_joint_collision_check(m);
        if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] == 0) {
            moby_anim_blend_flags(m, 1, 9, 0, 0);
            m[0x20] = 5;
            *(f32 *)(m + 0x48) = -1.0f;
            joint_layer_free(*(s32 *)(p + 0x48));
            *(s32 *)(p + 0x48) = -1;
            *(s16 *)(p + 0x4C) = 1;
            *(s32 *)(p + 0x50) = 0;
            *(s32 *)(p + 0x44) = 0;
            *(s32 *)(p + 0x64) = 0;
            *(vu0_v4 *)(p + 0x30) = *(vu0_v4 *)(p + 0x10);
            *(vu0_v4 *)(p + 0x20) = *(vu0_v4 *)(p + 0x10);
        }
    }
    if (m[0x20] < 8 && *(u8 **)(p + 0x70) != 0) {
        if (*(s32 *)(*(u8 **)(p + 0x70) + 0x24) != 0) {
            megaturret_ride_moby(m);
        } else {
            *(s32 *)(p + 0x70) = 0;
        }
    }
    draw_callback_add(megaturret_turret_draw, m);
}
/* localdecomp:end func_L01_0032DE00 */
