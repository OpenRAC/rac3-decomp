#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/crash_site_records.h"

/*
 * NTSC-U version of `moby_spray_glares_along_up`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 0.0004 -> 0.000277778; 50 -> 60.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L17_003BCEF0 */
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);


/* Spawns n glare particles from a moby, placed ahead of it along its heading and flying with a
 * random sideways spread and upward speed. */
void glare_l17_spray_us(struct Moby *p, s32 n, f32 speed, f32 unused, f32 spread, f32 up, f32 upvar, f32 size) {
    struct MobySprayGlaresMobyBytes *m = (struct MobySprayGlaresMobyBytes *)p;
    vu0_v4 w, pos, v;
    s32 i;

    for (i = 0; i < n; i++) {
        pos = m->pos;
        v = m->up_offset;
        vec_set_length_us(&v, &v, m->unk_2C / ((MobySprayGlaresMobyBytesUnk24 *)m->unk_24)->unk_24 * speed);
        vec_add_ab(&pos, &pos, &v);
        w = m->up_offset;
        w.x += rand_range_us(-spread, spread);
        w.y += rand_range_us(-spread, spread);
        vec_scale_us(&w, &w, (up + rand_range_us(0.0f, upvar)) * 0.0166666675f);
        particle_spawn_glare_us(&pos, &w, 0x3C, size * 0.000277777785f);
    }
}
/* localdecomp:end func_L17_003BCEF0 */
