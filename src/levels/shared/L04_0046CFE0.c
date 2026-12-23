#include "common.h"

/* localdecomp:start func_L04_0046CFE0 */
extern u8 *func_L01_0045B958(void *);
extern s32 func_L01_0045C150(void *, void *, s32, s32);
extern s32 func_L01_0045D218(void *, void *);
extern f32 func_0038CF38(void *, void *);

/* Walks the moby along a path one node at a time toward its goal node, moving the node index by
   one when close enough. Returns 1 once the goal node is reached, otherwise 0. */
s32 func_L04_0046CFE0(u8 *moby, u8 *path) {
    u8 *walker;
    f32 distance;
    f32 reach_radius;
    f32 distance2;
    s32 node;
    s32 goal_node;
    if (*(s16 *)(moby + 0xAA) == 0x1BDC) {
        walker = func_L01_0045B958(moby);
        if (walker == 0) {
            return 0;
        }
        if (path != *(u8 **)(walker + 0xC4)) {
            func_L01_0045C150(moby, path, -1, 0);
        }
        func_L01_0045D218(moby, path + (*(s16 *)(walker + 0xC8) * 16 + 0x10));
        if (*(s32 *)(walker + 0x38) & 0x400) {
            distance = func_0038CF38(moby + 0x10, path + (*(s16 *)(walker + 0xC8) * 16 + 0x10));
        } else {
            distance = func_0038CF38(moby + 0x10, path + (*(s16 *)(walker + 0xC8) * 16 + 0x10));
        }
        reach_radius = (*(s32 *)(walker + 0x38) & 0x400) ? 0.5f : 0.85f;
        if (distance <= reach_radius) {
            goal_node = *(s16 *)(walker + 0xCA);
            node = *(s16 *)(walker + 0xC8);
            if (goal_node == node) {
                return 1;
            }
            if (goal_node < node) {
                *(u16 *)(walker + 0xC8) = *(u16 *)(walker + 0xC8) - 1;
            } else {
                *(u16 *)(walker + 0xC8) = *(u16 *)(walker + 0xC8) + 1;
            }
        }
        return 0;
    } else {
        walker = func_L01_0045B958(moby);
        if (walker == 0) {
            return 0;
        }
        if (path != *(u8 **)(walker + 0xC4)) {
            func_L01_0045C150(moby, path, -1, 0);
        }
        func_L01_0045D218(moby, path + (*(s16 *)(walker + 0xCA) * 16 + 0x10));
        if (*(s32 *)(walker + 0x38) & 0x400) {
            distance2 = func_0038CF38(moby + 0x10, path + (*(s16 *)(walker + 0xCA) * 16 + 0x10));
        } else {
            distance2 = func_0038CF38(moby + 0x10, path + (*(s16 *)(walker + 0xCA) * 16 + 0x10));
        }
        if (distance2 <= 0.5f) {
            goal_node = *(s16 *)(walker + 0xCA);
            node = *(s16 *)(walker + 0xC8);
            if (goal_node == node) {
                return 1;
            }
            if (goal_node < node) {
                *(u16 *)(walker + 0xC8) = *(u16 *)(walker + 0xC8) - 1;
            } else {
                *(u16 *)(walker + 0xC8) = *(u16 *)(walker + 0xC8) + 1;
            }
        }
        return 0;
    }
}
/* localdecomp:end func_L04_0046CFE0 */
