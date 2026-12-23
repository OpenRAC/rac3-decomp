#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/path_table_init.h"

/* localdecomp:start func_L40_0048FDE8 */
typedef int u128_0048FDE8 __attribute__((mode(TI)));
typedef union {
    u128_0048FDE8 q;
    f32 f[4];
} NavPathPoint;

typedef struct {
    u128_0048FDE8 pos;
    NavPathPoint *pts;
    s32 n;
    f32 x18;
    f32 x1C;
} NavPath;

typedef struct {
    u128_0048FDE8 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
} NavZoneSlot;

typedef struct {
    u128_0048FDE8 a;
    u128_0048FDE8 b;
    u8 pad20[0x10];
    s32 x30;
    u8 pad34[0xC];
} NavLink;

extern s32 nav_path_count;
extern s32 nav_zone_count;
extern s32 nav_node_count_0048FDE8;
__asm__(".extern D_L40_00248628_0048FDE8, 4");
extern s32 nav_path_count_0048FDE8;
__asm__(".extern D_L40_00248620_0048FDE8, 4");
extern u8 nav_path_full_message[];
extern NavPath nav_path_table[];
extern NavZoneSlot nav_zone_table[];
extern NavLink nav_link_table[];
extern void options_menu_open_stub_0048FDE8(u8 *);
extern void points_bounding_sphere(u8 *a0, s32 a1, u8 *a2, f32 *a3, f32 *a4);

/* path_table_init: sets up the level's path table `nav_path_table`: for each of the path_count paths stores the point list and its length, sets every point's w to 5.0, and computes the path's highest and lowest z (`points_bounding_sphere`). Numbers the marker and node tables and clears the counters.
 * @param point_lists the paths' point arrays
 * @param point_counts their lengths
 * @param path_count how many paths */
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
        z_max = &nav_path_table[i].x18;
        z_min = &nav_path_table[i].x1C;
        points_bounding_sphere((u8 *)point_lists[i], point_counts[i], (u8 *)&nav_path_table[i], z_max, z_min);
        nav_path_count_0048FDE8 = nav_path_count + 1;
    }
    for (k = 127; k >= 0; k--) {
        nav_zone_table[k].x1C = k;
    }
    for (k = 63; k >= 0; k--) {
        nav_link_table[k].x30 = k;
    }
}
/* localdecomp:end func_L40_0048FDE8 */

/* localdecomp:start func_L40_0048FF90 */
typedef int Q_0048FF90 __attribute__((mode(TI)));

typedef struct NavNode {
    Q_0048FF90 pos;
    float f10;
    float f14;
    float f18;
    int i1C;
    short h20[8];
    unsigned char pad30[0x20];
    unsigned char b50[8];
    unsigned char pad58[8];
} NavNode __attribute__((aligned(16)));

extern int nav_node_count;
extern char nav_node_full_message[];
extern NavNode nav_node_table[];
extern void options_menu_open_stub_0048FF90(char *);

/* path_marker_add: adds a marker to the table `nav_node_table` (256 entries): the position, a tag, and a z range of z_below under and z_above over it, with its eight link slots cleared to -1.
 * @param pos the marker position
 * @param marker_tag a tag word
 * @return the marker's index */
int path_marker_add(Q_0048FF90 *pos, int marker_tag, float z_below, float z_above) {
    NavNode *marker;
    int i;

    if (nav_node_count >= 0x100) {
        options_menu_open_stub_0048FF90(nav_node_full_message);
    }
    marker = &nav_node_table[nav_node_count];
    marker->pos = *pos;
    marker->i1C = marker_tag;
    marker->f10 = -1.0f;
    marker->f14 = *(float *)((char *)marker + 8) - z_below;
    marker->f18 = *(float *)((char *)marker + 8) + z_above;
    for (i = 0; i < 8; i++) {
        marker->h20[i] = -1;
        marker->b50[i] = 0;
    }
    return nav_node_count++;
}
/* localdecomp:end func_L40_0048FF90 */
