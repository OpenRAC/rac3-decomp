#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/levels_records.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_spawn_type_82_mp` in
 * src/levels/shared/particles/particle_spawn_type_82_mp.c: rand() is `random_next_us` here,
 * spawn timer 18 - rand() % 15 (PAL 15 - rand() % 12).
 */

/* localdecomp:start func_L01_0046BA78 */
extern struct ClassL01_0046ba78Record *particle_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 random_next_us();
extern u8 *D_L01_00221260[];

/* Spawns a type 0x52 particle at a with the vector b, a random tint scale and texture, a size and
 * life depending on kind (random for kinds below 5), and stores arg in it. */
struct ClassL01_0046ba78Record *particle_spawn_tinted_us(vu0_q *a, vu0_q *b, u8 kind, s32 arg) {
    struct ClassL01_0046ba78Record *p = particle_alloc(0x52);
    struct ClassL01_0046ba78Record2 *s;
    f32 r;
    if (p != 0) {
        *(vu0_q *)&p->unk_10 = *a;
        s = &p->unk_20;
        *(vu0_q *)&p->unk_20 = *b;
        p->unk_04 = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        p->unk_01 = 0;
        p->unk_09 = 0x44;
        p->unk_03 = 0x44;
        r = rand_range_us(0.0f, 1.0f);
        s->unk_10 = r;
        p->unk_08 = (s32)(r * 256.0f);
        p->unk_02 = D_L01_00221260[0][random_next_us() & 7];
        s->kind = kind;
        s->unk_14 = 0;
        s->unk_16 = 0;
        if (kind < 5) {
            p->unk_0C = rand_range_us(7000.0f, 10000.0f);
            p->unk_0A = 18 - random_next_us() % 15;
        } else {
            p->unk_0A = 18;
            p->unk_0C = 10000.0f;
        }
        s->unk_1C = arg;
    }
    return p;
}
/* localdecomp:end func_L01_0046BA78 */
