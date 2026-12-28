#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003DDC58 */

typedef struct {
    u8 pad0[0xC];
    f32 unk_0C;
    s16 type;
    u8 pad12[2];
    s16 timer;
    s16 unk_16;
    u8 pad18[0x30 - 0x18];
    s16 unk_30;
    s16 f32;
    u8 pad34[2];
    s16 unk_36;
    void *platform;
    s16 unk_3C;
    u8 pad3E[0x60 - 0x3E];
    s32 color;
} Fx_L01_003DDC58;



extern struct CameraTransform camera_transform_us[];
extern Glob particle_type_textures_us;
extern f32 coll_hit_normal_us[];
extern u8 D_L01_003DDC50[];
extern s32 current_view_index_us;
extern s32 hero_moby[];

extern void moby_carry_pose(void *, void *, void *, void *, void *, void *);
extern void moby_carry_delta(void *, void *, void *, void *);
extern s32 timer_tick_short_us(void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern s32 coll_sphere_push(void *, f32, s32, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_remove_us(void *);

/*
 * Update of a timed burst effect. While the countdown at pvars+0x10 runs, particular values of it
 * (counted at 60 frames a second) emit different rings, sprays and fans of sparks; then the moby
 * is removed.
 */
void burst_effect_update_us(struct Moby *obj) {
    Fx_L01_003DDC58 *p = obj->pvar;
    f32 v0[4];
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
    f32 v40[4];
    f32 v50[4];
    f32 a;
    f32 b;
    f32 c;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 l;
    s32 n;
    s32 n2;
    s32 n3;
    struct Particle *o;

    if (p->platform != 0) {
        moby_carry_pose(obj, p->platform, (u8 *)&obj->position, (u8 *)&obj->rotation, (u8 *)&obj->position, (u8 *)&obj->rotation);
    }
    if (timer_tick_short_us(&p->type) == 0) {
        qzero(v0);
        if (p->platform != 0) {
            moby_carry_delta(obj, p->platform, (u8 *)&obj->position, v0);
        }
        if (p->type == 0x3A) {
            for (i = 0; i < p->f32; i++) {
                rand_direction_us(v10, p->unk_0C * 0.25f, p->unk_0C * 0.333333343f);
                vec_add_ab(v10, v10, v0);
                particle_spawn_glare_us((u8 *)&obj->position, v10, rand_int_us(25, 40), 0.00405555591f);
            }
        }
        if (p->type == 0x38) {
            for (j = 0; j < p->unk_30; j++) {
                a = rand_range_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
                b = rand_angle_us();
                c = rand_range_us(10.0f, 20.0f);
                dir_from_angles_us(v10, c * NTSC_FRAME_TIME * p->unk_0C, b, a);
                vec_add_ab(v10, v10, v0);
                debris_piece_spawn_us((u8 *)&obj->position, v10, rand_int_us(120, 150), 2, 0, 1);
            }
        }
        if (p->type == 0x37 && p->unk_3C != 0) {
            a = rand_angle_us();
            rand_direction_us(v10, 1.0f, 1.0f);
            vec_sub_ba(v20, (&camera_transform_us[current_view_index_us].pos), (u8 *)&obj->position);
            vec3_cross_us(v30, v20, v10);
            vec_set_length_us(v30, v30, 1.0f);
            for (k = 0; k < 100; k++) {
                n = (s32)rand_range_signed_us(2.0f, 5.0f);
                vec_rotate_axis_us(v40, v30, v10, a);
                vec_set_length_us(v40, v40, p->unk_0C * 0.25f);
                o = particle_spawn_sprite_us((u8 *)&obj->position, v40, rand_int_us(20, 27), p->color, n, 0x4F, 0, p->unk_0C * 231000.0f,
                                      p->unk_0C * 252000.016f, 0.0f, 1);
                if (o != 0) {
                    o->texture = *particle_type_textures_us.unk_170;
                }
                a = angle_add_us(a, 0.0634665191f);
            }
        }
        if (p->type == 0x36 && p->unk_16 != 0) {
            a = rand_angle_us();
            if (coll_sphere_push((u8 *)&obj->position, 1.0f, 20, hero_moby[0]) != 0) {
                *(vu0_q *)v10 = *(vu0_q *)coll_hit_normal_us;
                *(vu0_q *)v20 = *(vu0_q *)(coll_hit_normal_us - 8);
            } else {
                rand_direction_us(v10, 1.0f, 1.0f);
                *(vu0_q *)v20 = *(vu0_q *)(u8 *)&obj->position;
            }
            vec_set_length_us(v10, v10, 0.0500000007f);
            vec_add_ba(v20, v20, v10);
            vec_set_length_us(v10, v10, 1.0f);
            vec_sub_ba(v30, (&camera_transform_us[current_view_index_us].pos), (u8 *)&obj->position);
            vec3_cross_us(v40, v30, v10);
            vec_set_length_us(v40, v40, 1.0f);
            if (p->unk_36 != 0) {
                for (m = 0; m < 100; m++) {
                    n2 = (s32)rand_range_signed_us(2.0f, 5.0f);
                    vec_rotate_axis_us(v50, v40, v10, a);
                    vec_set_length_us(v50, v50, rand_range_us(5.0f, 9.0f) * NTSC_FRAME_TIME * p->unk_0C);
                    if (m % 3 == 0) {
                        o = particle_spawn_sprite_us(v20, v50, rand_int_us(20, 27), p->color, n2, 0x4F, 0, p->unk_0C * 231000.0f,
                                              p->unk_0C * 252000.016f, 0.0f, 1);
                        if (o != 0) {
                            o->texture = *particle_type_textures_us.unk_170;
                        }
                    }
                    a = angle_add_us(a, 0.0634665191f);
                }
            } else {
                for (l = 0; l < 100; l++) {
                    n3 = (s32)rand_range_signed_us(2.0f, 5.0f);
                    vec_rotate_axis_us(v50, v40, v10, a);
                    vec_set_length_us(v50, v50, p->unk_0C * 0.25f);
                    o = particle_spawn_sprite_us(v20, v50, rand_int_us(20, 27), p->color, n3, 0x4F, 0, p->unk_0C * 231000.0f,
                                          p->unk_0C * 252000.016f, 0.0f, 1);
                    if (o != 0) {
                        o->texture = *particle_type_textures_us.unk_170;
                    }
                    a = angle_add_us(a, 0.0634665191f);
                }
            }
        }
        timer_tick_short_us(&p->timer);
        draw_callback_add(D_L01_003DDC50, obj);
    } else {
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_003DDC58 */
