#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003B7490 */
extern void vec_random_direction_length(f32 *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
__asm__(".extern D_L03_001DEACC, 4");
__asm__(".extern D_L03_001DEAD0, 4");
__asm__(".extern D_L03_001DEAD4, 4");
__asm__(".extern D_L03_001DEAD8, 4");
extern f32 ring_shot_particle_speed_min_us;
extern f32 ring_shot_particle_speed_max_us;
extern u8 ring_shot_particle_texture_us;
extern f32 ring_shot_particle_size_us;


/* Updates one trail particle tied to a moby: on its first frame copies the moby's position and
 * picks a random drift vector, then fades its alpha with age and keeps it offset from the moby by
 * the scaled drift. */
void ring_shot_particle_update_us(struct RingShotParticleRecord *e, RingShotParticleSourceUs *s) {
    struct Moby *m;
    vu0_v4 d;
    s32 i;
    f32 f;
    f32 c;
    s32 w;
    if (s == 0) {
        return;
    }
    m = s->moby;
    w = s->unk_04;
    if (m == 0 || w == 0) {
        return;
    }
    if ((u8)(m->state + 2) < 2) {
        e->unk_0A = 0;
        return;
    }
    if (s->unk_0A & 1) {
        e->unk_02 = ring_shot_particle_texture_us;
        *(vu0_q *)&e->unk_10 = *(vu0_q *)&m->position;
        vec_random_direction_length(&d.x, ring_shot_particle_speed_min_us * 0.016666668f, ring_shot_particle_speed_max_us * 0.016666668f);
        c = ring_shot_particle_size_us * 210000.0f;
        s->unk_10[0] = d.x;
        s->unk_10[1] = d.y;
        s->unk_10[2] = d.z;
        e->unk_04 = 0x88202080;
        e->unk_0C = c;
    }
    e->unk_04 = (e->unk_04 & 0xFFFFFF) | ((s32)((f32)e->unk_0A * 128.0f / (f32)s->unk_08) << 24);
    for (i = 0; i < 3; i++) {
        (&d.x)[i] = s->unk_10[i];
    }
    f = (f32)(s->unk_08 - e->unk_0A);
    if (f < 1.0f) {
        f = 1.0f;
    }
    vec_scale_us(&d, &d, f);
    vec_add_ab(&e->unk_10, &m->position, &d);
}
/* localdecomp:end func_L03_003B7490 */
