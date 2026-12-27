#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/path_table_init.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_0048FDE8 */
typedef union {
    vu0_q q;
    f32 f[4];
} NavPathPoint;

typedef struct {
    vu0_q pos;
    NavPathPoint *pts;
    s32 n;
    f32 unk_18;
    f32 unk_1C;
} NavPath;



extern s32 nav_path_count;
extern s32 nav_zone_count;
extern s32 nav_node_count_0048FDE8;
__asm__(".extern D_L40_00248628_0048FDE8, 4");
extern s32 nav_path_count_0048FDE8;
__asm__(".extern D_L40_00248620_0048FDE8, 4");
extern u8 nav_path_full_message[];
extern NavPath nav_path_table[];
extern struct NavZoneTable nav_zone_table[];
extern struct NavLinkTable nav_link_table[];
extern void options_menu_open_stub_0048FDE8(u8 *);
extern void points_bounding_sphere(u8 *a0, s32 a1, u8 *a2, f32 *a3, f32 *a4);

/*
 * Sets up the level's path table `nav_path_table`: for each of the path_count paths stores the
 * point list and its length, sets every point's w to 5.0, and computes the path's highest and
 * lowest z (`points_bounding_sphere`). Numbers the marker and node tables and clears the counters.
 * @param point_lists the paths' point arrays
 * @param point_counts their lengths
 * @param path_count how many paths.
 */
void path_table_init(NavPathPoint **point_lists, s32 *point_counts, s32 path_count) {
    s32 i;
    s32 j;
    s32 k;
    f32 *z_max;
    f32 *z_min;

    nav_path_count = 0;
    nav_zone_count = 0;
    nav_node_count_0048FDE8 = 0;
    if (path_count >= 64) {
        options_menu_open_stub_0048FDE8(nav_path_full_message);
    }
    for (i = 0; i < path_count; i++) {
        nav_path_table[i].pts = point_lists[i];
        nav_path_table[i].n = point_counts[i];
        for (j = 0; j < nav_path_table[i].n; j++) {
            nav_path_table[i].pts[j].f[3] = 5.0f;
        }
        z_max = &nav_path_table[i].unk_18;
        z_min = &nav_path_table[i].unk_1C;
        points_bounding_sphere((u8 *)point_lists[i], point_counts[i], (u8 *)&nav_path_table[i], z_max, z_min);
        nav_path_count_0048FDE8 = nav_path_count + 1;
    }
    for (k = 127; k >= 0; k--) {
        nav_zone_table[k].unk_1C = k;
    }
    for (k = 63; k >= 0; k--) {
        nav_link_table[k].unk_30 = k;
    }
}
/* localdecomp:end func_L40_0048FDE8 */

/* localdecomp:start func_L40_0048FF90 */


extern int nav_node_count;
extern char nav_node_full_message[];
extern struct NavNodeTable nav_node_table[];
extern void options_menu_open_stub_0048FF90(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ float unk_08;
} PathTableInitMarker;


/*
 * Adds a marker to the table `nav_node_table` (256 entries): the position, a tag, and a z range of
 * z_below under and z_above over it, with its eight link slots cleared to -1.
 * @param pos the marker position
 * @param marker_tag a tag word
 * @return the marker's index.
 */
int path_marker_add(vu0_q *pos, int marker_tag, float z_below, float z_above) {
    struct NavNodeTable *marker;
    int i;

    if (nav_node_count >= 0x100) {
        options_menu_open_stub_0048FF90(nav_node_full_message);
    }
    marker = &nav_node_table[nav_node_count];
    marker->pos = *pos;
    marker->marker_tag = marker_tag;
    marker->unk_10 = -1.0f;
    marker->unk_14 = ((PathTableInitMarker *)marker)->unk_08 - z_below;
    marker->unk_18 = ((PathTableInitMarker *)marker)->unk_08 + z_above;
    for (i = 0; i < 8; i++) {
        marker->unk_20[i] = -1;
        marker->unk_50[i] = 0;
    }
    return nav_node_count++;
}
/* localdecomp:end func_L40_0048FF90 */
