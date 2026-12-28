#include "version.h"
#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B0178 */
extern struct Hero hero_us;
extern s32 sphere_hit_mobys_l07_us[];
extern s32 ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_triggered(u8 *entity, s32 enabled);

/* Per-frame step of a growing damage field: while active, damages things in range with
 * ball_damage_pushed and flags the hero when hit, advances its phase and size, and returns 1 when
 * it has finished or is inactive, else 0. */
s32 beam_shot_update_blast_us(struct Moby *self) {
    struct BeamShotVars *st;
    f32 t;
#ifdef VERSION_KR
    f32 reach;
#endif
    s32 n;
    s32 i;

    st = self->pvar;
    if (st->unk_24 != 0) {
        t = st->radius;
        if (t < 1.6f) {
#ifdef VERSION_KR
            reach = t < 1.0f ? t : 1.0f;
            reach = reach * 0.7f;
#else
            if (t < 1.0f) {
                t = t * (42.0f / 60.0f);
            } else {
                t = 0.7f;
            }
#endif
            n = ball_damage_pushed((s32)self->parent, BY_VERSION(t, t, reach), (s32)st, 1, (f32)st->damage, 1.0f, 0, 1, 0);
            for (i = 0; i < n; i++) {
                s32 e = sphere_hit_mobys_l07_us[i];
                struct Hero *hero = &hero_us;
                if (e == (s32)hero->body_moby) {
                    moby_set_triggered((u8 *)self->parent, 1);
                }
            }
        }
        st->unk_20 = st->unk_20 + 0.08f;
        if (st->unk_20 > 1.0f) {
            st->unk_20 = st->unk_20 - 1.0f;
        }
        if (BY_VERSION(!(st->radius < 1.0f), !(st->radius < 1.0f), (st->radius < 1.0f) == 0)) {
            st->radius = st->radius + 0.03f;
            if (st->radius >= 2.0f) {
                st->radius = 2.0f;
                return 1;
            }
        } else {
            st->radius = st->radius + 0.05f;
            if (st->radius >= 1.0f) {
                st->radius = 1.0f;
            }
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L07_003B0178 */
