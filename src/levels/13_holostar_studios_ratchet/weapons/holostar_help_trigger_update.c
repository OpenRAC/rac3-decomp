#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L13_00312838 */
typedef struct {
    s32 cuboid_index;
    s32 cuboid_index2;
    char _p8[4];
    s16 unk_0C;
} HelpTriggerVars;

extern u8 hero_position[];
extern s32 D_001A8738[];
extern u16 D_001A8370[];
extern u8 item_owned_1d[];
extern u8 D_0014275D[];
extern s32 D_00142C48[];
extern u8 item_owned_flags[] __attribute__((section(".sdata")));
extern s32 level_current;
extern s32 point_in_cuboid(u8 *, s32, s32);
extern void help_show(s32, s32);
extern s32 game_mode_in_cutscene(void);

/* Update of a help trigger moby: while the hero is in the cuboid at pvar +0 and item 0x1D is
   owned, asks once per level for one of two help messages; in the cuboid at pvar +4 it sets
   D_0014275D. It also asks for help message 0xCC8 under further conditions. */
void holostar_help_trigger_update(struct Moby *moby) {
    HelpTriggerVars *vars = moby->pvar;
    u8 state;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        vars->unk_0C = 0;
        moby->state = 1;
    }
    state = moby->state;
    if (state == 1) {
        if (point_in_cuboid(hero_position, vars->cuboid_index, 0)) {
            if (item_owned_1d[0]) {
                if (((struct HeroPosition *)hero_position)->unk_1630 == 0) {
                    if (!(D_001A8738[0] & (state << level_current))) {
                        help_show(0x1053, 0xC2);
                    }
                } else {
                    if (!(D_001A8738[3] & (state << level_current))) {
                        help_show(0x1054, 0xC3);
                    }
                }
            }
        }
        if (point_in_cuboid(hero_position, vars->cuboid_index2, 0)) {
            D_0014275D[0] = 1;
        }
        if (D_00142C48[0] & 0x100) {
            if (item_owned_flags[0xB] == 0) {
                if (game_mode_in_cutscene() == 0) {
                    if (D_001A8370[0] == 0) {
                        help_show(0xCC8, 0x72);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L13_00312838 */
