#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L39_0054FAB8 */

extern s32 split_screen_view_index;
extern void moby_point_position(void *, s32, Vec4 *);
extern void scope_overlay_draw_mp(Vec4 *, s32, f32, f32, f32, f32);

/* Draws the Flux Rifle's scope overlay (class 0x1096) for the view of the hero that holds it. */
void flux_scope_draw_mp(struct Moby *rifle) {
    Vec4 scope_pos;
    struct VarsRecord *pvars;

    if (rifle != 0 && rifle->oclass == 4246 && rifle->state != 254 && rifle->state != 253) {
        pvars = rifle->pvar;
        if (pvars != 0 && (*(u8 **)&pvars->unk_3C)[9417] == split_screen_view_index) {
            moby_point_position(rifle, 0, &scope_pos);
            scope_overlay_draw_mp(&scope_pos, 120, 1.0f, 0.0f, 0.0f, 0.9f);
        }
    }
}
/* localdecomp:end func_L39_0054FAB8 */
