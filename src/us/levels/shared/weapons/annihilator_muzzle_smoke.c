#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
/* localdecomp:start func_L01_0036CEF8 */
#include "vu0.h"
extern void fast_subtract_rotations_cf(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern struct AnnihilatorMuzzleSmokeRecord *particle_spawn_smoke_us(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/*
 * While the byte of the gun is non-zero, counts it down and puffs smoke at the muzzle: four small
 * tinted puffs and three white ones of shrinking size.
 */
void annihilator_muzzle_smoke_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 vel;
    s32 i;
    s32 j;
    s32 k;
    s32 life;
    f32 size;

    if (self->class_byte == 0) {
        return;
    }
    fast_subtract_rotations_cf(&self->class_byte);
    vec_scale_us(&pos, &self->matrix[1], 0.1f);
    vec_add_ba(&pos, &pos, &self->position);
    vec_scale_us(&off, self->matrix, 0.275f);
    vec_add_ab(&pos, &pos, &off);
    vec_scale_us(&vel, &self->matrix[1], 0.100000009f);
    for (i = 0; i < 4; i++) {
        struct AnnihilatorMuzzleSmokeRecord *p;
        k = rand_below_us(0x10);
        if (rand_below_us(2) != 0) {
            k = -k;
        }
        p = particle_spawn_smoke_us(&pos, 0.04f, 1.0f, 0.9f, k, &vel, 84000.0f, 0x7F204080, 0);
        if (p != 0) {
            struct AnnihilatorMuzzleSmokeSmokeData *t = (u8 *)p + 0x20;
            p->life = 8;
            p->unk_09 = ((self->draw_dist >> 5) << 4) + 4;
            t->unk_04 = 2;
            t->unk_0A = 0x7F;
            t->life = p->life;
        }
    }
    k = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        struct AnnihilatorMuzzleSmokeRecord *p;
        p = particle_spawn_smoke_us(&pos, 0.02f, 1.0f, 1.0f, k, &vel, size, 0x7FFFFFFF, 0);
        if (p != 0) {
            struct AnnihilatorMuzzleSmokeSmokeData *t = (u8 *)p + 0x20;
            p->unk_09 = ((self->draw_dist >> 5) << 4) + 4;
            p->life = life;
            p->unk_08 = rand_below_us(0xFF);
            t->unk_04 = 2;
            t->unk_0A = 0x7F;
            t->life = p->life;
        }
        k = -k;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L01_0036CEF8 */
