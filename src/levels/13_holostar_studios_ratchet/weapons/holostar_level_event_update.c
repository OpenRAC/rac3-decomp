#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003B70E8 */
typedef struct {
    s32 moby_index;
    s32 moby_index2;
    s32 cuboid_index;
} LevelEventVars;
typedef struct {
    char _p0[0x30];
    u8 unk_30;
} T_3B70E8;

extern s32 game_mode_current;
extern s32 game_mode_requested;
extern u8 D_00142C44[];
extern s32 level_current;
extern char *moby_array;
extern char *cuboid_table;
extern u8 progress_flags[];
extern s16 D_001A7464[];
extern u8 D_00142713[];
extern void moby_set_triggered(void *, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void objectives_refresh_all(void);

/* Update of a level event moby: on entry it triggers the moby at pvar +0, or moves the hero to
   the cuboid at pvar +8 if the event's progress flag is already set. When the flag becomes set
   it triggers the moby at pvar +4, sets D_00142713 and refreshes the objectives. Does nothing
   during cutscenes. */
void holostar_level_event_update(struct Moby *moby) {
    LevelEventVars *vars = moby->pvar;
    s32 state;
    unsigned long bits;

    if (game_mode_current == 1 || game_mode_current == 2) {
        return;
    }
    if (game_mode_requested == 1) {
        return;
    }
    if (game_mode_requested == 2) {
        return;
    }
    state = moby->state;
    switch (state) {
    case 0:
        bits = D_00142C44[0];
        if (!(bits >> 7)) {
            T_3B70E8 *t = (T_3B70E8 *)(moby_array + (vars->moby_index << 8));
            t->unk_30 = 0xFF;
            moby_set_triggered(t, 1);
        }
        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
            char *e = cuboid_table + (vars->cuboid_index << 7);
            hero_teleport(e + 0x30, e + 0x70, 0, 1);
            moby_set_state(moby, 2, -1);
        } else {
            D_001A7464[0] = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
            T_3B70E8 *t = (T_3B70E8 *)(moby_array + (vars->moby_index2 << 8));
            moby_set_triggered(t, 1);
            t->unk_30 = 0xFF;
            D_001A7464[0] = 0;
            D_00142713[0] = state;
            objectives_refresh_all();
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L13_003B70E8 */
