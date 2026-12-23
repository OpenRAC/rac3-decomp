#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_004910D0 */
extern s32 nav_debug_draw_paths_enabled;
__asm__(".extern D_L40_00243380, 4");
extern s32 nav_debug_draw_nodes_enabled;
__asm__(".extern D_L40_00243384, 4");
extern s32 nav_debug_draw_links_enabled;
__asm__(".extern D_L40_00243388, 4");
extern void annihilator_v5_update(void *, s32);
extern void nav_debug_draw_paths(void);
extern void nav_debug_draw_nodes(void);
extern void nav_debug_draw_links(void);

/* nav_debug_draw_update: Runs the debug draw hooks of the navigation network that are switched on (`nav_debug_draw_paths_enabled` paths, `nav_debug_draw_nodes_enabled` nodes, `nav_debug_draw_links_enabled` links). */
void nav_debug_draw_update(void) {
    if (nav_debug_draw_paths_enabled != 0) {
        annihilator_v5_update(nav_debug_draw_paths, 0);
    }
    if (nav_debug_draw_nodes_enabled != 0) {
        annihilator_v5_update(nav_debug_draw_nodes, 0);
    }
    if (nav_debug_draw_links_enabled != 0) {
        annihilator_v5_update(nav_debug_draw_links, 0);
    }
}
/* localdecomp:end func_L40_004910D0 */

/* localdecomp:start func_L40_00491130 */
typedef int u128_00491130 __attribute__((mode(TI)));
typedef union {
    u128_00491130 q;
    f32 f[4];
} NavDebugPoint;

typedef struct {
    u128_00491130 pos;
    NavDebugPoint *pts;
    s32 n;
    f32 x18;
    f32 x1C;
} NavDebugPath;

extern s32 nav_path_count;
extern NavDebugPath nav_path_table[];
extern void debug_line_draw(void *, void *, s32, f32);

/* nav_debug_draw_paths: Debug draw: a line quad along every path polyline of the navigation network. */
void nav_debug_draw_paths(void) {
    NavDebugPoint from;
    NavDebugPoint to;
    s32 i;
    s32 j;

    for (i = 0; i < nav_path_count; i++) {
        for (j = 0; j < nav_path_table[i].n - 1; j++) {
            from.q = nav_path_table[i].pts[j].q;
            from.f[2] += 0.05f;
            to.q = nav_path_table[i].pts[(j + 1) % nav_path_table[i].n].q;
            to.f[2] += 0.05f;
            debug_line_draw(&from, &to, 0x6000FFFF, 0.2f);
        }
    }
}
/* localdecomp:end func_L40_00491130 */
