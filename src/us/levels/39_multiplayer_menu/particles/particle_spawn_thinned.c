#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C5C20 */

typedef struct {
    vu0_q v;
    s32 w16;
    s32 w20;
    s16 h24;
    s16 h26;
    f32 f28;
} Sub;

extern f32 frame_time_fraction_mp_us;
extern u8 *D_L39_00296958[];
extern s32 rand_below_mp_us(s32);
extern struct ClassL39_005c5c20Record *part_alloc_us(s32);
extern u8 mp_rand_us(void);

/* Spawns one particle slot (probably alloc_part_slot) at a0 with the given colour and life, but
 * thins them out at random once a global density value passes 0.9, 0.95 and 1.0; returns 0 when
 * none is made. */
struct ClassL39_005c5c20Record *particle_spawn_thinned_us(vu0_q *a0, vu0_q *a1, s32 a2, s32 a3, s32 t0, s32 t1, f32 f12) {
    struct ClassL39_005c5c20Record *o;
    Sub *e;
    u8 *p;

    if (t0 == 0) {
        return 0;
    }
    {
        if (0.9f < frame_time_fraction_mp_us) {
            if (rand_below_mp_us(3) == 0) {
                return 0;
            }
        }
        if (0.95f < frame_time_fraction_mp_us) {
            if (rand_below_mp_us(2) == 0) {
                return 0;
            }
        }
        if (1.0f < frame_time_fraction_mp_us) {
            /* BUG: a random number below 1 is always 0. */
            if (rand_below_mp_us(1) == 0) {
                return 0;
            }
        }
    }
    o = part_alloc_us(16);
    if (o != 0) {
        *(vu0_q *)&o->unk_10 = *a0;
        o->unk_04 = a2;
        o->unk_01 = 0;
        o->unk_0C = f12;
        o->unk_09 = 68;
        o->unk_03 = 68;
        o->unk_08 = mp_rand_us();
        p = D_L39_00296958[0] + t1;
        if (t1 == 3) {
            p = D_L39_00296958[0];
        }
        e = (Sub *)(o->unk_20);
        o->unk_02 = *p;
        o->unk_0A = t0;
        e->h24 = t0;
        e->f28 = f12;
        e->w16 = a2;
        e->w20 = a3;
        e->h26 = t1;
        e->v = *a1;
        ((vu0_v4 *) e)->w = ((vu0_v4 *) a0)->z - 0.5f;
    }
    return o;
}
/* localdecomp:end func_L39_005C5C20 */
