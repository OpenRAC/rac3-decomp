#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `lobbed_shell_spawn` in
 * src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c. Constants changed from PAL to
 * NTSC-U: 0.0004 -> 0.000277778.
 */
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 fast_atan2_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 lobbed_shell_spawn_us(void *, void *, void *, f32, f32, f32, s32, s32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern void moby_play_sound_us(s32, s32, void *);
#include "vu0.h"
extern f32 vec_length_xy_us(void *);

/* localdecomp:start func_L24_003504C0 */

/* Returns the moby, or 0. */
s32 lobbed_shell_spawn_us(void *a0, void *a1, void *a2, f32 f12, f32 f13, f32 f14, s32 a3, s32 a4, f32 f15) {
    struct Moby *o = moby_spawn_us(0x15E2, 0x80);
    struct LobbedShellL24Vars *s;
    f32 *v = a2;

    if (o != 0) {
        o->update_dist = 0xFF;
        o->draw_dist = 0xFF;
        o->in_view = 1;
        o->state = 0;
        s = o->pvar;
        *(vu0_q *)&s->unk_00 = *(vu0_q *)a2;
        *(vu0_q *)&o->position = *(vu0_q *)a0;
        o->rotation.z = fast_atan2_us(v[0], v[1]);
        o->rotation.y = -fast_atan2_us(vec_length_xy_us(v), v[2]);
        *(s32 *)&o->rotation.x = 0;
        s->owner = a1;
        s->damage = f13;
        s->damage_b18 = a3;
        s->damage_b19 = a4;
        s->push = f14;
        s->unk_18 = f12 * 0.000277777785f;
        o->scale = o->pclass->scale * f15;
        s->scale = f15;
        o->state = 0;
        moby_play_sound_us(0, 0, o);
        moby_update_bounds_us(o);
    }
    return (s32)o;
}
/* localdecomp:end func_L24_003504C0 */
