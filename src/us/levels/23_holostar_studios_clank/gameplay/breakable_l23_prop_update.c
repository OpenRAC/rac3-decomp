#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L23_003B7AB0 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern u16 **D_L23_001D6764_003B7AB0;
__asm__(".extern D_L23_001D6764_003B7AB0, 16");
extern struct SceneryMatrices *scenery_matrices_holostar;
__asm__(".extern D_L23_001E009C, 16");
extern u8 *D_L23_001E0094_3B9940;
__asm__(".extern D_L23_001E0094_3B9940, 4");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");
extern s16 scenery_class_ids_holostar[];
extern s32 frame_counter_holostar;
extern s32 breakable_prop_debris_colour_us;
__asm__(".extern D_L23_001DE570, 4");
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void breakable_prop_draw_glow();
extern void moby_class_bangles(void *, u16 *, s32 *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct Moby *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void drop_piece_update(void);
extern void moby_set_colour_packed(void *, s32);
extern void moby_remove_us(void *);

/* Steps a breakable moby: in state 1 watches for a hit and switches to state 2 while keeping its
 * linked table entry flagged; in state 2 spawns drop objects flying away from the hero, flags the
 * entry and removes the moby. */
void breakable_l23_prop_update_us(struct Moby *self)
{
    BreakablePropVars *v = self->pvar;
    struct MobyHit *t;
    f32 ang;
    vu0_v4 d;
    u16 id;
    s32 count;
    struct Moby *s;

    if (self->state == 1) {
        u16 *p;
        struct SceneryMatrices *m;
        u8 *e;

        t = damage_queue_get(self, -1, 0);
        if (t != 0 && t->damage > 9.0f) {
            moby_set_state(self, 2, -1);
        }
        p = D_L23_001D6764_003B7AB0[v->tie_group];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764_003B7AB0[v->tie_group])) {
            m = scenery_matrices_holostar + (*p & 0x7FFF);
            if (m == 0)
                break;
            e = D_L23_001E0094_3B9940 + ((*p & 0x7FFF) << 5);
            if (scenery_class_ids_holostar[e[0x1D]] == 0x1D51) {
                if (fabs_asm(((vu0_v4 *)&m->pos)->z - ((vu0_v4 *)&self->position)->z) > 0.01f) {
                    moby_set_state(self, 2, -1);
                }
                if (((frame_counter_holostar >> 3) & 3) == 0) {
                    draw_callback2_add(breakable_prop_draw_glow, self);
                    e[0x1E] |= 2;
                } else {
                    e[0x1E] &= ~2;
                }
            }
            p++;
        }
    }
    if (self->state == 2) {
        u16 *p;
        u8 *e;

        moby_class_bangles(self, &id, &count);
        while (count > 0) {
            count--;
            ang = fast_atan2_us(((vu0_v4 *)&self->position)->x - hero_us.pos.x, ((vu0_v4 *)&self->position)->y - hero_us.pos.y);
            angle_add_us(ang, rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f)));
            d.x = fast_cos_us(ang) * rand_range_us(0.25f, 0.4166667f);
            d.y = fast_sin_us(ang) * rand_range_us(0.25f, 0.4166667f);
            d.z = 0.0f;
            d.w = 1.0f;
            s = debris_moby_spawn_us(self, 2, self->oclass, count, &self->position, &self->rotation, &d, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
            s->update = drop_piece_update;
            moby_set_colour_packed(s, breakable_prop_debris_colour_us);
            s->light = hero_us.body_moby->light;
        }
        p = D_L23_001D6764_003B7AB0[v->tie_group];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764_003B7AB0[v->tie_group])) {
            e = scenery_instances_holostar + ((*p & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (scenery_class_ids_holostar[e[0x1D]] == 0x1D51) {
                e[0x1E] |= 4;
                break;
            }
            p++;
        }
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L23_003B7AB0 */
