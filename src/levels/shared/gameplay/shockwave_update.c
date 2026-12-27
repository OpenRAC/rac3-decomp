#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/shockwave_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

typedef struct BaseStructureGuber BaseStructureGuber;

extern void moby_remove(struct Moby *m);
extern void moby_set_state(struct Moby *m, s32 a1, s32 a2);

/* localdecomp:start func_L40_00431F78 */
extern f32 approach_float(f32 *, f32, f32);
extern void lightning_arc_draw(void);
extern void draw_callback2_add(void *, void *);
extern void moby_empty_update_17(struct Moby *m);
extern s32 explosion_spawn(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32);
__asm__(".extern D_L40_00247A2C, 4");
__asm__(".extern D_L40_00247A30, 4");
__asm__(".extern D_L40_00247A34, 4");
__asm__(".extern D_L40_00247A38, 4");
__asm__(".extern D_L40_00247A3C, 4");
__asm__(".extern D_L40_00247A40, 4");
__asm__(".extern D_L40_00247A44, 2");
__asm__(".extern D_L40_00247A4C, 2");
__asm__(".extern D_L40_00247A50, 2");
__asm__(".extern D_L40_00247A54, 2");
extern f32 shockwave_fade_speed;
extern f32 D_L40_00247A30;
extern s32 D_L40_00247A34;
extern s32 D_L40_00247A38;
extern s32 D_L40_00247A3C;
extern s32 D_L40_00247A40;
extern s16 D_L40_00247A44;
extern s16 D_L40_00247A4C;
extern s16 D_L40_00247A50;
extern s16 D_L40_00247A54;

/*
 * Update of a shockwave effect moby: state 1 grows the wave (pVar +0x4C up to 1) and draws it
 * (`lightning_arc_draw`); at 1 it spawns an explosion at pVar +0x20 and goes to state 2, which
 * fades it and then removes the moby.
 * @param m the effect moby.
 */
void shockwave_update(struct Moby *moby) {
    struct ShockwaveVars *pvar = moby->pvar;

    u8 state = moby->state;

    switch (state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        draw_callback2_add(lightning_arc_draw, moby);
        approach_float(&pvar->unk_4C, 1.0f, pvar->max_step);
        if (pvar->unk_4C >= 1.0f) {
            moby_set_state(moby, 2, -1);
            explosion_spawn(pvar->pos, D_L40_00247A30, 0, D_L40_00247A34, D_L40_00247A38, D_L40_00247A3C, D_L40_00247A40,
                              D_L40_00247A44, 2, 0.0f, 0.0f, 2.0f,
                              0, D_L40_00247A4C, D_L40_00247A50, D_L40_00247A54, state, 0, 0,
                              pvar->platform, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        break;
    case 2:
        if (pvar->unk_58 < 1.0f) {
            moby_empty_update_17(moby);
            approach_float(&pvar->unk_58, 1.0f, shockwave_fade_speed * 0.0200000014f);
        } else {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L40_00431F78 */
