#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* NTSC-U version of `glow_update`. Constants changed from PAL to NTSC-U: 75 -> 90. */
/* localdecomp:start func_L40_003DA778 */
#include "vu0.h"


typedef struct {
    f32 pulse_offset;
    f32 angle;
    s16 unk_08;
    s16 pad_A;
    f32 unk_0C;
    vu0_v4 pos;
    f32 dir[3];
    f32 unk_2C;
    u8 *p[4];
    u8 pad_40[2];
    u8 unk_42;
    u8 unk_43;
    s16 unk_44[4];
    u8 pad_4C[4];
    f32 unk_50[4];
} GlowVars;

extern void *D_L40_002497C0_003DA778;
extern vu0_v4 glow_flare_directions_us[8] __attribute__((section(".sdata")));
extern const f32 glow_sparkle_pulse_steps_us[] __attribute__((section(".sdata")));
extern vu0_v4 mp_game_cameras_l40_us;

extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void offset_down_gravity_us(void *, void *, void *, f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern void orb_trail_rotate_directions(void);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback2_add(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void nanotech_l01_orb_position(void *, void *, s32);
extern void glow_sparkle_set(void *, void *, s32);
extern void orb_trail_update_us(void *);
extern void glow_draw(u8 *);

/* Steps a four-armed moby: on spawn it copies its parent's position and orientation, sets up four
 * arm slots with random phases, and registers the first instance and its direction vectors in
 * globals. */
void glow_update_us(struct Moby *m) {
    GlowVars *d = m->pvar;
    struct LaserRecord *t;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    f32 f;
    f32 a;
    vu0_v4 v;
    u8 buf[16];

    switch (m->state) {
    case 0:
        m->state = 1;
        m->mode_flags |= 0x41;
        m->collision = 0;
        m->class_byte = 0;
        m->position = m->parent->position;
        m->rotation = m->parent->rotation;
        vec_set_length_us(&d->pos, &m->matrix[2], 0.5f);
        vec_add_ab(&d->pos, &d->pos, &m->position);
        *(s32 *)&d->pulse_offset = 0;
        d->unk_08 = 0;
        f = d->pulse_offset;
        d->angle = rand_range_mp_us(f, 3.1415927f);
        d->unk_0C = f;
        d->unk_42 = 0;
        for (i = 0; i < 4; i++) {
            d->unk_50[i] = rand_below_mp_us(0xFF);
            d->unk_44[i] = 0x5A;
        }
        for (j = 3; j >= 0; j--) {
            d->p[j] = 0;
        }
        if (D_L40_002497C0_003DA778 == 0) {
            mat3_from_euler_vu0_us(m->matrix, &m->rotation);
            D_L40_002497C0_003DA778 = m;
            m->update_dist = 0xFF;
            vec_set_length_us(&glow_flare_directions_us[0], m->matrix, 0.25f);
            glow_flare_directions_us[4] = m->matrix[2];
            vec_set_length_us(&glow_flare_directions_us[1], &m->matrix[1], 0.25f);
            glow_flare_directions_us[5] = m->matrix[0];
            vec_set_length_us(&glow_flare_directions_us[2], &m->matrix[2], 0.25f);
            glow_flare_directions_us[6] = m->matrix[1];
            vec_add_ab(&glow_flare_directions_us[3], m->matrix, &m->matrix[2]);
            vec_set_length_us(&glow_flare_directions_us[3], &glow_flare_directions_us[3], 0.25f);
            vec3_cross_us(&glow_flare_directions_us[7], &glow_flare_directions_us[3], &m->matrix[1]);
        }
        a = rand_range_mp_us(0.0f, 6.2831855f);
        dir_from_angles_us(d->dir, 1.0f, a, rand_range_mp_us(-1.5707964f, 1.5707964f));
        d->unk_2C = rand_range_signed_mp_us(0.785398f, 1.5707964f);
    case 1:
        t = (struct LaserRecord *)m->parent;
        m->position = t->position;
        *(vu0_q *)(&d->pos) = *(vu0_q *)&t->position;
        offset_down_gravity_us(&m->position, &d->pos, &d->pos, -0.5f);
        m->state = 2;
    case 2:
        *(vu0_q *)(&d->pos) = *(vu0_q *)&m->position;
        d->pos.z += 0.5f;
        for (k = 0; k < 4; k++) {
            struct GlowSparkle *p = (struct GlowSparkle *)d->p[k];
            if (p != 0) {
                p += 2;
                p->unk_08 = fast_sin_us(p->angle) * 0.15f + 0.25f;
                p->angle = angle_add_us(p->angle, glow_sparkle_pulse_steps_us[k]);
            }
        }
        d->pulse_offset = fast_sin_us(d->angle) * 0.06f;
        d->angle = angle_add_us(d->angle, DEG_TO_RAD(2.0f));
        if (D_L40_002497C0_003DA778 == m) {
            orb_trail_rotate_directions();
        }
        v = m->position;
        offset_down_gravity_us(&m->position, &v, &v, -0.5f);
        v.w = 1.0f;
        if (sphere_in_view_mp(&v, 0, 48.0f) >= 0) {
            draw_callback2_add(glow_draw, m);
            vec_distance_xy_us(&m->position, &mp_game_cameras_l40_us);
            for (n = 0; n < 4; n++) {
                nanotech_l01_orb_position(m, buf, n);
                glow_sparkle_set(m, buf, n);
            }
        }
        do {
        } while (0); /* an empty macro: its loop note aligns the case 3 label (retail's nop) */
        break;
    case 3:
        orb_trail_update_us(m);
        break;
    case 4:
        if (D_L40_002497C0_003DA778 == m) {
            orb_trail_rotate_directions();
        }
        break;
    }
}
/* localdecomp:end func_L40_003DA778 */
