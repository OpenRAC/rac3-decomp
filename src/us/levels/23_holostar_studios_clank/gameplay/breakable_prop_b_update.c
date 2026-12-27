#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern u16 **D_L23_001D6764_003B9678;
extern struct SceneryMatrices *scenery_matrices_holostar;
extern u8 *D_L23_001E0094_3B9940;
extern u8 *scenery_instances_holostar;
extern s16 scenery_class_ids_holostar[];
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_remove_us(void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L23_003B9678 */
/* MATCH (file flags as is: L23_003B94C8.c) */
#include "vu0.h"
#include "structs/hero.h"
__asm__(".extern D_L23_001D6764_003B9678, 16");
__asm__(".extern D_L23_001E009C, 16");
__asm__(".extern D_L23_001E0094_3B9940, 4");
__asm__(".extern D_L23_001E0094, 16");
extern PathMeasureLengthsView breakable_prop_b_spray_offsets_us[2] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE5A0, 4");
extern void breakable_prop_b_draw_glows(u8 *m);
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);

/* Updates another breakable prop, keyed on its group's class 0x1CF8 member. In state 1 it waits
   for damage above 9 or for the member's height to differ, queuing its glow draw; in state 2 it
   bursts into debris and two particle sprays, sets bit 2 of the member's flags and removes
   itself. */
void breakable_prop_b_update_us(struct Moby *self)
{
    BreakablePropVars *v = self->pvar;
    struct MobyHit *t;
    u16 *p;
    u16 *p2;
    struct SceneryMatrices *m;
    u8 *e;
    f32 ang;
    PathMeasureLengthsView d;
    PathMeasureLengthsView r;
    PathMeasureLengthsView o;
    s32 i;

    if (self->state == 1) {
        t = damage_queue_get(self, -1, 0);
        if (t != 0 && t->damage > 9.0f) {
            moby_set_state(self, 2, -1);
        }
        p = D_L23_001D6764_003B9678[v->tie_group];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764_003B9678[v->tie_group])) {
            m = scenery_matrices_holostar + (*p & 0x7FFF);
            if (m == 0)
                break;
            if (scenery_class_ids_holostar[(D_L23_001E0094_3B9940 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CF8 &&
                fabs_asm(((PathMeasureLengthsView *)&m->pos)->z - ((PathMeasureLengthsView *)&self->position)->z) > 0.01f) {
                moby_set_state(self, 2, -1);
            }
            p++;
        }
        draw_callback2_add(breakable_prop_b_draw_glows, self);
    }
    if (self->state == 2) {
        ang = fast_atan2_us(((PathMeasureLengthsView *)&self->position)->x - hero_us.pos.x, ((PathMeasureLengthsView *)&self->position)->y - hero_us.pos.y);
        d.x = fast_cos_us(ang) * 0.25f;
        d.y = fast_sin_us(ang) * 0.25f;
        d.z = 0.0f;
        d.w = 1.0f;
        crate_debris_spawn_us(self, 0xFF, &d, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        p2 = D_L23_001D6764_003B9678[v->tie_group];
        while (p2 != 0 && ((s16)p2[-1] >= 0 || p2 == D_L23_001D6764_003B9678[v->tie_group])) {
            e = scenery_instances_holostar + ((*p2 & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (scenery_class_ids_holostar[e[0x1D]] == 0x1CF8) {
                e[0x1E] |= 4;
                break;
            }
            p2++;
        }
        for (i = 0; i < 2; i++) {
            qzero(&r);
            vec_rotate_by_matrix_us(&o, &breakable_prop_b_spray_offsets_us[i], self->matrix);
            vec_scale_us(&o, &o, v->pos_z);
            moby_particle_spray_us(self, &o, 5.0f, &r, 0x28, 0, 0, 0.3333333432674408f, 2.0f, 10.0f, 1.0f);
        }
        moby_play_sound_us(0, 0, self);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L23_003B9678 */
