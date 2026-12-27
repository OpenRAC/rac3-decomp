#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of `update_cutscene_effect`: (boot_elf): 150 -> 180; 1800 -> 2160. */
#include "common.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"


#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *D_U_001D7080;
/* localdecomp:start func_U_003A82F8 */
#include "vu0.h"
__asm__(".extern D_U_001D7080, 4");
extern CutscenePlayback D_U_00225780_003A8440;
extern vu0_v4 D_U_00222480_003A8440[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 180 to 2160): places its four points on the
   ship actor, each moved 0.02 units toward the camera, and attaches it to actor 3. After the last
   frame the effect is removed. */
void update_cutscene_effect(void) {
    struct Moby *m;
    vu0_v4 local;
    s32 lo = -1, hi = 9999, index = 0;
    s32 i;
    s32 j;

    if (D_U_00225780_003A8440.slot == 0) {
        lo = 180;
        hi = 2160;
        index = 3;
    }
    if (D_U_00225780_003A8440.frame > hi) {
        D_U_00225780_003A8440.screen = 0;
    }
    if (D_U_00225780_003A8440.frame >= lo && D_U_00225780_003A8440.frame <= hi) {
        for (m = 0, i = 0; i < D_U_00225780_003A8440.actor_count; i++) {
            struct Moby *o = D_U_00225780_003A8440.actors[i];
            if (o->oclass == 0xD54) {
                m = o;
                break;
            }
        }
        if (m) {
            for (j = 0; j < 4; j++) {
                vec_rotate_by_matrix(D_U_00225780_003A8440.screen->corners + j, (vu0_v4 *)D_U_001D7080 + j, m->matrix);
                vec_add_ba(D_U_00225780_003A8440.screen->corners + j, D_U_00225780_003A8440.screen->corners + j, &m->position);
                vec_sub_ab(&local, D_U_00222480_003A8440, D_U_00225780_003A8440.screen->corners + j);
                vec_set_length(&local, &local, 0.02f);
                vec_add_ba(D_U_00225780_003A8440.screen->corners + j, D_U_00225780_003A8440.screen->corners + j, &local);
            }
        }
        D_U_00225780_003A8440.screen->mobys[0] = D_U_00225780_003A8440.actors[index];
    }
}
/* localdecomp:end func_U_003A82F8 */
