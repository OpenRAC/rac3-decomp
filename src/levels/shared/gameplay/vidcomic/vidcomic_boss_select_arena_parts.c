#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0034D390 */
typedef struct {
    u8 pad0[0xC];
    f32 fC;
    u8 pad10[0x10];
} VidcomicArenaPart;

typedef struct {
    u8 pad0[0x40];
    VidcomicArenaPart e[1];
} VidcomicArenaPartTable;

typedef struct {
    u8 pad0[0x68];
    VidcomicArenaPartTable *p68;
} VidcomicArenaPartsMoby;

typedef struct {
    u8 pad0[0xDC];
    VidcomicArenaPartsMoby *pDC;
    s32 iE0;
    s32 iE4;
} VidcomicBossArenaVars;

typedef struct {
    u8 pad0[0x68];
    VidcomicBossArenaVars *p68;
} VidcomicBossArenaMoby;

extern s32 vidcomic_boss_arena_parts_swapped;

/* Swaps which entries of the arena moby's part table are on: with reset set, the entry at iE0
   gets 1 and the others (iE4, 8 and 14) get 0; otherwise the reverse. Records the choice in
   `vidcomic_boss_arena_parts_swapped`. */
void vidcomic_boss_select_arena_parts(VidcomicBossArenaMoby *moby, s32 reset) {
    VidcomicBossArenaVars *vars = moby->p68;

    if (reset) {
        vars->pDC->p68->e[vars->iE0].fC = 1.0f;
        vars->pDC->p68->e[vars->iE4].fC = 0.0f;
        vars->pDC->p68->e[8].fC = 0.0f;
        vars->pDC->p68->e[14].fC = 0.0f;
        vidcomic_boss_arena_parts_swapped = 0;
    } else {
        vars->pDC->p68->e[vars->iE0].fC = 0.0f;
        vars->pDC->p68->e[vars->iE4].fC = 1.0f;
        vars->pDC->p68->e[8].fC = 1.0f;
        vars->pDC->p68->e[14].fC = 1.0f;
        vidcomic_boss_arena_parts_swapped = 1;
    }
}
/* localdecomp:end func_L31_0034D390 */
