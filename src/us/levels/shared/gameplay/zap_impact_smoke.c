#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BC008 */
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct ZapImpactSmokeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern vu0_v4 hero_gravity_down_us;
extern vu0_v4 D_L05_001E2700_003BC008;

/* Spawns 20 smoke particles scattered around the point pos. */
void zap_impact_smoke_us(vu0_v4 *pos) {
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 c;
    struct ZapImpactSmokeParticle *r;
    struct ZapImpactSmokeParticleData *t;
    s32 i;
    s32 k;
    f32 sz;

    vec_sub_ab(&d, &D_L05_001E2700_003BC008, pos);
    for (i = 0; i < 20; i++) {
        vec_scale_us(&a, &hero_gravity_down_us, -(rand_range_us(0.2f, 3.0f) * 0.0166666675f));
        k = (s32)rand_range_signed_us(1.0f, 2.0f);
        sz = rand_range_us(0.3f, 0.75f) * 210000.0f;
        c.x = pos->x + rand_range_signed_us(0.0f, 0.2f);
        c.y = pos->y + rand_range_signed_us(0.0f, 0.2f);
        c.z = pos->z + rand_range_signed_us(0.0f, 0.2f);
        r = particle_spawn_smoke_us(&c, 0.0f, 1.0f, 1.01f, sz, k, &a, 0x7F202020, 0);
        if (r != 0) {
            r->unk_0A = 0x5a;
            t = (u8 *)r + 0x20;
            r->unk_03 = 0x44;
            r->unk_09 = 0x44;
            t->unk_1C = 5.0f;
            t->unk_04 = 3;
            t->unk_0A = 0x30;
            t->unk_0B = r->unk_0A;
        }
    }
}
/* localdecomp:end func_L05_003BC008 */
