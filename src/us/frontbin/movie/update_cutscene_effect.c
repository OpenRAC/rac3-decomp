#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `update_cutscene_effect`: (frontbin): 150 -> 180; 1800 -> 2160. */
#include "common.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"


#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *cutscene_effect_local_points_ptr_us;
/* localdecomp:start func_U_003A2C18 */
#include "vu0.h"

extern CutscenePlayback D_U_00225780_003A8040;
extern vu0_v4 camera_eye_position_us;
__asm__(".extern D_U_001D7080, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 180 to 2160): places its four points on the
   ship actor, each moved 0.02 units toward the camera, and attaches it to actor 3. After the last
   frame the effect is removed. */
void update_cutscene_effect_us(void) {
    s32 lo = -1;
    s32 hi = 9999;
    s32 k = 0;
    CutsceneEffectActor *ent;
    CutsceneEffectActor *e;
    s32 i;
    s32 j;
    vu0_v4 d;

    if (D_U_00225780_003A8040.slot == 0) {
        lo = 180;
        hi = 2160;
        k = 3;
    }
    if (D_U_00225780_003A8040.frame > hi) {
        D_U_00225780_003A8040.screen = 0;
    }
    if (D_U_00225780_003A8040.frame < lo || D_U_00225780_003A8040.frame > hi) {
        return;
    }
    ent = 0;
    for (i = 0; i < D_U_00225780_003A8040.actor_count; i++) {
        e = D_U_00225780_003A8040.actors[i];
        if (e->unk_AA == 0xD54) {
            ent = e;
            break;
        }
    }
    if (ent != 0) {
        for (j = 0; j < 4; j++) {
            vec_rotate_by_matrix(&D_U_00225780_003A8040.screen->corners[j], &((vu0_v4 *)cutscene_effect_local_points_ptr_us)[j], ent->unk_C0);
            vec_add_ba(&D_U_00225780_003A8040.screen->corners[j], &D_U_00225780_003A8040.screen->corners[j], &ent->unk_10);
            vec_sub_ab(&d, &camera_eye_position_us, &D_U_00225780_003A8040.screen->corners[j]);
            vec_set_length(&d, &d, 0.02f);
            vec_add_ba(&D_U_00225780_003A8040.screen->corners[j], &D_U_00225780_003A8040.screen->corners[j], &d);
        }
    }
    D_U_00225780_003A8040.screen->mobys[0] = D_U_00225780_003A8040.actors[k];
}
/* localdecomp:end func_U_003A2C18 */
