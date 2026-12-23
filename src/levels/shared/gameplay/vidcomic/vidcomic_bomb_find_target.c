#include "common.h"

/* localdecomp:start func_L30_0034EDE0 */
typedef struct { u8 pad[0x10]; u8 x10[0x9A]; s16 xAA; } M_34EDE0;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; } O_34EDE0;
__asm__(".extern D_L30_001DD5E8, 4");
__asm__(".extern D_L30_001DF2C0, 4");
extern f32 D_L30_001DD5E8;
extern s32 D_L30_001DF2C0;
extern M_34EDE0 *D_L30_001E1280[4] __attribute__((section(".sdata")));
extern s32 D_L30_001E1290[4] __attribute__((section(".sdata")));
extern M_34EDE0 *D_L30_001ED080[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(s32, s32, f32, s32, s32);

/* Finds what the bomb should home on: the nearest visible one of four recently noted targets,
   else the nearest visible class 0x1946 moby in range. Returns 0 when there is none. */
M_34EDE0 *func_L30_0034EDE0(O_34EDE0 *moby) {
    f32 best_distance = D_L30_001DD5E8;
    M_34EDE0 *target = 0;
    s32 found = 0;
    s32 i;
    s32 j;
    s32 count;
    M_34EDE0 *candidate;

    for (i = 0; i < 4; i++) {
        if (D_L30_001E1280[i] != 0
            && func_0038CF00(moby->x10, D_L30_001E1280[i]->x10) < best_distance
            && D_L30_001E1290[i] >= D_L30_001DF2C0 - 10
            && func_003D3CB0(moby->x10, D_L30_001E1280[i]->x10, 2, moby, 0) == 0) {
            target = D_L30_001E1280[i];
            found = 1;
            best_distance = func_0038CF00(moby->x10, target->x10);
        }
    }
    if (found) {
        return target;
    }
    {
        count = func_003D4D00((s32)moby->x10, 1, D_L30_001DD5E8, (s32)moby, 0);
        for (j = 0; j < count; j++) {
            candidate = D_L30_001ED080[j];
            if (candidate != 0 && candidate->xAA == 0x1946
                && func_0038CF00(moby->x10, candidate->x10) < best_distance
                && func_003D3CB0(moby->x10, candidate->x10, 2, moby, 0) == 0) {
                target = candidate;
                best_distance = func_0038CF00(moby->x10, candidate->x10);
                found = 1;
            }
        }
    }
    return found ? target : 0;
}
/* localdecomp:end func_L30_0034EDE0 */
