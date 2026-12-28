#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/effects_types.h"

/*
 * NTSC-U version of `quantum_whip_wave_spawn` in
 * src/levels/shared/effects/ground_dust_palette_get.c: v->x14 is 0x28 (PAL 0x21).
 */
/* localdecomp:start func_L01_003D6578 */
extern void gravity_direction_us(void *, void *, s32);
extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 angle_add_us(f32 a, f32 b);
extern void mat3_from_euler_vu0_us(void *a, void *b);
extern void moby_set_colour(void *, s32, s32, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern f32 vec_length_xy_us(void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);

/*
 * Spawns the Quantum Whip cutting wave (class 0x1CB8, 0.5 u/frame, 40 frames) at pos, flying along
 * dir.
 */
QuantumWaveMoby *quantum_whip_wave_spawn_us(void *unused_a0, vu0_q *pos, f32 *dir) {
    f32 tmp[4];
    f32 scaled[4];
    f32 hdg;
    QuantumWaveMoby *m;
    QuantumWaveVars *v;
    gravity_direction_us(pos, tmp, 1);
    m = (QuantumWaveMoby *)moby_spawn_us(0x1CB8, 0x200);
    if (m) {
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->state = 0;
        v = m->pvar;
        m->pos = *pos;
        *(vu0_q *)v = *(vu0_q *)dir;
        m->scale = 0.1f;
        v->unk_10 = 0;
        v->unk_14 = 0x28;
        vec_set_length_us(scaled, dir, 1.0f);
        v->unk_150 = -2.25f;
        v->unk_2C = -1;
        v->unk_140 = 2.25f;
        v->unk_144 = 0;
        v->unk_148 = 0;
        v->unk_14C = 1.0f;
        v->unk_154 = 0;
        v->unk_158 = 0;
        v->unk_15C = 1.0f;
        v->unk_24 = 0;
        hdg = fast_atan2_us(dir[0], dir[1]);
        m->angle = angle_add_us(hdg, DEG_TO_RAD(90.0f));
        m->unk_F0 = -fast_atan2_us(vec_length_xy_us(dir), dir[2]);
        mat3_from_euler_vu0_us(m->unk_C0, &m->unk_F0);
        vec_set_length_us(v, v, 0.5f);
        vec_set_length_us(m->unk_D0, m->unk_D0, 3.0f);
        m->mode_flags = (m->mode_flags | 0x100) & 0xFDFF;
        m->opacity = 0x40;
        moby_set_colour(m, 0, 0, 0);
        v->curve = projectile_curve_acquire(m, 1.0f, 1.0f, 1.0f, 0);
    }
    return m;
}
/* localdecomp:end func_L01_003D6578 */
