/* w13e (2026-12-03): 22 difflib-aligned +/- lines (d0 draft: 97 by the same count), 260 positional (length 389 vs 391).
 * Fixed: endpoint loop written like the matched sibling func_L09_003BCE10 (out[n] indexed by a count n, giv copies give retail's
 * move a1,s0 / a2,s1; continue on -1; *edgepath - 1; h = call, f = g + h), g as one nested ternary, neighbors-before-flags in both
 * arms, the goal->sub clamp as if (step > 0 ? (b2 <= sub && sub <= end) : (...)) else if (step < 0 ? ... : ...) (COND_EXPR do_jump
 * gives retail's asymmetric arms), b2 compared first.
 * Left (only diff): loop.c hoists the -1 (compare -1 SImode + parent -1 QImode are matched by combine_movables: savings 2 x life 2
 * x threshold ~66 >= 101 insns). Retail keeps both in the loop, which needs them unmatched (each savings 1 life 1 < threshold;
 * D address savings 1 life 2 still moves). Proven: storing 0xFF through a u8 lvalue for parent makes the movables unmatched and
 * leaves 1 diff (addiu 0xff vs -1). combine_movables only fails to match when the first -1 movable is narrower, a reg is set twice,
 * or the reg is global; no honest shape found. Tried: parent store at every position in the block, if-block vs continue. */
#include "common.h"
/* localdecomp:start func_L09_003BC7F0 */
typedef struct { s8 n0[4]; u8 f0[4]; s8 n1[4]; u8 f1[4]; } N_003BC7F0;
void func_L09_003BC7F0(u8 *m, E_003BC450 *goal, E_003BC450 *out, s32 *indices, s32 count, s32 *nodes, s32 *counter, vu0_v4 *target)
{
    extern s32 func_L06_004591F8(void *, void *, s32);
    extern s32 func_L09_003BD360(s32, s32, s8 *, s32 *);
    vu0_v4 temp;
    u8 *pv = *(u8 **)(m + 0x68);
    s32 *path, *testpath, *edgepath;
    s32 i, n, node, step;
    s32 near_node;
    s32 *near_path;
    f32 best, distance, dot;
    s8 *neighbors;
    u8 *flags;
    best = 99999997952.0f;
    for (i = 0; i < count; i++) {
        near_path = D_L09_0021E640[indices[i]];
        *(vu0_q *)&temp = *(vu0_q *)(m + 0x10);
        near_node = func_L06_004591F8(&temp,near_path,0);
        distance = func_0038CF38(m + 0x10, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->node = near_node;
            best = distance;
            goal->id = i;
        }
    }
    best = 99999997952.0f;
    for (i = 0; i < count; i++) {
        near_path = D_L09_0021E640[indices[i]];
        *(vu0_q *)&temp = *(vu0_q *)target;
        near_node = func_L06_004591F8(&temp,near_path,0);
        distance = func_0038CF38(target, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->sub = near_node;
            best = distance;
            goal->b2 = i;
        }
    }
    testpath = D_L09_0021E640[indices[goal->id]];
    if ((goal->node == 0 || goal->node == testpath[0] - 1) &&
        *(s16 *)(pv + 0x258) == goal->node && *(f32 *)(pv + 0x25C) <= *(f32 *)(pv + 0x1C4)) {
        if (goal->node == 0) {
            neighbors = ((N_003BC7F0 *)nodes)[goal->id].n0;
            flags = ((N_003BC7F0 *)nodes)[goal->id].f0;
        } else {
            neighbors = ((N_003BC7F0 *)nodes)[goal->id].n1;
            flags = ((N_003BC7F0 *)nodes)[goal->id].f1;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (neighbors[i] == -1) {
                continue;
            }
            edgepath = D_L09_0021E640[neighbors[i]];
            out[n].id = (*counter)++;
            out[n].node = neighbors[i];
            out[n].b2 = flags[i] ? 0 : *edgepath - 1;
            out[n].sub = (out[n].node == goal->b2) ? goal->sub : (flags[i] ? *edgepath - 1 : 0);
            out[n].parent = -1;
            out[n].g = (out[n].node == goal->b2) ? (flags[i] ? goal->sub : *edgepath - goal->sub - 1) : *edgepath;
            out[n].h = func_L09_003BD360(out[n].node, out[n].sub, (s8 *)goal, indices);
            out[n].f = out[n].g + out[n].h;
            n++;
        }
        return;
    }
    path = D_L09_0021E640[indices[goal->id]];
    vec_sub_ab(&temp,m + 0x10,(u8 *)path + 0x10 + goal->node * 16);
    temp.z = 0.0f;
    best = func_0038CE68(m + 0xC0,&temp);
    step = -1;
    if (goal->node < path[0] - 1) step = 1;
    *(vu0_q *)&temp = *(vu0_q *)&D_L09_001D66B0;
    vec_sub_ab(&temp,m + 0x10,(u8 *)path + 0x10 + (goal->node + step) * 16);
    dot = func_0038CE68(m + 0xC0,&temp);
    {
        E_003BC450 *o1 = &out[1];
        out[0].node = o1->node = goal->id;
        out[0].parent = o1->parent = -1;
    }
    out[0].id = (*counter)++;
    out[1].id = (*counter)++;
    if (step > 0) out[0].sub = *(u8 *)path - 1;
    else out[0].sub = 0;
    if (step <= 0) out[1].sub = *(u8 *)path - 1;
    else out[1].sub = 0;
    if (best < 0.0f) {
        out[0].b2 = goal->node;
        if (dot < 0.0f) out[1].b2 = goal->node + step;
        else out[1].b2 = goal->node;
    } else {
        out[0].b2 = goal->node + step;
        if (dot < 0.0f) out[1].b2 = goal->node + step;
        else out[1].b2 = goal->node;
    }
    if (goal->id == goal->b2) {
        if (step > 0 ? (out[0].b2 <= goal->sub && goal->sub <= out[0].sub)
                     : (out[0].b2 >= goal->sub && goal->sub >= out[0].sub))
            out[0].sub = goal->sub;
        else if (step < 0 ? (out[1].b2 <= goal->sub && goal->sub <= out[1].sub)
                          : (out[1].b2 >= goal->sub && goal->sub >= out[1].sub))
            out[1].sub = goal->sub;
    }
    out[0].g = abs_asm(out[0].sub - out[0].b2);
    { s32 cost = func_L09_003BD360(out[0].node,out[0].sub,(s8 *)goal,indices);
    out[0].f = out[0].g + cost;
    out[1].g = abs_asm(out[1].sub - out[1].b2);
    out[0].h = cost; }
    node = func_L09_003BD360(out[1].node,out[1].sub,(s8 *)goal,indices);
    node++;
    out[1].h = node;
    out[1].f = out[1].g + node;
}
/* localdecomp:end func_L09_003BC7F0 */
