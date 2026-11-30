/* w5a (2026-11-30): 260 positional (was 257) but 44 difflib-aligned rows (was 75; retail is 13 instructions longer, so the positional count hides it). The endpoint loop as for (i = 0; i < 4; i++) over neighbors[i] / flags[i]: loop.c's biv elimination gives retail's signed slt of the flag pointer against flags + 4 computed inside the loop (75 -> 51); out[1].sub as if (step <= 0) ... else = 0 (retail bgtzl with the store in its slot; 47); out[0].node = o1->node = goal->id with o1 = &out[1] (retail addiu v1,s3,8 and stores through it; 44). Left: the -1 constant hoisted into s3 (retail materialises it in the loop), entry copied to a1 in retail, the goal->sub clamp arms (ours cross-jumps one tail; tried && / nested forms of the step > 0 arm: 48). */
/* PAL near miss (Codex wave 7): near miss: 257 words differ with the file's flags.
 * Worker's note: build/codex/w352/func_L09_003BC7F0.final.log; 257 diff; both nearest-node loops match through 0x174. Endpoint loop register allocation/branch shape, interval clamp branches and scheduling remain. Complete PAL reconstruction; exact existing E_003BC450 ...
 */
#include "common.h"
/* localdecomp:start func_L09_003BC7F0 */
typedef struct { s8 n0[4]; u8 f0[4]; s8 n1[4]; u8 f1[4]; } N_003BC7F0;
void func_L09_003BC7F0(u8 *m, E_003BC450 *goal, E_003BC450 *out, s32 *indices, s32 count, s32 *nodes, s32 *counter, vu0_v4 *target)
{
    extern s32 func_L06_004591F8(void *, void *, s32);
    extern s32 func_L09_003BD360(s32, s32, s8 *, s32 *);
    vu0_v4 temp;
    u8 *pv = *(u8 **)(m + 0x68);
    s32 *path, *testpath;
    s32 i, node, step;
    s32 near_node;
    s32 *near_path;
    f32 best, distance, dot;
    s8 *neighbors, *neighbor;
    u8 *flags, *flag;
    E_003BC450 *entry;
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
            flags = ((N_003BC7F0 *)nodes)[goal->id].f1;
            neighbors = ((N_003BC7F0 *)nodes)[goal->id].n1;
        }
        entry = out;
        for (i = 0; i < 4; i++) {
            if (neighbors[i] != -1) {
                s32 *edgepath = D_L09_0021E640[neighbors[i]];
                entry->id = (*counter)++;
                entry->node = neighbors[i];
                entry->b2 = flags[i] ? 0 : *(u8 *)edgepath - 1;
                entry->sub = entry->node == goal->b2 ? goal->sub : flags[i] ? *(u8 *)edgepath - 1 : 0;
                entry->parent = -1;
                if (entry->node == goal->b2) {
                    if (flags[i]) entry->g = goal->sub;
                    else entry->g = *(u8 *)edgepath - (u8)goal->sub - 1;
                } else entry->g = *(u8 *)edgepath;
                node = func_L09_003BD360(entry->node,entry->sub,(s8 *)goal,indices);
                entry->h = node;
                entry->f = entry->g + node;
                entry++;
            }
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
        if (step > 0) {
            if (goal->sub < out[0].b2 || goal->sub > out[0].sub) goto second;
            out[0].sub = goal->sub;
            goto done;
        } else {
            if (goal->sub > out[0].b2 || goal->sub < out[0].sub) goto second;
            out[0].sub = goal->sub;
            goto done;
        }
second:
        {
            u8 finish = goal->sub;
            if (step < 0) {
                if ((s8)finish < out[1].b2 || (s8)finish > out[1].sub) goto done;
                out[1].sub = finish;
            } else {
                if ((s8)finish > out[1].b2 || (s8)finish < out[1].sub) goto done;
                out[1].sub = finish;
            }
        }
    }
done:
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
