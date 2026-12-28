#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/camera.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00534988 */
#include "vu0.h"


extern s32 D_L39_00241298_00534988;
extern struct GameCamera mp_game_cameras_us[];
extern u8 coll_hit_point_mp_us[];
extern f32 explosion_jitter_offsets_mp_us[];
extern u8 particle_texture_table_mp_us[];
extern s32 explosion_jitter_index_mp_us;
__asm__(".extern D_L39_0024AE68, 4");

extern s32 moby_carry_pose(struct Moby *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 timer_tick_short_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void moby_carry_delta(struct Moby *, s32, u8 *, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern struct Particle *particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern ExplosionMpSmokeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 func_L39_005B25C8_00534988(void);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void explosion_flash_draw(void);
extern void moby_remove_us(void *);


/* Per-tick update of an explosion effect moby. It counts down the timer at pvars +0x10 and
   releases one kind of debris at each of the values 0x3A to 0x36 (glare, smoke, debris pieces, a
   fan of 100 sprites, a jet of 100 sprites), then removes itself when the timer ends. pvars +0xC
   is the size and +0x38 a moby it rides on. */
void explosion_effect_update_mp_us(struct Moby *a0) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    struct ExplosionEffectVars *s = a0->pvar;
    f32 ang;
    f32 a;
    f32 b;

    if (s->platform != 0) {
        moby_carry_pose(a0, s->platform, &a0->position, &a0->rotation, &a0->position, &a0->rotation);
    }
    if (timer_tick_short_us(&s->timer) == 0) {
        ang = fast_atan2_us(mp_game_cameras_us[D_L39_00241298_00534988].position.x - a0->position.x,
                            mp_game_cameras_us[D_L39_00241298_00534988].position.y - a0->position.y);
        qzero(&v0);
        if (s->platform != 0) {
            moby_carry_delta(a0, s->platform, &a0->position, &v0);
        }
        if (s->timer == 0x3A) {
            s32 i;
            for (i = 0; i < s->unk_32; i++) {
                rand_direction_us(&v1, s->unk_0C * 0.25f, s->unk_0C * 0.3333333433f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare_us(&a0->position, &v1, rand_int_mp_us(0x19, 0x28), 0.00405555591f);
            }
        }
        if (s->timer == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < s->unk_2C; i++) {
                ExplosionMpSmokeParticle *q;
                sign = -sign;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.x = a0->position.x + explosion_jitter_offsets_mp_us[k] * s->unk_0C;
                explosion_jitter_index_mp_us = k;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.y = a0->position.y + explosion_jitter_offsets_mp_us[k] * s->unk_0C;
                explosion_jitter_index_mp_us = k;
                k = (explosion_jitter_index_mp_us + 1) % 44;
                v1.z = a0->position.z + explosion_jitter_offsets_mp_us[k] * s->unk_0C;
                explosion_jitter_index_mp_us = k;
                a = rand_range_mp_us(NTSC_FRAME_TIME, 0.0333333351f) * s->unk_0C;
                b = rand_range_signed_mp_us(0.0f, DEG_TO_RAD(80.0f));
                dir_from_angles_us(&v2, a, angle_add_us(ang, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(90.0f))), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke_us(&v1, 0.0f, 1.0f, 1.01f, s->unk_0C * 1.5f * 210000.0f, sign, &v2,
                                      s->grow_max, 0);
                if (q != 0) {
                    ExplosionMpSmokeState *p;
                    q->unk_0A = rand_int_mp_us(0x28, 0x46);
                    q->unk_09 = 0x44;
                    p = &q->sub;
                    p->unk_04 = 3;
                    p->unk_1C = rand_int_mp_us(1, 10);
                    p->unk_0A = 0x40;
                    p->unk_0B = q->unk_0A;
                }
            }
        }
        if (s->timer == 0x38) {
            s32 i;
            for (i = 0; i < s->unk_30; i++) {
                a = rand_range_mp_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
                b = func_L39_005B25C8_00534988();
                dir_from_angles_us(&v1, rand_range_mp_us(10.0f, 20.0f) * NTSC_FRAME_TIME * s->unk_0C, b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn_us(&a0->position, &v1, rand_int_mp_us(120, 150), 2, 0, 1);
            }
        }
        if (s->timer == 0x37 && s->unk_3C != 0) {
            u8 *g;
            s32 i;
            a = func_L39_005B25C8_00534988();
            rand_direction_us(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &*(vu0_v4 *)&mp_game_cameras_us[D_L39_00241298_00534988].position.x, &a0->position);
            vec3_cross_us(&v3, &v2, &v1);
            vec_set_length_us(&v3, &v3, 1.0f);
            g = particle_texture_table_mp_us;
            for (i = 0; i < 100; i++) {
                s32 n;
                struct Particle *e;
                n = rand_range_signed_mp_us(2.0f, 5.0f);
                vec_rotate_axis_us(&v4, &v3, &v1, a);
                vec_set_length_us(&v4, &v4, s->unk_0C * 0.25f);
                e = particle_spawn_sprite_us(&a0->position, &v4, rand_int_mp_us(0x14, 0x1B),
                                      s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                }
                a = angle_add_us(a, 0.06346652f);
            }
        }
        if (s->timer == 0x36 && s->unk_16 != 0) {
            a = func_L39_005B25C8_00534988();
            if (coll_sphere_push(&a0->position, 1.0f, 0x14, 0) != 0) {
                v1 = *(vu0_v4 *)&((CanisterHitPoint *)coll_hit_point_mp_us)->dir;
                v2 = *(vu0_v4 *)coll_hit_point_mp_us;
            } else {
                rand_direction_us(&v1, 1.0f, 1.0f);
                v2 = a0->position;
            }
            vec_set_length_us(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length_us(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &*(vu0_v4 *)&mp_game_cameras_us[D_L39_00241298_00534988].position.x, &a0->position);
            vec3_cross_us(&v4, &v3, &v1);
            vec_set_length_us(&v4, &v4, 1.0f);
            if (s->unk_36 != 0) {
                u8 *g = particle_texture_table_mp_us;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_mp_us(2.0f, 5.0f);
                    vec_rotate_axis_us(&v5, &v4, &v1, a);
                    vec_set_length_us(&v5, &v5, rand_range_mp_us(5.0f, 9.0f) * NTSC_FRAME_TIME * s->unk_0C);
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite_us(&v2, &v5, rand_int_mp_us(0x14, 0x1B),
                                              s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                        }
                    }
                    a = angle_add_us(a, 0.06346652f);
                }
            } else {
                u8 *g = particle_texture_table_mp_us;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_mp_us(2.0f, 5.0f);
                    vec_rotate_axis_us(&v5, &v4, &v1, a);
                    vec_set_length_us(&v5, &v5, s->unk_0C * 0.25f);
                    e = particle_spawn_sprite_us(&v2, &v5, rand_int_mp_us(0x14, 0x1B),
                                          s->color, n, 0x4F, 0, s->unk_0C * 231000.0f,
                                              s->unk_0C * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                    }
                    a = angle_add_us(a, 0.06346652f);
                }
            }
        }
        timer_tick_short_us(s->unk_14);
        draw_callback_add(explosion_flash_draw, a0);
    } else {
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L39_00534988 */
