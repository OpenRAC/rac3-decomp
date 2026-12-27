#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ int map_path_index;
    /* 0x04 */ unsigned char links[4];
    /* 0x08 */ unsigned char edges[4];
    /* 0x0C */ int reserved;
    /* 0x10 */ vu0_v4 sphere;
} RegionRecord;
typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ int reserved[3];
    /* 0x10 */ vu0_v4 points[0];
} RegionGeometry;

LINKER_REMNANT("asm/levels", func_L19_0044A0B0);

/* localdecomp:start func_L19_0044A0C0 */
#include "vu0.h"

extern char *map_path_table[];
extern void zero_qwords(void *, int);
extern int spline_find_shared_segment(int, int, int *, int *);
extern void vec_scale(void *, void *, float);
extern float vec_distance_xy(void *, void *);

/* Builds a route graph from a list of path ids: starting at the first, it collects every path
   connected to it through shared segments, links neighbors with the edge they share, and gives
   each a bounding circle. Returns the number of nodes. The first argument is unused. */
int route_graph_build(struct Moby *moby, struct RouteVars *ids, RegionRecord *records, int capacity) {
    unsigned char depth[256];
    vu0_v4 center;
    unsigned int visited;
    int depth_level = 1;
    int count = 0;
    int changed, edge_a, edge_b;
    int source_edge, target_edge;
    RegionGeometry *geometry;
    float distance;
    zero_qwords(depth, 0x100);
    depth[0] = depth_level;
    visited = (unsigned int)depth;
    /* Breadth-first: each pass adds the paths found at the previous depth, up to 31 levels. */
    { int i, j;
    do {
        changed = 0;
        for (i = 0; i < capacity && count < capacity && ((s32 *)ids)[i] != -1; i++) {
            if (*(unsigned char *)(visited + i) == depth_level) {
                records[count++].map_path_index = ((s32 *)ids)[i];
                for (j = 0; j < capacity; j++) {
                    if (i == j || *(unsigned char *)(visited + j))
                        continue;
                    if (((s32 *)ids)[j] == -1)
                        break;
                    if (spline_find_shared_segment(((s32 *)ids)[i], ((s32 *)ids)[j], &source_edge, &target_edge)) {
                        changed = 1;
                        *(unsigned char *)(visited + j) = depth_level + 1;
                    }
                }
            }
        }
        depth_level++;
        if (!changed) break;
    } while (depth_level < 0x20);
    }
    { int i, j;
    for (i = 0; i < count; i++) {
        int none = 255;
        unsigned int base = (unsigned int)records->links;
        unsigned char *link;
        j = 3;
        link = (unsigned char *)(i * sizeof(RegionRecord) + base + j);
        for (; j >= 0; j--)
            *link-- = none;
    }
    }
    { int i, j, k;
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            int none = 255;
            if (spline_find_shared_segment(records[i].map_path_index, records[j].map_path_index, &edge_a, &edge_b)) {
                ((RegionGeometry *)map_path_table[records[i].map_path_index])->points[edge_a].w = 0;
                ((RegionGeometry *)map_path_table[records[j].map_path_index])->points[edge_b].w = 0;
                for (k = 0; k < 4; k++) {
                    if (records[i].links[k] == none) {
                        records[i].links[k] = j;
                        records[i].edges[k] = edge_a;
                        break;
                    }
                }
                { int m = 0;
                int none = 255;
                unsigned char edge = edge_b;
                for (; m < 4; m++) {
                    if (records[j].links[m] == none) {
                        records[j].links[m] = i;
                        records[j].edges[m] = edge;
                        break;
                    }
                }}
            }
        }
    }
    }
    { int i, j, k;
    for (i = 0; i < count; i++) {
        geometry = (RegionGeometry *)map_path_table[records[i].map_path_index];
        qzero(&center);
        for (j = 0; j < geometry->count; j++)
            vec_add_ab(&center, &center, &geometry->points[j]);
        vec_scale(&center, &center, 1.0f / (float)geometry->count);
        center.w = 0;
        for (k = 0; k < geometry->count; k++) {
            distance = vec_distance_xy(&center, &geometry->points[k]);
            if (distance > center.w)
                center.w = distance;
        }
        records[i].sphere = center;
    }
    }
    return count;
}
/* localdecomp:end func_L19_0044A0C0 */

/* localdecomp:start func_L19_0044A568 */
typedef struct RouteNode {
    /* 0x00 */ s32 path;
    /* 0x04 */ u8 neighbors[4];
    /* 0x08 */ u8 portals[4];
    /* 0x0C */ u16 flags;
    /* 0x0E */ u8 pad_0E[0xe];
    /* 0x1C */ f32 unk_1C;
} RouteNode;

extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 path_find_route_node_containing_point(f32 *, RouteNode *, s32, s32 *);
extern f32 clamp_heading_to_edge(char *, char *, f32 *, f32, f32);

/* Breadth-first search from the target's node back to the position's node over unblocked
   neighbors. Returns 0 if there is no route, else 1, and writes to heading the direction to
   travel, narrowed so it passes through the next portals. */
s32 compute_region_route_heading(f32 *position, f32 *target, f32 *heading, RouteNode *nodes, s32 count, s32 *source_node, s32 *target_node, f32 angle_offset, f32 margin) {
    u8 visited[256];
    s32 i, j, found, portal, step, route_depth;
    s32 depth;
    char *path;
    f32 angle;
    *heading = fast_atan2(target[0] - position[0], target[1] - position[1]);
    if (angle_offset != 0.0f)
        *heading = angle_add(angle_offset, *heading);
    if (!path_find_route_node_containing_point(position, nodes, count, source_node))
        return 0;
    if (!path_find_route_node_containing_point(target, nodes, count, target_node))
        return 0;
    if (nodes[*target_node].flags & 1)
        return 0;
    if (*source_node == *target_node)
        return 1;
    {
        s32 clear;
        for (clear = 0; clear < count; clear++)
            visited[clear] = 0;
    }
    found = -1;
    portal = -1;
    visited[*target_node] = 1;
    for (depth = 1; depth < 50; depth++) {
        for (i = 0; i < count; i++) {
            if (visited[i] == depth) {
                for (j = 0; j < 4; j++) {
                    u32 neighbor = nodes[i].neighbors[j];
                    if (!(neighbor & 0x80) && !visited[neighbor] && (((u8)nodes[neighbor].flags ^ 1) & 1)) {
                        visited[neighbor] = depth + 1;
                        if (neighbor == *source_node) {
                            portal = nodes[i].portals[j];
                            found = i;
                        }
                    }
                }
            }
            if (found != -1)
                break;
        }
        if (found != -1)
            break;
    }
    if (found == -1)
        return 0;
    path = map_path_table[nodes[found].path];
    angle = *heading;
    route_depth = visited[found];
    if (route_depth >= 3) {
        s32 edge;
        step = route_depth - 1;
        for (edge = 0; edge < 4; edge++) {
            if (visited[nodes[found].neighbors[edge]] == step) {
                s32 offset = nodes[found].portals[edge] * 16;
                angle = clamp_heading_to_edge(path + (offset + 0x10), path + (offset + 0x20), position, angle, margin);
                break;
            }
        }
    }
    *heading = clamp_heading_to_edge(path + (portal * 16 + 0x10), path + (portal * 16 + 0x20), position, angle, margin);
    return 1;
}
/* localdecomp:end func_L19_0044A568 */

/* localdecomp:start func_L19_0044A860 */
#include "vu0.h"
extern void vec_set_length(float *, float *, float);
extern f32 angle_sub(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ float unk_04;
} ComputeRegionRouteHeadingPosition;


/* Clamps a heading to the arc that the edge from edge_start to edge_end, shortened by margin at
   each end, covers as seen from position. */
f32 clamp_heading_to_edge(char *edge_start, char *edge_end, f32 *position, f32 angle, f32 margin)
{
    float inset[4] __attribute__((aligned(16)));
    float inner_start[4] __attribute__((aligned(16)));
    float inner_end[4] __attribute__((aligned(16)));
    float half_width;
    float start_angle;
    float mid_angle;
    float limit;

    vec_sub_ab(inset, edge_end, edge_start);
    vec_set_length(inset, inset, margin);
    vec_add_ba(inner_start, edge_start, inset);
    vec_sub_ab(inner_end, edge_end, inset);

    start_angle = fast_atan2(inner_start[0] - *(float *)position, inner_start[1] - ((ComputeRegionRouteHeadingPosition *)position)->unk_04);
    half_width = angle_sub(fast_atan2(inner_end[0] - *(float *)position,
                                       inner_end[1] - ((ComputeRegionRouteHeadingPosition *)position)->unk_04), start_angle) * 0.5f;
    mid_angle = angle_add(half_width, start_angle);
    angle = angle_sub(angle, mid_angle);
    limit = fabs_asm(half_width);
    if (limit < angle)
        angle = limit;
    if (angle < -limit)
        angle = -limit;
    return angle_add(angle, mid_angle);
}
/* localdecomp:end func_L19_0044A860 */

/* localdecomp:start func_L19_0044A9A0 */
extern s32 point_in_polygon_xy(f32 *p, f32 *v, s32 n);
extern f32 vec_distance_xy(void *a, void *b);

/* from rac2-decomp's func_L02_0032EDD8 */
/* Finds the node whose polygon contains the point, trying the node in index first and then those
   whose bounding circle covers it. Writes the index and returns 1, or writes -1 and returns 0. */
s32 path_find_route_node_containing_point(f32 *point, RouteNode *nodes, s32 count, s32 *node_index) {
    s32 i;
    if (*node_index != -1) {
        char *polygon;
        s32 n;
        polygon = map_path_table[nodes[*node_index].path];
        n = *(s32 *)polygon;
        polygon += 0x10;
        if (point_in_polygon_xy(point, (f32 *)polygon, n) != 0)
            return 1;
    }
    for (i = 0; i < count; i++) {
        if (i != *node_index
            && vec_distance_xy(point, (char *)&nodes[i] + 0x10) <= (&nodes[i])->unk_1C) {
            char *polygon;
            s32 n;
            polygon = map_path_table[nodes[i].path];
            n = *(s32 *)polygon;
            polygon += 0x10;
            if (point_in_polygon_xy(point, (f32 *)polygon, n) != 0) {
                *node_index = i;
                return 1;
            }
        }
    }
    *node_index = -1;
    return 0;
}
/* localdecomp:end func_L19_0044A9A0 */

LINKER_REMNANT("asm/levels", func_L19_0044AAD8);
