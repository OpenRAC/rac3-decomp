#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_003B6A10 */
#include "vu0.h"


extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Spawns a class 0x1C9E moby at the given place and stores its parameters in the vars; with a
 * direction argument it normalises it with vec_set_length and sets mode 1, otherwise it zeroes it
 * and stores two shorts; sets state 0 and returns it. */
struct Moby *mine_blast_spawn_us(vu0_v4 *pos, s32 a1, u8 a2, u8 a3, s16 a4, s16 a5, void *a6,
                              f32 f0, f32 f1, f32 f2, f32 f3) {
    struct Moby *o;
    MineBlastVars *p;
    s32 w = 105;

    o = (struct Moby *)moby_spawn_us(0x1C9E, 0xC0);
    if (o == 0) {
        return 0;
    }
    o->update_dist = 0xFF;
    o->draw_dist = 0xFF;
    o->state = 0;
    p = *(MineBlastVars **)&o->pvar;
    o->position = *pos;
    p->unk_A0 = f0;
    p->unk_A4 = f1;
    p->unk_B4 = a1;
    p->unk_B8 = f2;
    p->unk_BC = a2;
    p->unk_BD = a3;
    p->unk_A8 = f3;
    if (a6 != 0) {
        vec_set_length_us(p, a6, 1.0f);
        p->unk_BE = 1;
        p->life = w;
        p->unk_AC = 0x64;
        p->unk_BD = 0;
    } else {
        p->unk_BE = 0;
        qzero(p);
        p->unk_AC = a4;
        p->life = a5;
    }
    moby_set_state(o, 0, -1);
    return o;
}
/* localdecomp:end func_L32_003B6A10 */
