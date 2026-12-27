#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_0034C658 */
extern s16 *moby_groups[];
extern s32 moby_group_last_index;
__asm__(".extern D_L13_001DF5D8, 16");
extern struct Moby *moby_array;
__asm__(".extern D_L13_001DF59C, 16");

/* Walks moby group g and returns the first member of class 0x16BD or 0x1BA0 in state 0x12, or 0. */
struct Moby *one_eyed_tyhrranoid_find_waiting(s32 group) {
    s16 *member = moby_groups[group];

    while ((group & 0xFF) != 0xFF && group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_groups[group])) {
        struct Moby *moby = &moby_array[*member & 0x7FFF];
        if (moby == 0) break;
        if ((moby->oclass == 0x16BD || moby->oclass == 0x1BA0) && moby->state == 0x12) {
            return moby;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L13_0034C658 */

/* localdecomp:start func_L13_0034C730 */
typedef struct {
    char _p0[0x10];
    s32 collision;
    char _p14[0x44 - 0x14];
    u16 unk_44;
} LaunchedTyhrranoidClass;
typedef struct {
    char _p0[0x30];
    f32 unk_30;
    s16 unk_34;
    char _p36[0x5F - 0x36];
    u8 unk_5F;
    char _p60[0x198 - 0x60];
    s16 unk_198;
    char _p19A[0x2F0 - 0x19A];
    vu0_v4 start_pos;
    char _p300[0x320 - 0x300];
    vu0_v4 target_pos;
} LaunchedTyhrranoidVars;

extern f32 fast_atan2(f32, f32);
extern void moby_set_state(struct Moby *, s32, s32);

/* Launches a moby from start towards target: places it at start facing the target, restores its
   collision, stores both points in its pvars and enters state 0x18. */
void one_eyed_tyhrranoid_launch(struct Moby *moby, vu0_v4 *start, vu0_v4 *target) {
    vu0_v4 start_pos = *start;
    vu0_v4 target_pos = *target;
    LaunchedTyhrranoidVars *vars = moby->pvar;

    moby->draw_dist = 0x50;
    vars->unk_198 = 0;
    vars->unk_30 = vars->unk_34;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= ((LaunchedTyhrranoidClass *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((LaunchedTyhrranoidClass *)moby->pclass)->collision;
    vars->target_pos = target_pos;
    moby->position = start_pos;
    vars->start_pos = start_pos;
    vars->unk_5F = 0;
    moby->rotation.z = fast_atan2(target_pos.x - start_pos.x, target_pos.y - start_pos.y);
    moby_set_state(moby, 0x18, 9);
}
/* localdecomp:end func_L13_0034C730 */
