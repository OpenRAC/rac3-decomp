#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "version.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0038A7B8 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {
    f32 x, y, z, w;
    u8 unk_10[0x10];
    f32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30[0x10];
    f32 unk_40;
    s32 unk_44;
    s32 unk_48;
} __attribute__((aligned(16))) S_2A40;
typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 pad2[0xF0 - 0x70];
} __attribute__((aligned(16))) S_5600;
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 *unk_30;
    /* 0x34 */ u8 pad2[0x60 - 0x34];
} S_0820;
extern struct Hero D_001A4BE0_0038A7B8;
extern struct ItemWeaponRows item_weapon_rows_us;
extern S_2A40 D_L01_001E2AC0_0038A7B8;
extern struct GameCameraMp game_camera_us;
extern u8 *ball_touched_mobys_us[];
extern EruptorParticleTextures particle_type_textures_us;
extern u8 D_L01_002B3DE0_0038A7B8[];
extern S_5600 weapon_table_l01_us[];
extern S_0820 D_L01_002908A0[];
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
extern s32 hero_ground_carry_check(struct Moby *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_us(s32 *);
extern void draw_callback_add(void (*)(u8 *), struct Moby *);
extern void draw_callback2_add(void (*)(u8 *), struct Moby *);
extern void frame_draw_callback_add(void (*)(u8 *), struct Moby *);
extern void eruptor_draw_dome();
extern void eruptor_draw_gather(u8 *);
extern void eruptor_draw_grow(u8 *);
extern void eruptor_flash();
extern void eruptor_draw_rings();
extern void eruptor_warp();
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void particle_spawn_streak(void *, void *, s32, u32, u32, f32, f32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, u32, s32, s32, void *, s32, s32, s32, s32);
extern void eruptor_light(struct Moby *);
extern f32 vec_length_us(void *);
extern s32 rumble_start(void *, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ball_damage_us(void *, s32, struct Moby *, s32, f32);
extern f32 vec_distance_us(void *, void *);
extern s32 moby_damage_record_us(u8 *);
extern void vec_set_length_us(void *, void *, f32);
extern void enemy_bullet_spawn(struct Moby *, void *, void *, s32, f32);
extern f32 rand_angle_us(void);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void damage_info_fill(void *, struct Moby *, u32, f32, void *);
extern void damage_queue(u8 *, void *);
extern void weapon_acid_mod_us(u8 *, s32, s32);
extern void moby_remove_us(struct Moby *);
typedef struct {
    u8 pad[0x10];
    EruptorBlastUpdateView v;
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


/* Updates the Eruptor's blast through four phases: gathering, then the explosion (particles,
   rumble, camera shake and fragments thrown at nearby damageable mobys and at random), a short
   shower of sparks, then growing rings that damage what they touch while the damage timer runs,
   and finally removal. */
void eruptor_blast_update_us(struct Moby *self) {
    EruptorBlastUpdateView a, b, c;
    EruptorHit hit;
    struct EruptorBlastVars *inner = self->pvar;
    u8 *pos;

    if (hero_ground_carry_check(self)) vec_copy_unless_flag(&self->position, &self->position);
    if (timer_tick_us(&inner->intro_timer) == 0) {
        if (inner->intro_timer >= 16) {
            D_L01_001DDF84_0038A7B8 += 0.8f;
            D_L01_001DDF88_0038A7B8 += 0.4f;
        } else {
            D_L01_001DDF84_0038A7B8 -= 0.5f;
            D_L01_001DDF88_0038A7B8 -= 0.3f;
        }
        draw_callback_add(eruptor_draw_dome, self);
    }
    if (self->state == 0) {
        s32 i, j, k, m, n, t, budget;
        f32 heading;
        timer_tick_us(&inner->timer);
        inner->scale -= 0.1f;
        if (inner->timer >= 91) {
            draw_callback2_add(eruptor_draw_gather, self);
            return;
        }
        draw_callback2_add(eruptor_draw_grow, self);
        heading = fast_atan2_us(D_L01_001E2AC0_0038A7B8.x - self->position.x,
                                D_L01_001E2AC0_0038A7B8.y - self->position.y);
        pos = &self->position;
        for (i = 0; i < 50; i++) {
            f32 r1, sz;
            s32 k;
            r1 = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(130.0f)));
            a.f[0] = fast_cos_us(r1) * (rand_range_us(18.0f, 27.0f) * NTSC_FRAME_TIME);
            a.f[1] = fast_sin_us(r1) * (rand_range_us(18.0f, 27.0f) * NTSC_FRAME_TIME);
            a.f[2] = 0.0f;
            a.f[2] = rand_range_us(0.0f, 14.0f) * NTSC_FRAME_TIME;
            sz = rand_range_us(0.8f, 1.2f);
            k = rand_int_us(25, 35);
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
        vec_sub_ab(&a, &D_L01_001E2AC0_0038A7B8, &self->position);
        {
            s32 d = (s32)(30.0f - vec_length_us(&a));
            eruptor_warp_duration_us = d;
            if (d >= 0x1F) eruptor_warp_duration_us = 0x1E;
            else if (d < 0xF) eruptor_warp_duration_us = 0xF;
        }
        inner->rumble = rumble_start(D_L01_002B3DE0_0038A7B8, 0);
        D_L01_001E2AC0_0038A7B8.unk_20 = 0.4f;
        D_L01_001E2AC0_0038A7B8.unk_40 = 0.15f;
        D_L01_001E2AC0_0038A7B8.unk_28 = 25;
        D_L01_001E2AC0_0038A7B8.unk_48 = 25;
        D_L01_001E2AC0_0038A7B8.unk_2C = 0;
        for (j = 0; j < 5; j++) {
            f32 r1, r2;
            s32 k;
            r2 = rand_range_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(30.0f));
            r1 = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            dir_from_angles_us(&b, rand_range_us(8.0f, 15.0f) * NTSC_FRAME_TIME, r1, r2);
            k = rand_int_us(100, 130);
            debris_spawn_us(pos, &b, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            s32 ri = (s32)rand_range_signed_us(2.0f, 6.0f);
            f32 sz, sp, ang;
            s32 k;
            struct Particle *p;
            b.f[0] = self->position.x + rand_range_us(-0.2f, 0.2f);
            b.f[1] = self->position.y + rand_range_us(-0.2f, 0.2f);
            b.f[2] = self->position.z + rand_range_us(-0.2f, 0.2f);
            sz = rand_range_us(0.15f, 0.2f);
            sp = rand_range_us(7.0f, 10.0f);
            ang = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            c.f[0] = fast_cos_us(ang) * (sp * NTSC_FRAME_TIME);
            c.f[1] = fast_sin_us(ang) * (sp * NTSC_FRAME_TIME);
            c.f[2] = 0.0f;
            c.f[2] = rand_range_us(0.0f, 12.0f) * NTSC_FRAME_TIME;
            k = rand_int_us(0x5A, 0x96);
            sz *= 210000.0f;
            p = particle_spawn_sprite_us(&b, &c, k, 0x273538, ri, 0x7F, 0x7F, sz, sz, 0.00405555591f, 1);
            if (p != 0) {
                k = rand_below_us(3);
                p->texture = ((EruptorBlastUpdateUnk184 *)(k + particle_type_textures_us.unk_184))->unk_0A;
                p->blend = 0x44;
            }
        }
        n = ball_damage_us(pos, 0, self, 0, 13.0f);
        budget = 10;
        if (n > 10) n = 10;
        if (n > 0) {
            u8 **list = ball_touched_mobys_us;
            s32 cnt = n;
            for (; cnt != 0; cnt--, list++) {
                if (moby_damage_record_us(*list) == 0 && (((struct EruptorBlastList *)*list)->mode_flags & 0x4000) == 0) continue;
                if (*list == (u8 *)D_001A4BE0_0038A7B8.body_moby) continue;
                if (8.0f < vec_distance_us(pos, *list + 0x10)) {
                    vec_sub_ab(&b, *list + 0x10, &self->position);
                    vec_set_length_us(&b, &b, rand_range_us(20.0f, 30.0f) * NTSC_FRAME_TIME);
                    enemy_bullet_spawn(self, pos, &b, 0x10000, 10.0f);
                    budget--;
                }
            }
        }
        k = budget + 5;
        for (t = 0; t < k; t++) {
            f32 r2, ang;
            r2 = rand_range_us(-DEG_TO_RAD(20.0f), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
            ang = rand_angle_us();
            dir_from_angles_us(&b, rand_range_us(20.0f, 30.0f) * NTSC_FRAME_TIME, ang, r2);
            enemy_bullet_spawn(self, pos, &b, 0x10000, 10.0f);
        }
        self->state = 1;
        return;
    }
    if (self->state == 1) {
        s32 i;
        f32 heading;
        timer_tick_us(&inner->timer);
        if (inner->timer >= 87) {
            pos = &self->position;
            draw_callback2_add(eruptor_flash, self);
            for (i = 0; i < 100; i++) {
                f32 ang;
                KOREA_ONLY(f32 speed; f32 step;)
                s32 k;
                struct Particle *p;
                KOREA_ONLY(speed = 15.0f;)
                heading = fast_atan2_us(D_001A4BE0_0038A7B8.pos.x - game_camera_us.x,
                                        D_001A4BE0_0038A7B8.pos.y - game_camera_us.y);
                rand_range_signed_us(1.0f, 2.0f);
                gravity_up(pos, &b);
                vec_set_length_us(&b, &b, 0.3f);
                vec_add_ab(&a, &inner->unk_10, &b);
                ang = angle_add_us(heading, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
#ifdef VERSION_KR
                step = fast_cos_us(ang) * NTSC_FRAME_TIME;
                c.f[0] = step * speed;
                step = fast_sin_us(ang) * NTSC_FRAME_TIME;
                c.f[1] = step * speed;
#else
                c.f[0] = fast_cos_us(ang) * 0.25f;
                c.f[1] = fast_sin_us(ang) * 0.25f;
#endif
                c.f[2] = 0.0f;
                k = rand_int_us(0x14, 0x28);
                /* BUG: the limits are the wrong way round, so this is always -2. */
                p = particle_spawn_sprite_us(&a, &c, k, 0x4080FF, rand_int_us(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (p != 0) p->texture = *particle_type_textures_us.unk_5C;
            }
        } else {
            self->state = 2;
        }
        return;
    }
    if (self->state == 2) {
        s32 n;
        inner->scale += 0.5f;
        D_L01_001DDF74_0038A7B8 += 0.5f;
        D_L01_001DDF78_0038A7B8 += 0.7f;
        if (1.6f < inner->scale) inner->scale = 1.6f;
        if (timer_tick_us(&inner->damage_timer) == 0) {
            a.q = *(vu0_q *)&self->position;
            a.f[3] = 2.0f;
            if (sphere_frustum_classify_us(&a, 100.0f) != -1) {
                if (timer_tick_us(&eruptor_warp_timer_us) == 0) frame_draw_callback_add(eruptor_warp, self);
                D_L01_001DDF70_0038A7B8 += 0.8f;
                inner->alpha -= 4;
                if (inner->alpha < 0) inner->alpha = 0;
                draw_callback2_add(eruptor_draw_rings, self);
                draw_callback2_add(eruptor_draw_grow, self);
            }
            n = ball_damage_us(&self->position, 0, self, 0,
                              (1.0f - (f32)inner->damage_timer / 30.0f) * 8.0f + 3.0f);
            if (n > 0) {
                u8 **list = ball_touched_mobys_us;
                s32 cnt = n;
                for (; cnt != 0; cnt--, list++) {
                    s32 idx;
                    if (moby_damage_record_us(*list) == 0 && (((struct EruptorBlastList *)*list)->mode_flags & 0x4000) == 0) continue;
                    if (*list == (u8 *)D_001A4BE0_0038A7B8.body_moby && ((struct EruptorBlastList *)*list)->oclass != 0x1068) continue;
                    if (((struct EruptorBlastList *)*list)->oclass == 0xA5A) continue;
                    vec_sub_ba(&b, *list + 0x10, &self->position);
                    vec_set_length_us(&b, &b, 1.5f);
                    /* Retail scales the unset stack vector on the first accepted target. See RAC2's
                       part_update_fading_split_spark_pal in src/pal/game/002C19C0-flags.c. */
                    vec_set_length_us(&hit, &hit, 2.0f);
                    idx = item_weapon_rows_us.weapon_table_index;
                    damage_info_fill(&hit, self, 0x1030000, weapon_table_l01_us[idx].damage, &b);
                    hit.v.q = b.q;
                    hit.unk_19 = 3;
                    hit.unk_18 = 5;
                    hit.unk_20 = 1;
                    hit.v.f[3] = 5627.9248f;
                    hit.unk_1A = ((EruptorBlastUpdateList *)(*list))->oclass;
                    damage_queue(*list, &hit);
                    weapon_acid_mod_us(*list, 0x77, (s32)self->parent);
                }
            }
        } else {
            self->state = 3;
        }
        return;
    }
    if (self->state == 3) {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            S_0820 *e = &D_L01_002908A0[i];
            if (e->unk_30 == self) e->unk_30 = 0;
        }
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L01_0038A7B8 */
