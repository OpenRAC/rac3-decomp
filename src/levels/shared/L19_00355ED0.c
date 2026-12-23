#include "common.h"
#include "vu0.h"

/* declared by functions of L19_003553A0.c, which this file was cut from */
typedef struct {
    char pad0[0x10];
    int count;
    char pad14[0x1C - 0x14];
    int arg;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Obj;
extern void func_L01_004450F0(Obj *, int, int);

/* localdecomp:start func_L19_00355ED0 */
extern void func_L01_004450F0(Obj *, int, int);
extern void func_003C2880(u8 *);
extern s32 func_L19_0044A0C0(u8 *, u8 *, u8 *, s32);
/* Initializes a route network moby in state 0: builds its node graph from the path ids at the
   start of its pvars and goes to state 1. A moby with no pvars is removed. */
void func_L19_00355ED0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        if (pvars == 0) {
            func_003C2880(moby);
        } else {
            *(s32 *)(pvars + 1152) = func_L19_0044A0C0(moby, pvars, pvars + 128, 32);
            ((void (*)(u8 *, s32, s32))func_L01_004450F0)(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L19_00355ED0 */

/* localdecomp:start func_L19_00355F40 */
typedef struct {
    u8 pad0[12];
    u16 flags;
    u8 pad1[18];
} Slot354F48;

typedef struct {
    u8 pad0[128];
    Slot354F48 slots[32];
    s32 count;
} Vars354F48;

extern u8 *D_L19_001DF71C[];
extern void func_L19_00355ED0(u8 *);
extern s32 func_L19_0044A9A0(s32, Slot354F48 *, s32, s32 *);

/* Enables (on nonzero) or blocks the route node that contains a point, in the route network moby
   with the given index, initializing the network first if needed. */
void func_L19_00355F40(s32 moby_index, s32 point, s32 enable) {
    u8 *moby = D_L19_001DF71C[0] + (moby_index << 8);
    Vars354F48 *pvars;
    s32 node;

    pvars = *(Vars354F48 **)(moby + 104);
    if (moby[32] == 0) {
        func_L19_00355ED0(moby);
    }
    node = -1;
    if (func_L19_0044A9A0(point, pvars->slots, pvars->count, &node) != 0) {
        if (enable != 0) {
            *(u16 *)((u8 *)pvars + (node << 5) + 140) &= ~1;
        } else {
            *(u16 *)((u8 *)pvars + (node << 5) + 140) |= 1;
        }
    }
}
/* localdecomp:end func_L19_00355F40 */

LINKER_REMNANT("asm/levels", func_L19_00355FF0);

/* localdecomp:start func_L19_00356008 */
extern u8 *D_L19_001DF71C[];
extern s32 func_L19_00356030(s32, u8 *, u8 *);
/* Asks the route network moby with the given index whether a route leads from position to
   target; callers read the result of func_L19_00356030, which is left as the return value. */
void func_L19_00356008(s32 moby_index, u8 *position, u8 *target) {
    func_L19_00356030(((s32 *)&D_L19_001DF71C)[0] + (moby_index << 8), position, target);
}
/* localdecomp:end func_L19_00356008 */

/* localdecomp:start func_L19_00356030 */
typedef struct {
    u8 pad0[0x80];
    u8 nodes[0x400];
    s32 count;
} S_356030;

extern s32 func_L19_0044A568(u8 *, u8 *, void *, u8 *, s32, s32 *, s32 *, f32, f32);

/* Returns 1 when the network's nodes connect the node holding position to the node holding
   target, else 0. The heading the search computes is discarded. */
s32 func_L19_00356030(s32 network, u8 *position, u8 *target) {
    f32 heading;
    s32 source_node;
    s32 target_node;
    S_356030 *pvars = *(S_356030 **)(network + 0x68);
    source_node = -1;
    target_node = -1;
    return func_L19_0044A568(position, target, &heading, pvars->nodes, pvars->count, &source_node, &target_node, 0.0f, 0.1f);
}
/* localdecomp:end func_L19_00356030 */

/* localdecomp:start func_L19_00356088 */
/* D_L19_001DF71C and func_L19_0044A9A0 are already declared earlier in the target file (u8 *D_L19_001DF71C[]; callee (s32, Slot354F48 *, s32, s32 *)) */
typedef struct {
    u8 pad[0x80];
    u8 nodes[0x400];
    s32 count;
} S_356088;

/* from rac2-decomp's func_L03_00419C58 */
/* Returns the index of the route node that contains the point, in the route network moby with
   the given index, or -1. */
s32 func_L19_00356088(u32 moby_index, f32 *point) {
    S_356088 *pvars = *(S_356088 **)(D_L19_001DF71C[0] + (moby_index << 8) + 0x68);
    s32 node = -1;
    func_L19_0044A9A0((s32)point, (void *)pvars->nodes, pvars->count, &node);
    return node;
}
/* localdecomp:end func_L19_00356088 */
