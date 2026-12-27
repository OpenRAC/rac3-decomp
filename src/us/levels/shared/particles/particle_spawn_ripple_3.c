#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern void particle_free_us(Particle *);

/* localdecomp:start func_L01_004681E8 */
extern u8 ball_touched_mobys_us[];
extern void func_L01_00474030_004681E8(s32 a0, f32 *a1, f32 *a2, void *a3, f32 f12, f32 f13);
extern s32 timer_tick_short_us(s16 *);
extern s32 colour_from_floats(f32 a, f32 b, f32 c, f32 d);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void blast_damage_apply(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 stack0, f32 f12, f32 f13, f32 f14);

/*
 * Update of particle type 0x36: advances a parameter and passes it with the position to
 * func_L01_00477888, fades it over its last 7 frames, damages what it touches (ignoring its owner)
 * and applies a blast there.
 */
void particle_damage_blast_update_us(Particle *particle) {
    DamageBlastData *data = &particle->data.damage_blast;
    vu0_v4 *pos = &particle->position;
    s32 r;
    f32 h;
    f32 d0[4] __attribute__((aligned(16)));
    f32 d1[4] __attribute__((aligned(16)));
    f32 loc30;
    f32 loc34;
    *(vu0_q *)d0 = *(vu0_q *)&*pos;
    data->unk_04 = data->unk_04 + data->unk_08;
    func_L01_00474030_004681E8(particle->data.damage_blast.unk_00, &loc30, &loc34, pos, data->unk_04, data->unk_0C);
    if (timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
        return;
    }
    h = (f32)particle->timer;
    if (h < 7.5f) {
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, h * 0.08f / 7.5f);
    }
    r = ball_damage_us(pos, 0x10, (void *)data->attacker, 0, 0.15f);
    *(vu0_q *)d1 = *(vu0_q *)&*pos;
    blast_damage_apply(data->attacker, d1, ball_touched_mobys_us, r, 0, 0x01010001, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_004681E8 */
