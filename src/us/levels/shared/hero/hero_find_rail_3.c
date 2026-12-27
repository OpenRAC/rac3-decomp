#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_004E8770 */
extern struct Hero hero_us;

/* For item ids 0x13, 0x27, 0x3F and 0x97 only, sets two fields in the hero state (0x287C to 3 and
 * 0x1FC to 0x46); does nothing for other items. */
void hero_item_layer_trigger_us(s32 item) {
    struct Hero *state;
    switch (item) {
    case 0x13:
    case 0x27:
    case 0x3F:
    case 0x97:
        state = &hero_us;
        state->unk_287C = 3;
        state->unk_1FC = 0x46;
        break;
    }
}
/* localdecomp:end func_L01_004E8770 */
