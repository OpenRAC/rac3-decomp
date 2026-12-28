#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0035E718 */

typedef struct {
    f32 x, y, z;
    u8 pad0C[8];
    s32 timer;      /* 0x14 */
    f32 scale;      /* 0x18 */
    s32 timer2;     /* 0x1C */
    s32 ammo;       /* 0x20 */
    u8 pad24[4];
    s32 source;        /* 0x28 */
    u8 pad2C[8];
    f32 glow;       /* 0x34 */
    s32 big;        /* 0x38 */
} Vars;
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 pad2[0x6A];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 pad70[0x80];
} Row;
extern u8 D_L01_001425C0[];
extern Row D_L01_002C5640_0035E718[];
extern u8 *particle_type_textures_us[];
extern vu0_v4 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern struct Moby *ball_touched_mobys_us[];
__asm__(".extern D_L01_001DD744_0035E718, 4");
__asm__(".extern D_L01_001DD748_0035E718, 4");
__asm__(".extern D_L01_001DD74C, 4");
extern f32 D_L01_001DD744_0035E718;
extern f32 D_L01_001DD748_0035E718;
extern f32 nitro_blast_band_radius_us;

static inline Row *gun_row_0035F480(void) {
    return ((Row *)(D_L01_001425C0[0x77] * sizeof(Row) + (s32)D_L01_002C5640_0035E718));
}

/* Updates a Nitro blast: the implosion while its timer runs, a flash with smoke particles, then
   the detonation (camera shake, rings, bursts and, from V2, sparks), and a damage ball that grows
   each frame until its timer ends and the moby is removed. */
void nitro_blast_update_us(struct Moby *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick_us(void *);
    extern void draw_callback2_add(void *, void *);
    extern void nitro_blast_implosion_draw_us(u8 *);
    extern void nitro_blast_bands_draw(u8 *);
    extern void nitro_blast_flash(void);
    extern void nitro_blast_dome_draw(void *);
    extern void nitro_blast_ring_strip(u8 *);
    extern void nitro_blast_smoke_us(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 vec_length_us(void *);
    extern void nitro_acid_cloud_spawn_us(void *, void *, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern void particle_spawn_slowing_ray(void *, void *, f32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern struct Particle *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s16, s32);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern void *moby_damage_record_us(void *);
    extern void damage_info_fill(NitroBlastDamageInfo *, void *, s32, f32, void *);
    extern void damage_queue(void *, NitroBlastDamageInfo *);
    extern void weapon_acid_mod_us(void *, s32, s32);
    extern void moby_remove_us(void *);
    extern struct Hero D_L01_001A4BE0_0035E718;
    extern struct GameCameraMp D_L01_001E2900_0035E718;
    extern CameraShakeView D_L01_001E2AC0_0035E718;
    Vars *v = (Vars *)m->pvar;
    vu0_v4 pos, vel;
    NitroBlastDamageInfo info;
    s32 colour, c1, c2, c3, c4;
    s32 i,j,k, n, life;
    u32 kind;
    f32 ang, len, dmg;
    struct Particle *p;


    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&m->position, &m->position);
    }
    if (m->state == 0) {
        timer_tick_us(&v->timer);
        v->scale -= 0.13f;
        if (v->timer >= 91) {
            v->glow += 0.1f;
            draw_callback2_add(nitro_blast_implosion_draw_us, m);
        } else {
            draw_callback2_add(nitro_blast_bands_draw, m);
            m->state = 1;
        }
    } else if (m->state == 1) {
        timer_tick_us(&v->timer);
        if (v->timer >= 88) {
            draw_callback2_add(nitro_blast_bands_draw, m);
            colour = 0x606060;
            draw_callback2_add(nitro_blast_flash, m);
            if (gun_row_0035F480()->kind >= 2) {
                colour = 0x406080;
            }
            for (i = 0; i < 50; i++) {
                ang = fast_atan2_us(D_L01_001A4BE0_0035E718.pos.x - D_L01_001E2900_0035E718.x, D_L01_001A4BE0_0035E718.pos.y - D_L01_001E2900_0035E718.y);
                rand_range_signed_us(1.0f, 2.0f);
                pos.x = v->x + rand_range_signed_us(0.0f, 0.15f);
                pos.y = v->y + rand_range_signed_us(0.0f, 0.15f);
                pos.z = v->z + 0.1f;
                ang = angle_add_us(ang, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
#ifdef VERSION_KR
                {
                    f32 speed = 10.0f;
                    f32 part = fast_cos_us(ang) * NTSC_FRAME_TIME;
                    vel.x = part * speed;
                    part = fast_sin_us(ang) * NTSC_FRAME_TIME;
                    vel.y = part * speed;
                }
#else
                vel.x = fast_cos_us(ang) * 0.166666672f;
                vel.y = fast_sin_us(ang) * 0.166666672f;
#endif
                vel.z = 0.0f;
                life = rand_int_us(20, 40);
                /* BUG: the limits are the wrong way round, so this is always -2. */
                p = particle_spawn_sprite_us(&pos, &vel, life, colour, rand_int_us(-2, -4), 0x40, 0,
                                      126000.01f, 231000.0f, 0.0f, 0);
                if (p != 0) {
                    p->texture = *particle_type_textures_us[0x17];
                }
            }
        } else {
            vec_sub_ba(&pos, &D_L01_001E2AC0_0035E718, &m->position);
            len = vec_length_us(&pos);
            if (len < 20.0f) {
                D_L01_001E2AC0_0035E718.shake = 0.4f - len * 0.02f;
            } else {
                D_L01_001E2AC0_0035E718.shake = 0.0f;
            }
            D_L01_001E2AC0_0035E718.x2c = 0;
            D_L01_001E2AC0_0035E718.unk_28 = 25;
            if (gun_row_0035F480()->kind != 0) {
                nitro_acid_cloud_spawn_us(&m->position, m, 0);
            }
            c1 = 0xBF804020;
            c2 = 0xBF604020;
            c3 = 0x80FF8040;
            c4 = 0xFF8040;
            kind = gun_row_0035F480()->kind;
            if (kind >= 2) {
                c1 = 0xBF204080;
                c2 = 0xBF2040A0;
                c3 = 0x804080FF;
                c4 = 0x4080FF;
            } else if (kind >= 3) {
                c1 = 0xBF102080;
                c2 = 0xBF1020A0;
                c3 = 0x801020FF;
                c4 = 0x1020FF;
            }
            if (gun_row_0035F480()->kind != 0) {
                for (j = 0; j < 50; j++) {
                    rand_direction_us(&vel, 0.333333343f, 0.416666687f);
                    life = rand_int_us(20, 35);
                    particle_spawn_slowing_ray(&m->position, &vel, 0.16f, life, c3, c4, 0x14, 0,
                                      1.0f, 2.0f, 0.1f);
                }
            }
            particle_spawn_sparkle(&m->position, 0x14, 17.5f, 0.1f, c1, 2, 2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->position, 0x14, 12.5f, 0.1f, c2, 2, -2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->position, 0x14, 8.75f, 0.1f, 0xC0FFFFFF, 2, 2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->position, 0x14, 6.25f, 0.1f, 0xB0FFFFFF, 2, -2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&m->position, 24, 2.6999998f, 2.0999999f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&m->position, 24, 5.1000004f, 2.0999999f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&m->position, 24, 6.0f, 4.5f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            m->state = 2;
        }
    } else if (m->state == 2) {
        f32 a = v->scale + 0.4f;
        f32 b = D_L01_001DD748_0035E718 + 0.5f;
        f32 c = nitro_blast_band_radius_us + 0.7f;
        v->scale = a;
        D_L01_001DD748_0035E718 = b;
        nitro_blast_band_radius_us = c;
        if (1.6f < a) {
            v->scale = 1.6f;
        }
        if (timer_tick_us(&v->timer2) == 0) {
            pos = m->position;
            pos.w = 2.0f;
            if (sphere_frustum_classify_us(&pos, 100.0f) != -1) {
                s32 t;
                t = v->ammo - 4;
                D_L01_001DD744_0035E718 += 0.8f;
                v->ammo = t;
                if (t < 0) {
                    v->ammo = 0;
                }
                draw_callback2_add(nitro_blast_dome_draw, m);
                draw_callback2_add(nitro_blast_bands_draw, m);
                draw_callback2_add(nitro_blast_ring_strip, m);
            }
            nitro_blast_smoke_us(m);
            if (gun_row_0035F480()->kind >= 3) {
                n = ball_damage_us(&m->position, 0, m, 0, (1.0f - (f32)v->timer2 / 20.0f) * 5.0f + 2.0f);
            } else {
                n = ball_damage_us(&m->position, 0, m, 0, (1.0f - (f32)v->timer2 / 20.0f) * 4.0f + 2.0f);
            }
            for (k = 0; k < n; k++) {
                if (moby_damage_record_us(ball_touched_mobys_us[k]) == 0) {
                    if (!(ball_touched_mobys_us[k]->mode_flags & 0x4000)) {
                        continue;
                    }
                }
                if (ball_touched_mobys_us[k] == D_L01_001A4BE0_0035E718.body_moby) {
                    if (ball_touched_mobys_us[k]->oclass != 0x1865) {
                        continue;
                    }
                }
                if (ball_touched_mobys_us[k]->oclass == 0x185A) {
                    continue;
                }
                vec_sub_ab(&vel, &ball_touched_mobys_us[k]->position, &m->position);
                vec_set_length_us(&vel, &vel, 1.5f);
                vec_set_length_us(&info, &info, 1.0f);
                dmg = gun_row_0035F480()->damage;
                if (v->big != 0) {
                    dmg = 2000.0f;
                }
                damage_info_fill(&info, m, 0x1030000, dmg, &vel);
                info.vec = vel;
                info.flag = 1;
                info.vec.w = 5627.9248f;
                info.unk_18 = 5;
                info.unk_19 = 3;
                info.source_class = ball_touched_mobys_us[k]->oclass;
                info.attacker = (u8 *)m;
                if (v->big != 0) {
                    info.attacker = 0;
                }
                damage_queue(ball_touched_mobys_us[k], &info);
                weapon_acid_mod_us(ball_touched_mobys_us[k], 0x77, v->source);
            }
        } else {
            m->state = 3;
        }
    } else if (m->state == 3) {
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L01_0035E718 */
