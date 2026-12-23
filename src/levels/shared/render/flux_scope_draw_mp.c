#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0054FAB8 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

extern s32 split_screen_view_index;
extern void moby_point_position(void *, s32, Vec4 *);
extern void scope_overlay_draw_mp(Vec4 *, s32, f32, f32, f32, f32);

/* Draws the Flux Rifle's scope overlay (class 0x1096) for the view of the hero that holds it. */
void flux_scope_draw_mp(u8 *rifle) {
    Vec4 scope_pos;
    u8 *pvars;

    if (rifle != 0 && *(s16 *)(rifle + 170) == 4246 && rifle[32] != 254 && rifle[32] != 253) {
        pvars = *(u8 **)(rifle + 104);
        if (pvars != 0 && (*(u8 **)(pvars + 60))[9417] == split_screen_view_index) {
            moby_point_position(rifle, 0, &scope_pos);
            scope_overlay_draw_mp(&scope_pos, 120, 1.0f, 0.0f, 0.0f, 0.9f);
        }
    }
}
/* localdecomp:end func_L39_0054FAB8 */
