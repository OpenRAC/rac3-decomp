#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `glow_l23_shot_spawn` in
 * src/levels/23_holostar_studios_clank/gameplay/breakable_l23_prop_update.c, with a 360-frame
 * lifetime.
 */
/* localdecomp:start func_L23_003B9CE8 */

extern u8 *moby_spawn_us(s32, s32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 frame_counter_holostar;

/* Spawns a glowing shot (class 0x1C43) at `pos` with velocity `velocity`, owned by `owner` and
   lasting 360 frames. `damage_flags` and `damage` fill its damage record. Returns the moby, or 0
   if none could be spawned. */
struct Moby *glow_l23_shot_spawn_us(s32 moby, vu0_q *pos, vu0_q *arg2, f32 scale, s32 flags, f32 damage) {
    struct Moby *o;
    struct GlowShotRecord *v;

    o = (struct Moby *)moby_spawn_us(0x1C43, 0x80);
    if (o != 0) {
        o->state = 0;
        o->update_dist = 0xFF;
        o->scale = scale;
        v = *(u8 **)&o->pvar;
        *(vu0_q *)&o->position = *pos;
        *(vu0_q *)&v->unk_40 = *arg2;
        v->owner = moby;
        v->unk_04 = frame_counter_holostar + 360;
        damage_info_fill_unpushed(v->unk_10, o, flags, damage);
        v->oclass = o->oclass;
        v->unk_28 = 3;
        v->unk_29 = 3;
    }
    return o;
}
/* localdecomp:end func_L23_003B9CE8 */
