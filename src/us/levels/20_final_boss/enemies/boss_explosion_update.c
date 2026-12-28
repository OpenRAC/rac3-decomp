#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"

extern void moby_remove_us(void *);

/* localdecomp:start func_L20_003ECBE0 */
#include "vu0.h"


extern s32 current_view_index_us;
extern s32 hero_moby __attribute__((section(".data")));
extern struct CameraTransform D_L20_001E2E80_003ECBE0[];
extern u8 D_L20_001E9BE0_003ECBE0[];
extern f32 D_L20_002C51D0_003ECBE0[];
extern u8 D_L20_00220258_003ECBE0[];
extern s32 random_offset_index_final_boss_us;
__asm__(".extern D_L20_001DF378, 4");

extern s32 moby_carry_pose(struct Moby *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 timer_tick_short_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void moby_carry_delta(struct Moby *, s32, u8 *, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern BossExplosionSmokeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 rand_angle_us(void);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void boss_explosion_draw(void);


/* Update of the boss explosion: rides its carrier, spawns further glare, smoke, debris and sprite
   bursts at set values of its countdown, registers the draw callback and removes the moby when
   the countdown ends. */
void boss_explosion_update_us(struct Moby *a0) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    struct BossExplosionVars *s = a0->pvar;
    f32 ang;
    f32 a;
    f32 b;

    if (s->platform != 0) {
        moby_carry_pose(a0, s->platform, &a0->position, &a0->rotation, &a0->position, &a0->rotation);
    }
    if (timer_tick_short_us(&s->timer) == 0) {
        ang = fast_atan2_us(D_L20_001E2E80_003ECBE0[current_view_index_us].pos - a0->position.x,
                            D_L20_001E2E80_003ECBE0[current_view_index_us].y - a0->position.y);
        qzero(&v0);
        if (s->platform != 0) {
            moby_carry_delta(a0, s->platform, &a0->position, &v0);
        }
        if (s->timer == 0x3A) {
            s32 i;
            for (i = 0; i < s->unk_32; i++) {
                rand_direction_us(&v1, s->unk_0C * 0.25f, s->unk_0C * 0.33333334f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare_us(&a0->position, &v1, rand_int_us(0x19, 0x28), 0.0040555559f);
            }
        }
        if (s->timer == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < s->unk_2C; i++) {
                BossExplosionSmokeParticle *q;
                sign = -sign;
                k = (random_offset_index_final_boss_us + 1) % 44;
                v1.x = a0->position.x + D_L20_002C51D0_003ECBE0[k] * s->unk_0C;
                random_offset_index_final_boss_us = k;
                k = (random_offset_index_final_boss_us + 1) % 44;
                v1.y = a0->position.y + D_L20_002C51D0_003ECBE0[k] * s->unk_0C;
                random_offset_index_final_boss_us = k;
                k = (random_offset_index_final_boss_us + 1) % 44;
                v1.z = a0->position.z + D_L20_002C51D0_003ECBE0[k] * s->unk_0C;
                random_offset_index_final_boss_us = k;
                a = rand_range_us(NTSC_FRAME_TIME, 0.033333335f) * s->unk_0C;
                b = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
                dir_from_angles_us(&v2, a, angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(90.0f))), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke_us(&v1, 0.0f, 1.0f, 1.01f, s->unk_0C * 1.5f * 210000.0f, sign, &v2,
                                      s->grow_max, 0);
                if (q != 0) {
                    BossExplosionSmokeState *p;
                    q->unk_0A = rand_int_us(0x28, 0x46);
                    q->unk_09 = 0x44;
                    p = &q->sub;
                    p->unk_04 = 3;
                    p->unk_1C = rand_int_us(1, 10);
                    p->unk_0A = 0x40;
                    p->unk_0B = q->unk_0A;
                }
            }
        }
        if (s->timer == 0x38) {
            s32 i;
            for (i = 0; i < s->unk_30; i++) {
                a = rand_range_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
                b = rand_angle_us();
                dir_from_angles_us(&v1, rand_range_us(10.0f, 20.0f) * NTSC_FRAME_TIME * s->unk_0C, b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn_us(&a0->position, &v1, rand_int_us(120, 150), 2, 0, 1);
            }
        }
        if (s->timer == 0x37 && s->unk_3C != 0) {
            u8 *g;
            s32 i;
            a = rand_angle_us();
            rand_direction_us(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &*(vu0_v4 *)&D_L20_001E2E80_003ECBE0[current_view_index_us].pos, &a0->position);
            vec3_cross_us(&v3, &v2, &v1);
            vec_set_length_us(&v3, &v3, 1.0f);
            g = D_L20_00220258_003ECBE0;
            for (i = 0; i < 100; i++) {
                s32 n;
                struct Particle *e;
                n = rand_range_signed_us(2.0f, 5.0f);
                vec_rotate_axis_us(&v4, &v3, &v1, a);
                vec_set_length_us(&v4, &v4, s->unk_0C * 0.25f);
                e = particle_spawn_sprite_us(&a0->position, &v4, rand_int_us(0x14, 0x1B),
                                      s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                }
                a = angle_add_us(a, 0.06346652f);
            }
        }
        if (s->timer == 0x36 && s->unk_16 != 0) {
            a = rand_angle_us();
            if (coll_sphere_push(&a0->position, 1.0f, 0x14, (u8 *)hero_moby) != 0) {
                v1 = *(vu0_v4 *)&((DataView2View2View2 *)D_L20_001E9BE0_003ECBE0)->unk_20;
                v2 = *(vu0_v4 *)D_L20_001E9BE0_003ECBE0;
            } else {
                rand_direction_us(&v1, 1.0f, 1.0f);
                v2 = a0->position;
            }
            vec_set_length_us(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length_us(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &*(vu0_v4 *)&D_L20_001E2E80_003ECBE0[current_view_index_us].pos, &a0->position);
            vec3_cross_us(&v4, &v3, &v1);
            vec_set_length_us(&v4, &v4, 1.0f);
            if (s->unk_36 != 0) {
                u8 *g = D_L20_00220258_003ECBE0;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_us(2.0f, 5.0f);
                    vec_rotate_axis_us(&v5, &v4, &v1, a);
                    vec_set_length_us(&v5, &v5, rand_range_us(5.0f, 9.0f) * NTSC_FRAME_TIME * s->unk_0C);
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite_us(&v2, &v5, rand_int_us(0x14, 0x1B),
                                              s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                        }
                    }
                    a = angle_add_us(a, 0.06346652f);
                }
            } else {
                u8 *g = D_L20_00220258_003ECBE0;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_us(2.0f, 5.0f);
                    vec_rotate_axis_us(&v5, &v4, &v1, a);
                    vec_set_length_us(&v5, &v5, s->unk_0C * 0.25f);
                    e = particle_spawn_sprite_us(&v2, &v5, rand_int_us(0x14, 0x1B),
                                          s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                    }
                    a = angle_add_us(a, 0.06346652f);
                }
            }
        }
        timer_tick_short_us(s->unk_14);
        draw_callback_add(boss_explosion_draw, a0);
    } else {
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L20_003ECBE0 */
