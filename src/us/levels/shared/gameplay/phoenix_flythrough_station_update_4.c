#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L03_003C70C8 */
#include "vu0.h"

extern s32 timer_tick_us(void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 phoenix_announcer_line_slots[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEF0, 4");
extern f32 D_L03_001DEF00[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEF00, 4");
extern u8 D_L03_001D66B0[] __attribute__((section(".sdata")));


/* Drives two glints that each travel along the line between two fixed points, the second offset
   in y, restarting at random intervals with a random speed. */
void phoenix_station_glints_update_us(struct Moby *o) {
    PhoenixGlintVars *m = o->pvar;
    s32 i;
    f32 t;
    f32 s;
    vu0_v4 v;

    for (i = 0; i < 2; i++) {
        if (timer_tick_us(&m->tm[i])) {
            m->tm[i] = rand_int_us(0xC8, 0x190);
            m->pos[i] = 0.0f;
            m->vel[i] = rand_range_us(0.0166666675f, 0.0500000045f);
        }
        t = m->pos[i] += m->vel[i];
        if (t > 0.0f && t <= 1.0f) {
            vec3_lerp_us(&v, phoenix_announcer_line_slots, D_L03_001DEF00, t);
            v.y += (f32)i * 0.3f;
            s = rand_range_us(0.3f, 0.7f);
            particle_spawn_drift(&v, D_L03_001D66B0, 0x4010A090, s, 3, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L03_003C70C8 */
