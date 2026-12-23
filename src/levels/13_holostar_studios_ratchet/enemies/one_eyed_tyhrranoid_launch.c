#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_0034C658 */
/* log: 1. adapted from `tyhrranoid_find_dormant` (same group walk) */
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x89];
    s16 hAA;
    u8 padAC[0x54];
} M_0034C658;
extern s16 *moby_groups[];
extern s32 moby_group_last_index;
__asm__(".extern D_L13_001DF5D8, 16");
extern M_0034C658 *moby_array;
__asm__(".extern D_L13_001DF59C, 16");

/* Walks moby group g and returns the first member of class 0x16BD or 0x1BA0 in state 0x12, or 0. */
M_0034C658 *one_eyed_tyhrranoid_find_waiting(s32 group) {
    s16 *member = moby_groups[group];

    while ((group & 0xFF) != 0xFF && group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_groups[group])) {
        M_0034C658 *moby = &moby_array[*member & 0x7FFF];
        if (moby == 0) break;
        if ((moby->hAA == 0x16BD || moby->hAA == 0x1BA0) && moby->b20 == 0x12) {
            return moby;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L13_0034C658 */

/* localdecomp:start func_L13_0034C730 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_34C730;
typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x44 - 0x14];
    u16 f44;
} LaunchedTyhrranoidClass;
typedef struct {
    char _p0[0x30];
    f32 f30;
    s16 s34;
    char _p36[0x5F - 0x36];
    u8 f5F;
    char _p60[0x198 - 0x60];
    s16 s198;
    char _p19A[0x2F0 - 0x19A];
    V4_34C730 v2F0;
    char _p300[0x320 - 0x300];
    V4_34C730 v320;
} LaunchedTyhrranoidVars;
typedef struct {
    char _p0[0x10];
    V4_34C730 v10;
    char _p20[0x24 - 0x20];
    LaunchedTyhrranoidClass *f24;
    char _p28[0x32 - 0x28];
    s16 s32;
    u16 u34;
    char _p36[0x68 - 0x36];
    LaunchedTyhrranoidVars *f68;
    char _p6C[0x98 - 0x6C];
    s32 f98;
    char _p9C[0xF8 - 0x9C];
    f32 fF8;
} LaunchedTyhrranoidMoby;

extern f32 fast_atan2(f32, f32);
extern void moby_set_state(LaunchedTyhrranoidMoby *, s32, s32);

/* Launches a moby from start towards target: places it at start facing the target, restores its
   collision, stores both points in its pvars and enters state 0x18. */
void one_eyed_tyhrranoid_launch(LaunchedTyhrranoidMoby *moby, V4_34C730 *start, V4_34C730 *target) {
    V4_34C730 start_pos = *start;
    V4_34C730 target_pos = *target;
    LaunchedTyhrranoidVars *vars = moby->f68;

    moby->s32 = 0x50;
    vars->s198 = 0;
    vars->f30 = vars->s34;
    moby->u34 &= 0xFFBE;
    moby->u34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    vars->v320 = target_pos;
    moby->v10 = start_pos;
    vars->v2F0 = start_pos;
    vars->f5F = 0;
    moby->fF8 = fast_atan2(target_pos.x - start_pos.x, target_pos.y - start_pos.y);
    moby_set_state(moby, 0x18, 9);
}
/* localdecomp:end func_L13_0034C730 */
