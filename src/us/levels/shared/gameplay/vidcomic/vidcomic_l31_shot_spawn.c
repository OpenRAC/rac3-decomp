#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L31_0039FAF0 */
extern s32 vidcomic_shot_lifetime_base_us;
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_set_state(void *, s32, s32);


/* Spawns a vid-comic shot (class 0x18C5) at a position with a velocity, an acceleration taken
   from x and z of accel, four colors, a primary flag, a damage value, a fragment speed and a
   scale. Returns the moby, or 0. */
struct Moby *vidcomic_l31_shot_spawn_us(VidcomicL31ShotSpawnSource *a0, void *a1, void *a2, f32 *a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 k,
                      f32 f12, f32 f13, f32 f14) {
    struct Moby *m = moby_spawn_us(0x18C5, 0x80);
    if (m != 0) {
        struct VidcomicShotVars *v;
        s32 n;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->state = 0;
        v = m->pvar;
        m->light = a0->light;
        *(vu0_q *)&m->position = *(vu0_q *)a2;
        *(vu0_q *)&v->vel = *(vu0_q *)a1;
        n = vidcomic_shot_lifetime_base_us;
        v->unk_20 = a3[0];
        v->unk_24 = a3[2];
        v->scale = f14;
        v->damage = f12;
        v->source = a0;
        v->fragment_speed = f13;
        v->is_primary = k;
        v->color_a0 = t0;
        v->color_a1 = t1;
        v->color_b0 = t2;
        v->color_b1 = t3;
        v->sound_slot = -1;
        v->light_handle = -1;
        v->hit_moby = 0;
        *(s32 *)&v->unk_58 = 0;
        *(s32 *)&v->unk_5C = 0;
        v->lifetime = n;
        moby_set_state(m, 0, -1);
    }
    return m;
}
/* localdecomp:end func_L31_0039FAF0 */
