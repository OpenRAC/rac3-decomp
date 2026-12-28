#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "structs/effects_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_003492A8 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
/* Per-frame update of the big blast: eases the fog flash back, spins its six angles, ticks its
   timers and queues its draw, and removes the moby once its timers and fog flash are over. Along
   the way it throws glare streaks in the first frames, a glow trail behind it, and puffs of smoke
   along the ground when it is close above it. */
void big_blast_update_us(struct Moby *m) {
    extern void func_L01_004C6EC8_003492A8(void *, void *);
    extern void blast_fog_flash_update_us(struct BlastFogFlashVars *);
    extern f32 angle_add_us(f32, f32);
    extern s32 timer_tick_short_us(void *);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    extern void func_L01_00402768_003492A8(void *, void *);
    extern void func_L01_0034A280_003492A8(u8 *);
    extern f32 func_L01_004408C0_003492A8(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 func_L01_00440918_003492A8(f32, f32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern s32 func_L01_00440878_003492A8(s32, s32);
    extern void func_L01_004C6F70_003492A8(void *, void *, void *);
    extern struct Particle *particle_spawn_glare_us(void *, void *, s32, f32);
    extern f32 func_L01_00440978_003492A8(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern u8 *func_L01_0046D1D0_003492A8(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 func_L01_00440848_003492A8(s32);
    struct BlastFogFlashVars *v = m->pvar;
    SpawnExplosionEffectsView q10, q20, q30, q40, q50, q60;
    s32 state, n, i, j;
    f32 t, d, e, lim, nf, f, vy;

    func_L01_004C6EC8_003492A8(&m->position, &m->position);
    blast_fog_flash_update_us(v);
    v->unk_00 = angle_add_us(v->unk_00, DEG_TO_RAD(3.0f));
    v->unk_04 = angle_add_us(v->unk_04, DEG_TO_RAD(0.2f));
    v->unk_08 = angle_add_us(v->unk_08, DEG_TO_RAD(0.25f));
    v->unk_0C = angle_add_us(v->unk_0C, -DEG_TO_RAD(0.25f));
    v->unk_10 = angle_add_us(v->unk_10, DEG_TO_RAD(0.4f));
    v->unk_14 = angle_add_us(v->unk_14, -DEG_TO_RAD(0.4f));
    timer_tick_short_us(&v->timer_1E);
    timer_tick_short_us(v->unk_34);
    timer_tick_us(v->unk_40);
    if (timer_tick_short_us(v->unk_1C) != 0) {
        if (v->timer_1E == 0) {
            if (v->timer_4C == 0) moby_remove_us(m);
            return;
        }
    }
    if (v->state < 4) func_L01_00402768_003492A8(func_L01_0034A280_003492A8, m);

    if (v->timer_1E >= 54) {
        n = 20;
        switch (v->state) {
        case 2:
            n = 10;
            break;
        case 3:
            n = 5;
            break;
        case 4:
            n = 2;
            break;
        }
        for (i = 0; i < n; i++) {
            f = func_L01_004408C0_003492A8(16.0f, 32.0f);
            vec_scale_us(&q10, m->matrix, f * NTSC_FRAME_TIME);
            t = func_L01_00440918_003492A8(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            d = func_L01_00440918_003492A8(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            quaternion_from_axis_angle_us(&q30, &m->matrix[1], t);
            quat_rotate_vec_us(&q20, &q10, &q30);
            quaternion_from_axis_angle_us(&q30, m->matrix, d);
            quat_rotate_vec_us(&q20, &q20, &q30);
            j = func_L01_00440878_003492A8(0x14, 0x28);
            func_L01_004C6F70_003492A8(&q20, &q20, &m->position);
            particle_spawn_glare_us(&m->position, &q20, j, 0.00405555591f);
        }
    }

    if (v->state < 3 && (u16)(v->timer_1E - 13) < 27) {
        f32 a, b, c;
        a = func_L01_004408C0_003492A8(-DEG_TO_RAD(55.0f), -DEG_TO_RAD(80.0f));
        b = func_L01_00440978_003492A8();
        c = func_L01_004408C0_003492A8(0.0f, 0.5f);
        dir_from_angles_us(&q10, c * NTSC_FRAME_TIME, b, a);
        f = func_L01_004408C0_003492A8(0.25f, 0.75f) * 210000.0f;
        vec_scale_us(&q20, m->matrix, -0.44999998807907104f);
        vec_add_ba(&q20, &m->position, &q20);
        q30.v[0] = q20.v[0] + func_L01_00440918_003492A8(0.0f, 0.25f);
        q30.v[1] = q20.v[1] + func_L01_00440918_003492A8(0.0f, 0.25f);
        q30.v[2] = q20.v[2] + func_L01_00440918_003492A8(0.0f, 0.25f);
        func_L01_004C6F70_003492A8(&q10, &q10, &q30);
        func_L01_0046D1D0_003492A8(&q30, &q10, 0x4F93E5FF, 0x102434EE, f, func_L01_00440878_003492A8(30, 45), 1, 0.5f, -1, -1, 0);
    }

    lim = ((f32)v->timer_1E * v->unk_24 * -3.0f + 4.0f) * 1.5f;
    vy = v->unk_18;
    e = m->position.z - vy;
    if (0.0f < e && e < lim && v->timer_1E >= 26) {
        f32 r = e / lim;
        f32 one = 1.0f;
        s32 c;
        s32 k;
        *(vu0_q *)&q10 = 0;
        q10.v[2] = one;
        q10.v[3] = one;
        c = (s32)((one - r) * 30.0f);
        r = r * -0.6499999761581421f;
        r = r + 0.75f;
        if (!(0 < c)) c = 1;
        vec3_cross_us(&q20, &q10, m->matrix);
        nf = (f32)c;
        vec_set_length_us(&q20, &q20, lim * r);
        *(SpawnExplosionEffectsView *)&q30 = *(SpawnExplosionEffectsView *)&m->position;
        q30.v[2] = vy + 0.25f;
        vec_add_ba(&q40, &q30, &q20);
        vec_sub_ab(&q50, &q30, &q20);
        vec_sub_ab(&q60, &q50, &q40);
        vec_scale_us(&q60, &q60, one / nf);
        switch (v->state) {
        case 2:
            c = (s32)(nf * 0.6f);
            break;
        case 3:
            c = (s32)(nf * 0.3f);
            break;
        case 4:
            c = (s32)(nf * 0.1f);
            break;
        }
        for (k = 0; k < c; k++) {
            s32 r = func_L01_00440848_003492A8(0x10);
            s32 neg = func_L01_00440848_003492A8(2);
            struct Particle *o;
            if (neg != 0) r = -r;
            f = func_L01_004408C0_003492A8(0.20000000298023224f, 1.5f);
            o = particle_spawn_smoke_us(&q40, 0.30000001192092896f, 1.0f, 0.8999999761581421f, f * 210000.0f, r, zero_vector_us_l01, 0x7F204080, 1);
            vec_add_ab(&q40, &q40, &q60);
            if (o != 0) {
                s32 rr;
                SmokeData *data;
                rr = func_L01_00440878_003492A8(8, 0x19);
                o->timer = rr;
                o->draw_range = 0x44;
                data = &o->data.smoke;
                data->state = 2;
                data->alpha = func_L01_00440878_003492A8(0x50, 0x7F);
                data->fade_frames = o->timer;
            }
        }
    }
}
/* localdecomp:end func_L01_003492A8 */
