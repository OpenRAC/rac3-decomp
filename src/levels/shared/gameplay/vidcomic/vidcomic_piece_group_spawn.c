#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L31_003B3D38 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern s32 vidcomic_piece_group_join_chance;

typedef struct {
    s32 list[15];
    s16 count;
    u8 pad3E[2];
    f32 unk_40;
    f32 unk_44;
    u8 unk_48;
    u8 unk_49;
    u8 unk_4A;
    u8 unk_4B;
} VidcomicPieceGroupVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} VidcomicPieceGroupSpawnList;


/* Spawns a class 7383 moby at the first of a list of mobys and stores the count and settings in
   its pvars; for filled slots, entries of the list are appended to its own list by random
   chance. Returns it, or 0. */
struct Moby *vidcomic_piece_group_spawn(s32 count, u8 **list, s32 unused, f32 setting_40, s32 setting_48, s32 setting_49, f32 setting_44) {
    struct Moby *moby;
    struct VidcomicPieceGroupVars *vars;
    s32 chance;
    s32 i;

    moby = moby_spawn(7383, 80);
    if (moby == 0) return 0;
    if (count == 0 || list == 0) return 0;
    if (list[0] == 0) return 0;
    vars = moby->pvar;
    {
        s32 k = 255;
        moby->draw_dist = k;
        moby->update_dist = k;
    }
    *(vu0_q *)&moby->position = ((VidcomicPieceGroupSpawnList *)list[0])->unk_10;
    vars->setting_48 = setting_48;
    vars->setting_49 = setting_49;
    vars->unk_4A = 1;
    vars->unk_4B = 0;
    vars->setting_40 = setting_40;
    vars->setting_44 = setting_44;
    chance = vidcomic_piece_group_join_chance;
    vars->count = count;
    for (i = 0; i < count; i++) {
        if (((VidcomicPieceGroupVars *)vars)->list[i] != 0 && rand_below(100) < chance) {
            ((VidcomicPieceGroupVars *)vars)->list[vars->count] = (s32)list[i];
        }
    }
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L31_003B3D38 */
