#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_card_state_warn_unformatted.h"

/* localdecomp:start func_L39_005A5C38 */
extern s32 card_dialog_state_mp_sda;
extern s32 card_dialog_flags_mp_sda;
extern s32 mp_first_card_type[];
extern s32 card_dialog_state_mp;
extern s32 card_dialog_flags_mp;

/* Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes
   back to the unformatted state. */
void save_card_state_warn_unformatted(void)
{
    s32 flags;
    s32 card_type;

    card_type = mp_first_card_type[0];
    if (2 != card_type) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    flags = card_dialog_flags_mp_sda;
    if (flags & 0x2020) {
        s32 new_flags = flags & ~0x20;
        card_dialog_state_mp = 7;
        card_dialog_flags_mp = new_flags & ~0x2000;
    }
}
/* localdecomp:end func_L39_005A5C38 */
