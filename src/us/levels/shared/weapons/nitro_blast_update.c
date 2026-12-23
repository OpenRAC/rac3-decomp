#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0035F480. */
/* localdecomp:start func_L01_0035E718 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    f32 x, y, z;
    u8 pad0C[8];
    s32 timer;      /* 0x14 */
    f32 scale;      /* 0x18 */
    s32 timer2;     /* 0x1C */
    s32 ammo;       /* 0x20 */
    u8 pad24[4];
    s32 x28;        /* 0x28 */
    u8 pad2C[8];
    f32 glow;       /* 0x34 */
    s32 big;        /* 0x38 */
} Vars_0035F480;
typedef struct Moby_0035F480 {
    u8 pad00[0x10];
    S_38C110v pos;
    u8 state;
    u8 pad21[0x13];
    u16 mode;
    u8 pad36[0x32];
    Vars_0035F480 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} Moby_0035F480;
typedef struct { u8 pad[0x80]; f32 x, y; u8 pad88[0x25C0 - 0x88]; Moby_0035F480 *moby; } Hero_0035F480;
typedef struct { u8 pad[0x140]; f32 x, y; } Cam_0035F480;
typedef struct { S_38C110v pos; u8 pad10[0x10]; f32 shake; u8 pad24[4]; s32 x28; s32 x2c; } Shake_0035F480;
typedef struct { u8 p0; u8 kind; u8 pad2[0x6A]; f32 damage; u8 pad70[0x80]; } Row_0035F480;
typedef struct {
    S_38C110v vec; u8 *attacker; u8 pad14[4]; u8 b18; u8 b19; s16 source_class; s32 pad1C; s32 flag; u8 pad24[0x0C];
} Info_0035F480;
extern u8 D_L01_001425C0[];
extern Row_0035F480 D_L01_002C5640_0035E718[];
extern u8 *particle_type_textures_us[];
extern vu0_v4 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern struct Moby_0035F480 *ball_touched_mobys_us[];
__asm__(".extern D_L01_001DD744_0035E718, 4");
__asm__(".extern D_L01_001DD748_0035E718, 4");
__asm__(".extern D_L01_001DD74C, 4");
extern f32 D_L01_001DD744_0035E718;
extern f32 D_L01_001DD748_0035E718;
extern f32 nitro_blast_band_radius_us;

static inline Row_0035F480 *gun_row_0035F480(void) {
    return ((Row_0035F480 *)(D_L01_001425C0[0x77] * sizeof(Row_0035F480) + (s32)D_L01_002C5640_0035E718));
}

void nitro_blast_update_us(Moby_0035F480 *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_00388398(void *);
    extern void draw_callback2_add(void *, void *);
    extern void nitro_blast_implosion_draw_us(u8 *);
    extern void nitro_blast_bands_draw(u8 *);
    extern void nitro_blast_flash(void);
    extern void nitro_blast_dome_draw(void *);
    extern void nitro_blast_ring_strip(u8 *);
    extern void nitro_blast_smoke_us(void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 func_00388770(void *);
    extern void nitro_acid_cloud_spawn(void *, void *, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void particle_spawn_slowing_ray(void *, void *, f32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern u8 *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s16, s32);
    extern s32 func_003894E8(void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern void *func_0037E0B8(void *);
    extern void damage_info_fill(Info_0035F480 *, void *, s32, f32, void *);
    extern void damage_queue(void *, Info_0035F480 *);
    extern void func_L01_0031AC38(void *, s32, s32);
    extern void func_003BD360(void *);
    extern Hero_0035F480 D_L01_001A4BE0_0035E718;
    extern Cam_0035F480 D_L01_001E2900_0035E718;
    extern Shake_0035F480 D_L01_001E2AC0_0035E718;
    Vars_0035F480 *v = m->vars;
    S_38C110v pos, vel;
    Info_0035F480 info;
    s32 colour, c1, c2, c3, c4;
    s32 i,j,k, n, life;
    u32 kind;
    f32 ang, len, dmg;
    u8 *p;


    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&m->pos, &m->pos);
    }
    if (m->state == 0) {
        func_00388398(&v->timer);
        v->scale -= 0.13f;
        if (v->timer >= 91) {
            v->glow += 0.1f;
            draw_callback2_add(nitro_blast_implosion_draw_us, m);
        } else {
            draw_callback2_add(nitro_blast_bands_draw, m);
            m->state = 1;
        }
    } else if (m->state == 1) {
        func_00388398(&v->timer);
        if (v->timer >= 88) {
            draw_callback2_add(nitro_blast_bands_draw, m);
            colour = 0x606060;
            draw_callback2_add(nitro_blast_flash, m);
            if (gun_row_0035F480()->kind >= 2) {
                colour = 0x406080;
            }
            for (i = 0; i < 50; i++) {
                ang = func_00388A28(D_L01_001A4BE0_0035E718.x - D_L01_001E2900_0035E718.x, D_L01_001A4BE0_0035E718.y - D_L01_001E2900_0035E718.y);
                rand_range_signed(1.0f, 2.0f);
                pos.x = v->x + rand_range_signed(0.0f, 0.15f);
                pos.y = v->y + rand_range_signed(0.0f, 0.15f);
                pos.z = v->z + 0.1f;
                ang = func_00389380(ang, rand_range_signed(0.0f, -6.2831855f));
                vel.x = func_00388960(ang) * 0.166666672f;
                vel.y = func_00388978(ang) * 0.166666672f;
                vel.z = 0.0f;
                life = func_0037E208(20, 40);
                p = particle_spawn_sprite(&pos, &vel, life, colour, func_0037E208(-2, -4), 0x40, 0,
                                      126000.01f, 231000.0f, 0.0f, 0);
                if (p != 0) {
                    p[2] = *particle_type_textures_us[0x17];
                }
            }
        } else {
            vec_sub_ba(&pos, &D_L01_001E2AC0_0035E718, &m->pos);
            len = func_00388770(&pos);
            if (len < 20.0f) {
                D_L01_001E2AC0_0035E718.shake = 0.4f - len * 0.02f;
            } else {
                D_L01_001E2AC0_0035E718.shake = 0.0f;
            }
            D_L01_001E2AC0_0035E718.x2c = 0;
            D_L01_001E2AC0_0035E718.x28 = 25;
            if (gun_row_0035F480()->kind != 0) {
                nitro_acid_cloud_spawn(&m->pos, m, 0);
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
                    func_0037E2F0(&vel, 0.333333343f, 0.416666687f);
                    life = func_0037E208(20, 35);
                    particle_spawn_slowing_ray(&m->pos, &vel, 0.16f, life, c3, c4, 0x14, 0,
                                      1.0f, 2.0f, 0.1f);
                }
            }
            particle_spawn_sparkle(&m->pos, 0x14, 17.5f, 0.1f, c1, 2, 2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->pos, 0x14, 12.5f, 0.1f, c2, 2, -2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->pos, 0x14, 8.75f, 0.1f, 0xC0FFFFFF, 2, 2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&m->pos, 0x14, 6.25f, 0.1f, 0xB0FFFFFF, 2, -2, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&m->pos, 24, 2.6999998f, 2.0999999f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&m->pos, 24, 5.1000004f, 2.0999999f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&m->pos, 24, 6.0f, 4.5f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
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
        if (func_00388398(&v->timer2) == 0) {
            pos = m->pos;
            pos.w = 2.0f;
            if (func_003894E8(&pos, 100.0f) != -1) {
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
                n = func_003CF790(&m->pos, 0, m, 0, (1.0f - (f32)v->timer2 / 20.0f) * 5.0f + 2.0f);
            } else {
                n = func_003CF790(&m->pos, 0, m, 0, (1.0f - (f32)v->timer2 / 20.0f) * 4.0f + 2.0f);
            }
            for (k = 0; k < n; k++) {
                if (func_0037E0B8(ball_touched_mobys_us[k]) == 0) {
                    if (!(ball_touched_mobys_us[k]->mode & 0x4000)) {
                        continue;
                    }
                }
                if (ball_touched_mobys_us[k] == D_L01_001A4BE0_0035E718.moby) {
                    if (ball_touched_mobys_us[k]->oclass != 0x1865) {
                        continue;
                    }
                }
                if (ball_touched_mobys_us[k]->oclass == 0x185A) {
                    continue;
                }
                vec_sub_ab(&vel, &ball_touched_mobys_us[k]->pos, &m->pos);
                func_00388830(&vel, &vel, 1.5f);
                func_00388830(&info, &info, 1.0f);
                dmg = gun_row_0035F480()->damage;
                if (v->big != 0) {
                    dmg = 2000.0f;
                }
                damage_info_fill(&info, m, 0x1030000, dmg, &vel);
                info.vec = vel;
                info.flag = 1;
                info.vec.w = 5627.9248f;
                info.b18 = 5;
                info.b19 = 3;
                info.source_class = ball_touched_mobys_us[k]->oclass;
                info.attacker = (u8 *)m;
                if (v->big != 0) {
                    info.attacker = 0;
                }
                damage_queue(ball_touched_mobys_us[k], &info);
                func_L01_0031AC38(ball_touched_mobys_us[k], 0x77, v->x28);
            }
        } else {
            m->state = 3;
        }
    } else if (m->state == 3) {
        func_003BD360(m);
    }
}
/* localdecomp:end func_L01_0035E718 */
