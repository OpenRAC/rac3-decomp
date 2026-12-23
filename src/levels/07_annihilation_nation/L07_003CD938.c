#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* localdecomp:start func_L07_003CD938 */
extern S_003CD938 D_L07_001DE6F4[];
extern f32 func_L07_003CE2F8(void *);
extern void func_L07_003CD2E8(void *, s32);

/* Picks how to approach for the chosen attack from how far beyond its maximum range the target
   is: walk, run or charge. */
void func_L07_003CD938(void *moby) {
    void *vars;
    f32 excess;

    vars = *(void **)((u8 *)moby + 0x68);
    excess = func_L07_003CE2F8(moby) - D_L07_001DE6F4[*(u8 *)((u8 *)vars + 0x404)].f0;
    if (excess < 4.0f) {
        func_L07_003CD2E8(moby, 7);
        return;
    }
    if (excess < 8.0f) {
        func_L07_003CD2E8(moby, 8);
        return;
    }
    if (*(u8 *)((u8 *)vars + 0x430) != 0) {
        func_L07_003CD2E8(moby, 0x10);
        return;
    }
    func_L07_003CD2E8(moby, 9);
}
/* localdecomp:end func_L07_003CD938 */

/* localdecomp:start func_L07_003CD9F8 */
extern S_003CD938 D_L07_001DE6F0[1];
extern S_003CD938 D_L07_001DE6F4_sdata[] __attribute__((section(".sdata")));
extern f32 func_L07_003CE2F8(void *);
extern s32 func_00382498(s32, s32);

/* Picks a random attack (0 to 4) whose minimum range the target is beyond. With in_range nonzero
   it must also be within the maximum range and differ from the current attack. Returns -1 if
   none fits. */
s32 func_L07_003CD9F8(void *moby, s32 in_range) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 need_in_range = in_range;
    s32 tried = 0;
    s32 remaining = 5;
    s32 k;
    s32 attack;
    f32 distance;

    if (vars[0x41C] != 0) {
        tried = 0x10;
        remaining = 4;
    }
    distance = func_L07_003CE2F8(moby);
    while (remaining > 0) {
        remaining--;
        attack = func_00382498(0, remaining) & 0xFF;
        k = 0;
        while (k < 5) {
            if (attack < k) {
                k++;
                continue;
            }
            if ((tried >> k) & 1) {
                attack = (attack + 1) & 0xFF;
            }
            k++;
        }
        if (D_L07_001DE6F0[attack].f0 <= distance) {
            if (need_in_range == 0) {
                return attack;
            }
            if (attack != vars[0x404] && distance <= D_L07_001DE6F4_sdata[attack].f0) {
                return attack;
            }
        }
        tried = (tried | (1 << attack)) & 0xFF;
    }
    return -1;
}
/* localdecomp:end func_L07_003CD9F8 */
