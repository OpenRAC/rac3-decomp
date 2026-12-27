#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
extern f32 fast_atan2_us(f32, f32);
extern s32 class_sound_play(s32, s32, void *, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/render_types.h"
extern struct DamageRecord *moby_damage_record_us(s32);

/* localdecomp:start func_L20_003E8B30 */


extern struct Moby *moby_spawn_us(s32, s32);
extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);

/* Spawns a shockwave ring (class 0x1D26) at `pos` for `parent`, with radius 2, and hits what is
   within 2 units at once. Returns the moby, or 0 if none was free. */
ShockwaveRingMobyUs *shockwave_ring_spawn_us(struct Moby *parent, f32 *dir, vu0_q *pos) {
    struct Moby *m = moby_spawn_us(0x1D26, 0x40);

    if (m != 0) {
        ShockwaveRingVarsUs *v;
        struct DamageRecord *r;
        f32 scale;

        m->update_dist = parent->update_dist;
        m->parent = parent;
        m->draw_dist = parent->draw_dist;
        m->in_view = 1;
        m->state = 0;
        v = m->pvar;
        m->light = parent->light;
        scale = 2.0f;
        m->scale = m->scale * 0.5f;
        *(vu0_q *)&m->position = *pos;
        v->dir = *(vu0_q *)dir;
        m->rotation.z = fast_atan2_us(dir[0], dir[1]);
        v->pos = *(vu0_q *)&m->position;
        m->state = 3;
        v->unk_18 = 0x14;
        if (m->parent != 0) {
            r = moby_damage_record_us((s32)m->parent);
            if (r != 0) {
                scale = r->damage3;
            }
        }
        class_sound_play(0x12, 0, m, 0x1AFD);
        ball_damage_pushed(m, &m->position, 2.0f, 1, scale, 1.0f, 0, 1, 0);
        v->unk_1C = 2.0f;
    }
    return m;
}
/* localdecomp:end func_L20_003E8B30 */
