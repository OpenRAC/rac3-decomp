#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

/* localdecomp:start func_L04_003D1920 */
extern s32 frame_counter_marcadia_us;
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, f32, s32);

/* Every other frame, emits a smoke puff from a random point around the moby, rising with a small
   random velocity and a random grey tint; the source angle wanders from call to call. */
void turret_wreck_smoke_us(struct Moby *self, struct TurretWreckSmokeRecord *p) {
    vu0_v4 pos, vel, tmp;
    s32 c, color;
    f32 size;
    vu0_v4 *vp;
    if (!(frame_counter_marcadia_us & 1)) {
        p->angle = angle_add_us(p->angle, rand_range_signed_us(DEG_TO_RAD(3.0f), DEG_TO_RAD(6.0f)));
        pos = self->position;
        pos.z += 1.0f;
        pos.x += fast_cos_us(p->angle) * rand_range_signed_us(0.5f, 1.0f);
        pos.y += fast_sin_us(p->angle) * rand_range_signed_us(0.5f, 1.0f);
        if (p->unk_90) {
            vec_scale_us(&tmp, &self->matrix[0], 3.0f);
            vec_add_ab(&pos, &tmp, &pos);
        }
        vel.x = fast_cos_us(p->angle) * (rand_range_us(0.5f, 2.0f) * NTSC_FRAME_TIME);
        vel.y = fast_sin_us(p->angle) * (rand_range_us(0.5f, 2.0f) * NTSC_FRAME_TIME);
        vel.z = 0.0f;
        vel.z = rand_range_us(0.033333335f, 0.083333336f);
        c = rand_int_us(0x10, 0x20);
        color = (c << 16) | 0x80000000 | (c << 8) | c;
        vp = &vel;
        size = rand_range_us(3.0f, 5.0f) * 210000.0f;
        particle_spawn_growing_puff_us(&pos, vp, color, 0x101010, size, rand_int_us(0x50, 0x78));
    }
}
/* localdecomp:end func_L04_003D1920 */
