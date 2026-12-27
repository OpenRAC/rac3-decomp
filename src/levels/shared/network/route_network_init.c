#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L19_003553A0.c, which this file was cut from */
typedef struct {
    char pad0[0x10];
    int count;
    char pad14[0x1C - 0x14];
    int arg;
} Vars;
extern void moby_set_state(struct Moby *, int, int);

/* localdecomp:start func_L19_00355ED0 */
extern void moby_remove(struct Moby *);
extern s32 route_graph_build(struct Moby *, struct RouteVars *, u8 *, s32);
/* Initializes a route network moby in state 0: builds its node graph from the path ids at the
   start of its pvars and goes to state 1. A moby with no pvars is removed. */
void route_network_init(struct Moby *moby) {
    struct RouteVars *pvars = moby->pvar;
    if (moby->state == 0) {
        if (pvars == 0) {
            moby_remove(moby);
        } else {
            pvars->count = route_graph_build(moby, pvars, pvars->unk_80, 32);
            ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L19_00355ED0 */

/* localdecomp:start func_L19_00355F40 */
typedef struct {
    u8 pad0[12];
    u16 flags;
    u8 pad1[18];
} RouteNetworkNode;


extern u8 *moby_array[];
extern void route_network_init(struct Moby *);
extern s32 path_find_route_node_containing_point(s32, RouteNetworkNode *, s32, s32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8C];
    /* 0x8C */ u16 unk_8C;
} RouteNetworkInitPvars;


/* Enables (on nonzero) or blocks the route node that contains a point, in the route network moby
   with the given index, initializing the network first if needed. */
void route_node_set_enabled(s32 moby_index, s32 point, s32 enable) {
    struct Moby *moby = moby_array[0] + (moby_index << 8);
    struct RouteVars *pvars;
    s32 node;

    pvars = moby->pvar;
    if (moby->state == 0) {
        route_network_init(moby);
    }
    node = -1;
    if (path_find_route_node_containing_point(point, pvars->unk_80, pvars->count, &node) != 0) {
        if (enable != 0) {
            ((RouteNetworkInitPvars *)((u8 *)pvars + (node << 5)))->unk_8C &= ~1;
        } else {
            ((RouteNetworkInitPvars *)((u8 *)pvars + (node << 5)))->unk_8C |= 1;
        }
    }
}
/* localdecomp:end func_L19_00355F40 */

LINKER_REMNANT("asm/levels", func_L19_00355FF0);

/* localdecomp:start func_L19_00356008 */
extern s32 route_check_object_points(s32, u8 *, u8 *);
/* Asks the route network moby with the given index whether a route leads from position to
   target; callers read the result of `route_check_object_points`, which is left as the return value. */
void route_check_points_by_index(s32 moby_index, u8 *position, u8 *target) {
    route_check_object_points(((s32 *)&moby_array)[0] + (moby_index << 8), position, target);
}
/* localdecomp:end func_L19_00356008 */

/* localdecomp:start func_L19_00356030 */
typedef struct {
    u8 pad0[0x80];
    u8 nodes[0x400];
    s32 count;
} S_356030;

extern s32 compute_region_route_heading(u8 *, u8 *, void *, u8 *, s32, s32 *, s32 *, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *pvars;
} RouteNetworkInitNetwork;


/* Returns 1 when the network's nodes connect the node holding position to the node holding
   target, else 0. The heading the search computes is discarded. */
s32 route_check_object_points(s32 network, u8 *position, u8 *target) {
    f32 heading;
    s32 source_node;
    s32 target_node;
    S_356030 *pvars = (((RouteNetworkInitNetwork *)network)->pvars);
    source_node = -1;
    target_node = -1;
    return compute_region_route_heading(position, target, &heading, pvars->nodes, pvars->count, &source_node, &target_node, 0.0f, 0.1f);
}
/* localdecomp:end func_L19_00356030 */

/* localdecomp:start func_L19_00356088 */
/* `moby_array` and `path_find_route_node_containing_point` are already declared earlier in the target file (u8 *`moby_array`[]; callee (s32, Slot354F48 *, s32, s32 *)) */
typedef struct {
    u8 pad[0x80];
    u8 nodes[0x400];
    s32 count;
} S_356088;


/* from rac2-decomp's func_L03_00419C58 */
/* Returns the index of the route node that contains the point, in the route network moby with
   the given index, or -1. */
s32 FindRouteNodeIndex(u32 moby_index, f32 *point) {
    S_356088 *pvars = (((struct Moby *)(moby_array[0] + (moby_index << 8)))->pvar);
    s32 node = -1;
    path_find_route_node_containing_point((s32)point, (void *)pvars->nodes, pvars->count, &node);
    return node;
}
/* localdecomp:end func_L19_00356088 */
