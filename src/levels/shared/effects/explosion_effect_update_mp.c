#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/camera.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00535028 */
#include "vu0.h"


extern s32 split_screen_view_index;
extern struct GameCamera mp_game_cameras[];
extern u8 coll_hit_point_mp[];
extern f32 explosion_jitter_offsets[];
extern u8 particle_texture_table[];
extern s32 explosion_jitter_index;
__asm__(".extern D_L39_0024AD58, 4");

extern s32 moby_carry_pose(struct Moby *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern void moby_carry_delta(struct Moby *, s32, u8 *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int_mp(s32, s32);
extern struct Particle *particle_spawn_glare(void *, void *, s32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern ExplosionMpSmokeParticle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 rand_angle_mp(void);
extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void explosion_flash_draw(void);
extern void moby_remove(void *);


/* Per-tick update of an explosion effect moby. It counts down the timer at pvars +0x10 and
   releases one kind of debris at each of the values 0x3A to 0x36 (glare, smoke, debris pieces, a
   fan of 100 sprites, a jet of 100 sprites), then removes itself when the timer ends. pvars +0xC
   is the size and +0x38 a moby it rides on. */
void explosion_effect_update_mp(struct Moby *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    struct ExplosionEffectVars *pvars = moby->pvar;
    f32 camera_yaw;
    f32 a;
    f32 b;

    if (pvars->platform != 0) {
        moby_carry_pose(moby, pvars->platform, &moby->position, &moby->rotation, &moby->position, &moby->rotation);
    }
    if (timer_tick_short(&pvars->timer) == 0) {
        camera_yaw = fast_atan2(mp_game_cameras[split_screen_view_index].position.x - moby->position.x,
                            mp_game_cameras[split_screen_view_index].position.y - moby->position.y);
        qzero(&v0);
        if (pvars->platform != 0) {
            moby_carry_delta(moby, pvars->platform, &moby->position, &v0);
        }
        if (pvars->timer == 0x3A) {
            s32 i;
            for (i = 0; i < pvars->unk_32; i++) {
                rand_direction(&v1, pvars->unk_0C * 0.3f, pvars->unk_0C * 0.40000004f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare(&moby->position, &v1, (rand_int_mp(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (pvars->timer == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < pvars->unk_2C; i++) {
                ExplosionMpSmokeParticle *q;
                sign = -sign;
                k = (explosion_jitter_index + 1) % 44;
                v1.x = moby->position.x + explosion_jitter_offsets[k] * pvars->unk_0C;
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.y = moby->position.y + explosion_jitter_offsets[k] * pvars->unk_0C;
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.z = moby->position.z + explosion_jitter_offsets[k] * pvars->unk_0C;
                explosion_jitter_index = k;
                a = rand_range_mp(0.020000001f, 0.040000003f) * pvars->unk_0C;
                b = rand_range_signed_mp(0.0f, 1.3962634f);
                dir_from_angles(&v2, a, angle_add(camera_yaw, rand_range_signed_mp(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke(&v1, 0.0f, 1.0f, 1.01f, pvars->unk_0C * 1.5f * 210000.0f, sign, &v2,
                                      pvars->grow_max, 0);
                if (q != 0) {
                    ExplosionMpSmokeState *p;
                    q->unk_0A = (rand_int_mp(0x28, 0x46) * 5 + 2) / 6;
                    q->unk_09 = 0x44;
                    p = &q->sub;
                    p->unk_04 = 3;
                    p->unk_1C = (rand_int_mp(1, 10) * 5 + 2) / 6;
                    p->unk_0A = 0x40;
                    p->unk_0B = q->unk_0A;
                }
            }
        }
        if (pvars->timer == 0x38) {
            s32 i;
            for (i = 0; i < pvars->unk_30; i++) {
                a = rand_range_mp(0.43633232f, 0.7853982f);
                b = rand_angle_mp();
                dir_from_angles(&v1, rand_range_mp(10.0f, 20.0f) * 0.020000001f * pvars->unk_0C, b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn(&moby->position, &v1, rand_int_mp(100, 125), 2, 0, 1);
            }
        }
        if (pvars->timer == 0x37 && pvars->unk_3C != 0) {
            u8 *g;
            s32 i;
            a = rand_angle_mp();
            rand_direction(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &*(vu0_v4 *)&mp_game_cameras[split_screen_view_index].position.x, &moby->position);
            vec3_cross(&v3, &v2, &v1);
            vec_set_length(&v3, &v3, 1.0f);
            g = particle_texture_table;
            for (i = 0; i < 100; i++) {
                s32 n;
                struct Particle *e;
                n = rand_range_signed_mp(2.0f, 5.0f);
                vec_rotate_axis(&v4, &v3, &v1, a);
                vec_set_length(&v4, &v4, pvars->unk_0C * 0.3f);
                e = particle_spawn_sprite(&moby->position, &v4, (rand_int_mp(0x14, 0x1B) * 5 + 2) / 6,
                                      pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                }
                a = angle_add(a, 0.06346652f);
            }
        }
        if (pvars->timer == 0x36 && pvars->unk_16 != 0) {
            a = rand_angle_mp();
            if (coll_sphere_push(&moby->position, 1.0f, 0x14, 0) != 0) {
                v1 = *(vu0_v4 *)&((CanisterHitPoint *)coll_hit_point_mp)->dir;
                v2 = *(vu0_v4 *)coll_hit_point_mp;
            } else {
                rand_direction(&v1, 1.0f, 1.0f);
                v2 = moby->position;
            }
            vec_set_length(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &*(vu0_v4 *)&mp_game_cameras[split_screen_view_index].position.x, &moby->position);
            vec3_cross(&v4, &v3, &v1);
            vec_set_length(&v4, &v4, 1.0f);
            if (pvars->unk_36 != 0) {
                u8 *g = particle_texture_table;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_mp(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, rand_range_mp(5.0f, 9.0f) * 0.020000001f * pvars->unk_0C);
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, (rand_int_mp(0x14, 0x1B) * 5 + 2) / 6,
                                              pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                        }
                    }
                    a = angle_add(a, 0.06346652f);
                }
            } else {
                u8 *g = particle_texture_table;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed_mp(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, pvars->unk_0C * 0.3f);
                    e = particle_spawn_sprite(&v2, &v5, (rand_int_mp(0x14, 0x1B) * 5 + 2) / 6,
                                          pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e->texture = *((ExplosionEffectUpdateMpData *)g)->unk_170;
                    }
                    a = angle_add(a, 0.06346652f);
                }
            }
        }
        timer_tick_short(pvars->unk_14);
        draw_callback_add(explosion_flash_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L39_00535028 */
