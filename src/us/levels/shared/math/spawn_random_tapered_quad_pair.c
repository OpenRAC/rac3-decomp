#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_math_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_00523ED8 */
extern void fx_quad_init_upright(void *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 mp_rand_us();

/* Finds the first free record of ten in the moby's array and starts it: sets up two tapered quads
 * with random scale, offset, velocity and phase around the given point, copies in the two vectors,
 * and returns. */
void spawn_random_tapered_quad_pair_us(struct Moby *self, f32 *p, void *a2, void *a3) {
    s32 i, j, off;
    struct SpawnRandomTaperedRecord2 *rec;
    struct SpawnRandomTaperedRecord *sub;
    struct LavaStreamVars *obj = self->pvar;
    f32 f, g;
    f32 *vec, *vel, *pos;
    s32 *rnd;

    for (i = 0; i < 10; i++) {
        rec = (struct SpawnRandomTaperedRecord2 *)(i * 0x530 + (s32)obj->unk_60);
        if (rec->unk_514 != 0)
            continue;
        rnd = (s32 *)&rec->unk_20[1216];
        pos = (f32 *)&rec->unk_20[1248];
        vel = (f32 *)&rec->unk_20[1232];
        vec = (f32 *)rec;
        for (j = 0; j < 2; j++) {
            off = j * 0x90;
            sub = (u8 *)rec + off;
            fx_quad_init_upright((u8 *)rec + (off + 0x2A0));
            fx_quad_init_upright((u8 *)rec + (off + 0x60));
            f = rand_range_mp_us(0.3f, 0.5f);
            sub->unk_64 *= f;
            sub->unk_74 *= f;
            sub->unk_84 *= f;
            sub->unk_94 *= f;
            g = rand_range_mp_us(0.9f, 1.0f);
            sub->unk_78 *= g;
            sub->unk_98 *= g;
            sub->unk_74 *= 0.4f;
            sub->unk_94 *= 0.4f;
            vec[0x20 / 4 + j * 4] = p[0] + rand_range_mp_us(-0.1f, 0.1f);
            vec[0x24 / 4 + j * 4] = p[1] + rand_range_mp_us(-0.1f, 0.1f);
            vec[0x28 / 4 + j * 4] = p[2];
            vec[0x2C / 4 + j * 4] = 1.0f;
            vel[j] = rand_range_mp_us(-0.02f, -0.01f);
            pos[j] = rand_range_mp_us(-7.99f, 0.0f);
            rnd[j] = mp_rand_us() % 2;
        }
        rec->unk_510 = 0;
        rec->unk_514 = 1;
        rec->unk_518 = 0;
        rec->unk_51C = 0;
        *(vu0_q *)&rec->unk_10 = *(vu0_q *)a3;
        *(vu0_q *)&rec->unk_00 = *(vu0_q *)a2;
        return;
    }
}
/* localdecomp:end func_L39_00523ED8 */
