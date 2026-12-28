#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_camera.h"
#include "structs/weapons_types.h"

extern f32 fast_atan2_us(f32, f32);
extern s32 current_view_index_us;
extern struct CameraTransform camera_transform_rilgar_us[];
extern HomingRocketBlastParticlesParticleTextureLists particle_texture_lists_rilgar_us;
extern f32 scatter_table_next(void);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L12_003D46D0 */
#include "vu0.h"


extern vu0_v4 coll_hit_normal_rilgar_us[];
extern s32 hero_moby[];
extern s32 D_L12_001DF000_003D46D0;
__asm__(".extern D_L12_001DF000_003D46D0, 4");
extern s32 D_L12_001DF004_003D46D0;
__asm__(".extern D_L12_001DF004_003D46D0, 4");
extern s32 homing_rocket_second_ring_enabled_us;
__asm__(".extern D_L12_001DF014, 4");
extern s32 D_L12_001DF018_003D46D0;
__asm__(".extern D_L12_001DF018_003D46D0, 4");
extern u32 homing_rocket_smoke_colour_us;
__asm__(".extern D_L12_001DF034, 4");
extern u32 homing_rocket_ring_colour_us;
__asm__(".extern D_L12_001DF038, 4");
extern s32 D_L12_001DF03C_003D46D0;
__asm__(".extern D_L12_001DF03C_003D46D0, 4");

extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern void rand_direction_us(void *, f32, f32);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 rand_angle_us(void);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void draw_callback_add(void *, void *);
extern void homing_rocket_flash_draw_us(u8 *);

/* Runs the explosion after impact, one effect on each of particular frames of the countdown at
   pvars +0x24 (glares, smoke with debris, and two rings of sprites), queues the flash draw, and
   deletes the moby when the countdown ends. */
void homing_rocket_explosion_update_us(struct Moby *m, struct HomingRocketVars *v) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 g;
    f32 yaw;
    f32 ang;
    s32 i1, i2, i3, i4, i5;
    struct HomingRocketExplosionRecord2 *p1; u8 *p2, *p3, *p4;

    if (timer_tick_us(&v->timer_24) == 0) {
    {
        struct CameraTransform *e = &camera_transform_rilgar_us[current_view_index_us];
        yaw = fast_atan2_us(e->pos - m->position.x, e->y - m->position.y);
    }
    if (v->timer_24 == 0x3A) {
        for (i1 = 0; i1 < D_L12_001DF004_003D46D0; i1++) {
            rand_direction_us(&a, 0.4375f, 0.58333337f);
            a.z *= 0.25f;
            particle_spawn_glare_us(&m->position, &a, rand_int_us(0x19, 0x28), 0.0040555559f);
        }
    }
    if (v->timer_24 == 0x39) {
        s32 sign = 1;
        for (i2 = 0; i2 < D_L12_001DF000_003D46D0; i2++) {
            f32 sp, pitch, roll;
            sign = -sign;
            a.x = m->position.x + scatter_table_next() * 1.75f;
            a.y = m->position.y + scatter_table_next() * 1.75f;
            a.z = m->position.z + scatter_table_next() * 1.75f * 0.25f;
            sp = rand_range_us(NTSC_FRAME_TIME, 0.033333335f) * 1.75f;
            pitch = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
            roll = angle_add_us(yaw, rand_range_signed_us(0.0f, DEG_TO_RAD(90.0f)));
            dir_from_angles_us(&b, sp, roll, pitch);
            b.z *= 0.25f;
            p1 = (struct HomingRocketExplosionRecord2 *)particle_spawn_smoke_us(&a, 0.0f, 1.0f, 1.01f, 551250.0f, sign, &b, homing_rocket_smoke_colour_us, 0);
            if (p1 != 0) {
                s32 n = rand_int_us(0x28, 0x46);
                struct HomingRocketExplosionRecord *q = p1->unk_20;
                p1->unk_09 = 0x44;
                p1->unk_0A = n;
                q->unk_04 = 3;
                n = rand_int_us(1, 10);
                q->unk_0A = 0x40;
                q->unk_1C = (f32)(n);
                q->unk_0B = (u8)(p1)->unk_0A;
            }
        }
    }
    if (v->timer_24 == 0x37 && D_L12_001DF018_003D46D0 != 0) {
        ang = rand_angle_us();
        rand_direction_us(&a, 1.0f, 1.0f);
        vec_sub_ba(&b, &camera_transform_rilgar_us[current_view_index_us], &m->position);
        vec3_cross_us(&c, &b, &a);
        vec_set_length_us(&c, &c, 1.0f);
        for (i3 = 0; i3 < 100; i3++) {
            s32 k = (s32)rand_range_signed_us(2.0f, 5.0f);
            vec_rotate_axis_us(&d, &c, &a, ang);
            vec_set_length_us(&d, &d, 0.4375f);
            d.z *= 0.25f;
            p2 = particle_spawn_sprite_us(&m->position, &d, rand_int_us(0x14, 0x1B), homing_rocket_ring_colour_us, k, 0x4F, 0, 404250.0f,
                                  441000.03f, 0.0f, 1);
            if (p2 != 0) {
                p2[2] = *particle_texture_lists_rilgar_us.unk_170;
            }
            ang = angle_add_us(ang, 0.06346652f);
        }
    }
    if (v->timer_24 == 0x36 && homing_rocket_second_ring_enabled_us != 0) {
        ang = rand_angle_us();
        if (coll_sphere_push(&m->position, 1.0f, 0x14, (void *)hero_moby[0]) != 0) {
            a = coll_hit_normal_rilgar_us[0];
            b = coll_hit_normal_rilgar_us[-2];
        } else {
            rand_direction_us(&a, 1.0f, 1.0f);
            b = m->position;
        }
        vec_set_length_us(&a, &a, 0.05f);
        vec_add_ba(&b, &b, &a);
        vec_set_length_us(&a, &a, 1.0f);
        vec_sub_ba(&c, &camera_transform_rilgar_us[current_view_index_us], &m->position);
        vec3_cross_us(&d, &c, &a);
        vec_set_length_us(&d, &d, 1.0f);
        if (D_L12_001DF03C_003D46D0 != 0) {
            for (i4 = 0; i4 < 100; i4++) {
                s32 k = (s32)rand_range_signed_us(2.0f, 5.0f);
                vec_rotate_axis_us(&g, &d, &a, ang);
                vec_set_length_us(&g, &g, rand_range_us(5.0f, 9.0f) * NTSC_FRAME_TIME * 1.75f);
                g.z *= 0.25f;
                if (i4 % 3 == 0) {
                    p3 = particle_spawn_sprite_us(&b, &g, rand_int_us(0x14, 0x1B), homing_rocket_ring_colour_us, k, 0x4F, 0, 404250.0f,
                                          441000.03f, 0.0f, 1);
                    if (p3 != 0) {
                        p3[2] = *particle_texture_lists_rilgar_us.unk_170;
                    }
                }
                ang = angle_add_us(ang, 0.06346652f);
            }
        } else {
            for (i5 = 0; i5 < 100; i5++) {
                s32 k = (s32)rand_range_signed_us(2.0f, 5.0f);
                vec_rotate_axis_us(&g, &d, &a, ang);
                vec_set_length_us(&g, &g, 0.4375f);
                g.z *= 0.25f;
                p4 = particle_spawn_sprite_us(&b, &g, rand_int_us(0x14, 0x1B), homing_rocket_ring_colour_us, k, 0x4F, 0, 404250.0f,
                                      441000.03f, 0.0f, 1);
                if (p4 != 0) {
                    p4[2] = *particle_texture_lists_rilgar_us.unk_170;
                }
                ang = angle_add_us(ang, 0.06346652f);
            }
        }
    }
    timer_tick_us(&v->timer_34);
    draw_callback_add(homing_rocket_flash_draw_us, m);
    } else {
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L12_003D46D0 */
