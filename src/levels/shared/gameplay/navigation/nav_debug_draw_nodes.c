#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* declared by functions of L40_00490F48.c, which this file was cut from */
extern void nav_debug_draw_nodes(void);
extern void nav_debug_draw_links(void);

/* localdecomp:start func_L40_00491270 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00491270;

typedef struct {
    V4_00491270 pos;
    u8 pad10[0x10];
    s16 h20[8];
    u8 pad30[0x30];
} NavDebugNode;

extern s32 nav_node_count;
extern NavDebugNode nav_node_table[];
extern void debug_marker_draw(V4_00491270 *, u32, f32);
extern void debug_line_draw(V4_00491270 *, V4_00491270 *, u32, f32);

/* nav_debug_draw_nodes: Debug draw: a green marker on each navigation node and a line to each of its higher-numbered neighbours. */
void nav_debug_draw_nodes(void) {
    V4_00491270 from;
    V4_00491270 to;
    s32 i;
    s32 j;

    for (i = 0; i < nav_node_count; i++) {
        from = nav_node_table[i].pos;
        from.z += 0.05f;
        debug_marker_draw(&from, 0x6000FF00, 0.4f);
        for (j = 0; j < 8; j++) {
            if (nav_node_table[i].h20[j] >= i) {
                to = nav_node_table[nav_node_table[i].h20[j]].pos;
                to.z += 0.05f;
                debug_line_draw(&from, &to, 0x60008000, 0.2f);
            }
        }
    }
}
/* localdecomp:end func_L40_00491270 */

/* localdecomp:start func_L40_004913B8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004913B8;
typedef struct { V_004913B8 a; V_004913B8 b; u8 pad[0x20]; } NavDebugLink;
extern NavDebugLink nav_link_table[];
extern s32 nav_link_count;

/* nav_debug_draw_links: Debug draw: a red line quad for each of the explicit links (`nav_link_table`). */
void nav_debug_draw_links(void) {
    s32 i;

    for (i = 0; i < nav_link_count; i++) {
        V_004913B8 a = nav_link_table[i].a;
        V_004913B8 b = nav_link_table[i].b;
        a.z += 0.05f;
        b.z += 0.05f;
        debug_line_draw((V4_00491270 *)&a, (V4_00491270 *)&b, 0x600000FF, 0.4f);
    }
}
/* localdecomp:end func_L40_004913B8 */
