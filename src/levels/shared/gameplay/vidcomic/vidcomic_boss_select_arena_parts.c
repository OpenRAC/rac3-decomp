#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_0034D390 */
typedef struct {
    u8 pad0[0xC];
    f32 unk_0C;
    u8 pad10[0x10];
} VidcomicArenaPart;

typedef struct {
    u8 pad0[0x40];
    VidcomicArenaPart e[1];
} VidcomicArenaPartTable;


typedef struct {
    u8 pad0[0xDC];
    struct Moby *unk_DC;
    s32 unk_E0;
    s32 unk_E4;
} VidcomicBossArenaVars;


extern s32 vidcomic_boss_arena_parts_swapped;

/* Swaps which entries of the arena moby's part table are on: with reset set, the entry at iE0
   gets 1 and the others (iE4, 8 and 14) get 0; otherwise the reverse. Records the choice in
   `vidcomic_boss_arena_parts_swapped`. */
void vidcomic_boss_select_arena_parts(struct Moby *moby, s32 reset) {
    VidcomicBossArenaVars *vars = *(VidcomicBossArenaVars **)&moby->pvar;

    if (reset) {
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[vars->unk_E0].unk_0C = 1.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[vars->unk_E4].unk_0C = 0.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[8].unk_0C = 0.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[14].unk_0C = 0.0f;
        vidcomic_boss_arena_parts_swapped = 0;
    } else {
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[vars->unk_E0].unk_0C = 0.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[vars->unk_E4].unk_0C = 1.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[8].unk_0C = 1.0f;
        (*(VidcomicArenaPartTable **)&vars->unk_DC->pvar)->e[14].unk_0C = 1.0f;
        vidcomic_boss_arena_parts_swapped = 1;
    }
}
/* localdecomp:end func_L31_0034D390 */
