#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/mp_loading_types.h"
#include "structs/mp_match.h"
extern struct MpMatchLoadingScreen D_L39_00352DE0;
extern void select_loading_rows_mp_us(void);


/* localdecomp:start func_L39_00675DC8 */
#include "vu0.h"
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");

/* Marks which of the 11 rows of the match preview are hidden (1 = hidden), depending on the match
   mode and on rules left at their defaults. */
void select_loading_rows_mp_us(void) {
    struct MpMatchSettings *o = mp_match_settings_ptr_us;
    switch (o->mode) {
    case 0: {
        MpPreviewHiddenRows *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (MpPreviewHiddenRows *)&D_L39_00352DE0;
        t->unk_01 = 0;
        t->unk_02 = 1;
        t->unk_03 = t->unk_6A4 == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->options.vehicles[0] != 0;
        t->unk_06 = o->options.nodes != 0;
        t->unk_07 = o->options.base_defenses != 0;
        t->unk_08 = o->options.unlimited_ammo == 0;
        t->unk_09 = o->options.charge_boots == 0;
        t->unk_0A = o->options.spawn_with_weapons == 0;
        break;
    }
    case 1: {
        MpPreviewHiddenRows *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (MpPreviewHiddenRows *)&D_L39_00352DE0;
        t->unk_01 = 0;
        t->unk_02 = 0;
        t->unk_03 = t->unk_6A4 == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->options.vehicles[0] != 0;
        t->unk_06 = o->options.nodes != 0;
        t->unk_07 = o->options.base_defenses == 0;
        t->unk_08 = o->options.unlimited_ammo == 0;
        t->unk_09 = o->options.charge_boots == 0;
        t->unk_0A = o->options.spawn_with_weapons == 0;
        break;
    }
    case 2: {
        MpPreviewHiddenRows *t;
        *(u8 *)&D_L39_00352DE0 = 0;
        t = (MpPreviewHiddenRows *)&D_L39_00352DE0;
        t->unk_01 = 0;
        t->unk_02 = 0;
        t->unk_03 = t->unk_6A4 == 0;
        t->unk_04 = o->player_names != 0;
        t->unk_05 = o->options.vehicles[0] != 0;
        t->unk_06 = o->options.nodes == 0;
        t->unk_07 = o->options.base_defenses == 0;
        t->unk_08 = o->options.unlimited_ammo == 0;
        t->unk_09 = o->options.charge_boots == 0;
        t->unk_0A = o->options.spawn_with_weapons == 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_00675DC8 */
