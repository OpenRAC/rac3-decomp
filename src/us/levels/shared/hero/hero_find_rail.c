#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


extern struct Hero hero_us;
/* localdecomp:start func_L01_004E5E40 */
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(struct Moby *, s32 *);
extern void moby_anim_layer_update(u8 *, struct HeroAnimLayersLayer *);
extern f32 moby_anim_layer_frame_number(struct HeroAnimLayersLayer *);

/* Updates an array of n animation layers: fades each layer's weight to its target with approach,
 * frees ones that reach 0, updates the rest, and stores the result of `moby_anim_layer_frame_number`. */
void hero_anim_layers_update_us(HeroAnimLayerEntry *arr, s32 n) {
    s32 i = 0;
    struct Hero *h;
    HeroAnimLayerEntry *e;
    if (n > i) {
        h = &hero_us;
        e = arr;
        do {
            struct HeroAnimLayersLayer *m = e->layer;
            if (m != 0 && m->unk_34 != 0) {
                if (approach_float_us((f32 *)m->unk_08, 0.0f, 0.1f) == 0.0f) {
                    moby_anim_layer_free(h->body_moby, (s32 *)e);
                }
            }
            if (e->layer != 0) {
                if (m->unk_34 == 0) {
                    approach_float_us((f32 *)m->unk_08, e->target, 0.25f);
                }
                moby_anim_layer_update((u8 *)h->body_moby, m);
                e->out = moby_anim_layer_frame_number(m);
                if (e->keep == 0 && (m->unk_05 & 2)) {
                    m->unk_34 = 1;
                    m->unk_28 = 0;
                }
            }
            i++;
            e++;
        } while (i < n);
    }
}
/* localdecomp:end func_L01_004E5E40 */
