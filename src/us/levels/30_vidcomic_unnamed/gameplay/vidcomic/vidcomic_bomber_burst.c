#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/vidcomic_unnamed_records.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00341D40 */
extern f32 D_001DCE84_sda;
__asm__(".extern D_001DCE84_sda, 4");
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, s32, void *, f32, f32, f32, f32, u32, s32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} VidcomicBomberBurstData;


/* Spawns a ring of 48 smoke puffs spreading outward from the moby, each with random spin and size,
 * and occasionally a particle_spawn_glare flash with random velocity. */
void vidcomic_bomber_burst_us(struct Moby *obj) {
    vu0_v4 dir = {0.0f, 0.0f, 0.0f, 1.0f};
    vu0_v4 vel = {0.0f, 0.0f, 0.0f, 1.0f};
    vu0_v4 pos;
    s32 i;
    s32 spin;
    u8 *p;
    struct VidcomicBomberBurstParticleData *q;
    f32 ang;

    for (i = 0; i < 0x30; i++) {
        ang = (f32)i / 48.0f * 6.2831855f;
        dir.x = D_001DCE84_sda * 0.016666668f * fast_sin_us(ang);
        dir.y = D_001DCE84_sda * 0.016666668f * fast_cos_us(ang);
        spin = rand_int_us(0, 2) - 1;
        p = particle_spawn_smoke_us(&obj->position, spin, &dir, 0.1f, 1.0f, 1.0f, rand_range_us(0.25f, 1.0f) * 210000.0f, 0x207F7F7F, 0);
        if (p != 0) {
            ((VidcomicBomberBurstData *)p)->unk_0A = 0x3C;
            q = p + 0x20;
            q->unk_04 = 2;
            q->unk_0A = 0x20;
            q->unk_0B = p[0xA];
        }
        if (rand_below_us(9) == 0) {
            pos = obj->position;
            vel.x = dir.x * rand_range_us(1.0f, 3.0f);
            vel.y = dir.y * rand_range_us(1.0f, 3.0f);
            vel.z = rand_range_us(1.0f, 4.0f) * 0.016666668f;
            pos.x = pos.x + rand_range_signed_us(0.0f, 0.4f);
            pos.y = pos.y + rand_range_signed_us(0.0f, 0.4f);
            particle_spawn_glare_us(&pos, &vel, rand_int_us(0x14, 0x1E), 0.0f);
        }
    }
}
/* localdecomp:end func_L30_00341D40 */
