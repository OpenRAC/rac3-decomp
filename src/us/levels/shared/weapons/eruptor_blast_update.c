#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0038BB10 (src/levels/shared/L01_0038BB10.c). */
#include "common.h"

/* localdecomp:start func_L01_0038A7B8 */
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
extern struct Hero D_001A4BE0_0038A7B8;
extern S_25C0_38BB10 item_weapon_rows_us;
extern S_2A40_38BB10 D_L01_001E2AC0_0038A7B8;
extern EruptorCameraView game_camera_us;
extern u8 *ball_touched_mobys_us[];
extern EruptorParticleTextures particle_type_textures_us;
extern u8 D_L01_002B3DE0_0038A7B8[];
extern S_5600_38BB10 weapon_table_l01_us[];
extern S_0820_38BB10 D_L01_002908A0[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern s32 eruptor_warp_timer_us;
extern f32 D_L01_001DDF70_0038A7B8, D_L01_001DDF74_0038A7B8, D_L01_001DDF78_0038A7B8, D_L01_001DDF84_0038A7B8, D_L01_001DDF88_0038A7B8;
extern s32 eruptor_warp_duration_us;
__asm__(".extern D_L01_001DDF70_0038A7B8, 4");
__asm__(".extern D_L01_001DDF74_0038A7B8, 4");
__asm__(".extern D_L01_001DDF78_0038A7B8, 4");
__asm__(".extern D_L01_001DDF84_0038A7B8, 4");
__asm__(".extern D_L01_001DDF88_0038A7B8, 4");
__asm__(".extern D_L01_001DDF8C, 4");
extern s32 hero_ground_carry_check(u8 *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 func_00388398(s32 *);
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void frame_draw_callback_add(void (*)(u8 *), u8 *);
extern void eruptor_draw_dome();
extern void eruptor_draw_gather(u8 *);
extern void eruptor_draw_grow(u8 *);
extern void eruptor_flash();
extern void eruptor_draw_rings();
extern void eruptor_warp();
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern void particle_spawn_streak(void *, void *, s32, u32, u32, f32, f32, s32, s32, f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, u32, s32, s32, void *, s32, s32, s32, s32);
extern void eruptor_light(u8 *);
extern f32 func_00388770(void *);
extern s32 rumble_start(void *, s32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_003CF790(void *, s32, u8 *, s32, f32);
extern f32 func_003887C8(void *, void *);
extern s32 func_0037E0B8(u8 *);
extern void func_00388830(void *, void *, f32);
extern void enemy_bullet_spawn(u8 *, void *, void *, s32, f32);
extern f32 func_0037E2A8(void);
extern s32 func_003894E8(void *, f32);
extern void damage_info_fill(void *, u8 *, u32, f32, void *);
extern void damage_queue(u8 *, void *);
extern void func_L01_0031AC38(u8 *, s32, s32);
extern void func_003BD360(u8 *);
typedef struct {
    u8 pad[0x10];
    V_VH v;
    u8 pad2[0x4];
    s32 timer;
    f32 scale;
    s32 damage_timer;
    s32 alpha;
    u8 gap[4];
    s32 effect;
    s32 intro_timer;
} EruptorBlastVars;
extern void gravity_up(void *, void *);

void eruptor_blast_update_us(u8 *self) {
    V_VH a, b, c;
    EruptorHit hit;
    EruptorBlastVars *inner = *(EruptorBlastVars **)(self + 0x68);
    u8 *pos;

    if (hero_ground_carry_check(self)) vec_copy_unless_flag(self + 0x10, self + 0x10);
    if (func_00388398(&inner->intro_timer) == 0) {
        if (inner->intro_timer >= 16) {
            D_L01_001DDF84_0038A7B8 += 0.8f;
            D_L01_001DDF88_0038A7B8 += 0.4f;
        } else {
            D_L01_001DDF84_0038A7B8 -= 0.5f;
            D_L01_001DDF88_0038A7B8 -= 0.3f;
        }
        draw_callback_add(eruptor_draw_dome, self);
    }
    if (self[0x20] == 0) {
        s32 i, j, k, m, n, t, budget;
        f32 heading;
        func_00388398(&inner->timer);
        inner->scale -= 0.1f;
        if (inner->timer >= 91) {
            draw_callback2_add(eruptor_draw_gather, self);
            return;
        }
        draw_callback2_add(eruptor_draw_grow, self);
        heading = func_00388A28(D_L01_001E2AC0_0038A7B8.x - *(f32 *)(self + 0x10),
                                D_L01_001E2AC0_0038A7B8.y - *(f32 *)(self + 0x14));
        pos = self + 0x10;
        for (i = 0; i < 50; i++) {
            f32 r1, sz;
            s32 k;
            r1 = func_00389380(heading, rand_range_signed(0.0f, 2.268928f));
            a.f[0] = func_00388960(r1) * (func_0037E250(18.0f, 27.0f) * 0.0166666675f);
            a.f[1] = func_00388978(r1) * (func_0037E250(18.0f, 27.0f) * 0.0166666675f);
            a.f[2] = 0.0f;
            a.f[2] = func_0037E250(0.0f, 14.0f) * 0.0166666675f;
            sz = func_0037E250(0.8f, 1.2f);
            k = func_0037E208(25, 35);
            particle_spawn_streak(pos, &a, 30, 0x3F8080FF, 0x8080FF, 0.04f, sz, k, 0, 2.7f, 2.5f);
        }
        particle_spawn_sparkle(pos, 0x1C, 21.0f, 0.1f, 0xBF204080, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 15.0f, 0.1f, 0xBF2040A0, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 10.5f, 0.1f, 0xC0FFFFFF, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(pos, 0x1C, 7.5f, 0.1f, 0xB0FFFFFF, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_burst(pos, 40, 3.6f, 2.8f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
        particle_spawn_burst(pos, 40, 6.8f, 2.8f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
        particle_spawn_burst(pos, 40, 8.0f, 6.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
        eruptor_light(self);
        vec_sub_ab(&a, &D_L01_001E2AC0_0038A7B8, self + 0x10);
        {
            s32 d = (s32)(30.0f - func_00388770(&a));
            eruptor_warp_duration_us = d;
            if (d >= 0x1F) eruptor_warp_duration_us = 0x1E;
            else if (d < 0xF) eruptor_warp_duration_us = 0xF;
        }
        inner->effect = rumble_start(D_L01_002B3DE0_0038A7B8, 0);
        D_L01_001E2AC0_0038A7B8.f20 = 0.4f;
        D_L01_001E2AC0_0038A7B8.f40 = 0.15f;
        D_L01_001E2AC0_0038A7B8.f28 = 25;
        D_L01_001E2AC0_0038A7B8.f48 = 25;
        D_L01_001E2AC0_0038A7B8.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 r1, r2;
            s32 k;
            r2 = func_0037E250(0.08726646f, 0.5235988f);
            r1 = func_00389380(heading, rand_range_signed(0.0f, 1.3962634f));
            func_0037E4B8(&b, func_0037E250(8.0f, 15.0f) * 0.0166666675f, r1, r2);
            k = func_0037E208(100, 130);
            debris_spawn_us(pos, &b, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            s32 ri = (s32)rand_range_signed(2.0f, 6.0f);
            f32 sz, sp, ang;
            s32 k;
            u8 *p;
            b.f[0] = *(f32 *)(self + 0x10) + func_0037E250(-0.2f, 0.2f);
            b.f[1] = *(f32 *)(self + 0x14) + func_0037E250(-0.2f, 0.2f);
            b.f[2] = *(f32 *)(self + 0x18) + func_0037E250(-0.2f, 0.2f);
            sz = func_0037E250(0.15f, 0.2f);
            sp = func_0037E250(7.0f, 10.0f);
            ang = func_00389380(heading, rand_range_signed(0.0f, 1.3962634f));
            c.f[0] = func_00388960(ang) * (sp * 0.0166666675f);
            c.f[1] = func_00388978(ang) * (sp * 0.0166666675f);
            c.f[2] = 0.0f;
            c.f[2] = func_0037E250(0.0f, 12.0f) * 0.0166666675f;
            k = func_0037E208(0x5A, 0x96);
            sz *= 210000.0f;
            p = particle_spawn_sprite(&b, &c, k, 0x273538, ri, 0x7F, 0x7F, sz, sz, 0.00405555591f, 1);
            if (p != 0) {
                k = func_0037E1D8(3);
                p[2] = *(u8 *)(k + particle_type_textures_us.f184 + 0xA);
                p[3] = 0x44;
            }
        }
        n = func_003CF790(pos, 0, self, 0, 13.0f);
        budget = 10;
        if (n > 10) n = 10;
        if (n > 0) {
            u8 **list = ball_touched_mobys_us;
            s32 cnt = n;
            for (; cnt != 0; cnt--, list++) {
                if (func_0037E0B8(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                if (*list == (u8 *)D_001A4BE0_0038A7B8.body_moby) continue;
                if (!(8.0f < func_003887C8(pos, *list + 0x10))) continue;
                vec_sub_ab(&b, *list + 0x10, self + 0x10);
                func_00388830(&b, &b, func_0037E250(20.0f, 30.0f) * 0.0166666675f);
                enemy_bullet_spawn(self, pos, &b, 0x10000, 10.0f);
                budget--;
            }
        }
        k = budget + 5;
        for (t = 0; t < k; t++) {
            f32 r2, ang;
            r2 = func_0037E250(-0.34906584f, 0.2617994f);
            ang = func_0037E2A8();
            func_0037E4B8(&b, func_0037E250(20.0f, 30.0f) * 0.0166666675f, ang, r2);
            enemy_bullet_spawn(self, pos, &b, 0x10000, 10.0f);
        }
        self[0x20] = 1;
        return;
    }
    if (self[0x20] == 1) {
        s32 i;
        f32 heading;
        func_00388398(&inner->timer);
        if (inner->timer >= 87) {
            pos = self + 0x10;
            draw_callback2_add(eruptor_flash, self);
            for (i = 0; i < 100; i++) {
                f32 ang;
                s32 k;
                u8 *p;
                heading = func_00388A28(D_001A4BE0_0038A7B8.pos.x - game_camera_us.x,
                                        D_001A4BE0_0038A7B8.pos.y - game_camera_us.y);
                rand_range_signed(1.0f, 2.0f);
                gravity_up(pos, &b);
                func_00388830(&b, &b, 0.3f);
                vec_add_ab(&a, &inner->v, &b);
                ang = func_00389380(heading, rand_range_signed(0.0f, -6.2831855f));
                c.f[0] = func_00388960(ang) * 0.25f;
                c.f[1] = func_00388978(ang) * 0.25f;
                c.f[2] = 0.0f;
                k = func_0037E208(0x14, 0x28);
                p = particle_spawn_sprite(&a, &c, k, 0x4080FF, func_0037E208(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (p != 0) p[2] = *particle_type_textures_us.f5C;
            }
        } else {
            self[0x20] = 2;
        }
        return;
    }
    if (self[0x20] == 2) {
        s32 n;
        inner->scale += 0.5f;
        D_L01_001DDF74_0038A7B8 += 0.5f;
        D_L01_001DDF78_0038A7B8 += 0.7f;
        if (1.6f < inner->scale) inner->scale = 1.6f;
        if (func_00388398(&inner->damage_timer) == 0) {
            a.q = ((V_VH *)(self + 0x10))->q;
            a.f[3] = 2.0f;
            if (func_003894E8(&a, 100.0f) != -1) {
                if (func_00388398(&eruptor_warp_timer_us) == 0) frame_draw_callback_add(eruptor_warp, self);
                D_L01_001DDF70_0038A7B8 += 0.8f;
                inner->alpha -= 4;
                if (inner->alpha < 0) inner->alpha = 0;
                draw_callback2_add(eruptor_draw_rings, self);
                draw_callback2_add(eruptor_draw_grow, self);
            }
            n = func_003CF790(self + 0x10, 0, self, 0,
                              (1.0f - (f32)inner->damage_timer / 30.0f) * 8.0f + 3.0f);
            if (n > 0) {
                u8 **list = ball_touched_mobys_us;
                s32 cnt = n;
                for (; cnt != 0; cnt--, list++) {
                    s32 idx;
                    if (func_0037E0B8(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                    if (*list == (u8 *)D_001A4BE0_0038A7B8.body_moby && *(s16 *)(*list + 0xAA) != 0x1068) continue;
                    if (*(s16 *)(*list + 0xAA) == 0xA5A) continue;
                    vec_sub_ba(&b, *list + 0x10, self + 0x10);
                    func_00388830(&b, &b, 1.5f);
                    /* Retail scales the unset stack vector on the first accepted target. See RAC2's
                       part_update_fading_split_spark_pal in src/pal/game/002C19C0-flags.c. */
                    func_00388830(&hit, &hit, 2.0f);
                    idx = item_weapon_rows_us.f77;
                    damage_info_fill(&hit, self, 0x1030000, weapon_table_l01_us[idx].f6C, &b);
                    hit.v.q = b.q;
                    hit.b19 = 3;
                    hit.b18 = 5;
                    hit.i20 = 1;
                    hit.v.f[3] = 5627.9248f;
                    hit.h1A = *(u16 *)(*list + 0xAA);
                    damage_queue(*list, &hit);
                    func_L01_0031AC38(*list, 0x77, *(s32 *)(self + 0xB8));
                }
            }
        } else {
            self[0x20] = 3;
        }
        return;
    }
    if (self[0x20] == 3) {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            S_0820_38BB10 *e = &D_L01_002908A0[i];
            if (e->f30 == self) e->f30 = 0;
        }
        func_003BD360(self);
    }
}
/* localdecomp:end func_L01_0038A7B8 */
