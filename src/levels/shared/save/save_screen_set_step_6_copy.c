#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_screen_set_step_6_copy.h"

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0x150];
    s32 f164;
    s32 f168;
    u8 pad3[0x10];
    s32 f17C;
} S_142430x;

/* localdecomp:start func_L01_00432158 */
extern S_142430x memory_card_state;
extern s32 save_card_step;

/* Sets `save_card_step` to 6 and resets the two fields at +0x164 and +0x168 of `memory_card_state` to -1. */
void save_screen_set_step_6(void) {
    S_142430x *record = &memory_card_state;
    record->f164 = -1;
    save_card_step = 6;
    record->f168 = -1;
}
/* localdecomp:end func_L01_00432158 */

/* localdecomp:start func_L01_00432180 */
extern S_142430x memory_card_state;
extern s32 save_card_step;

/* Sets `save_card_step` to 6 and resets the two fields at +0x164 and +0x168 of `memory_card_state` to -1. */
void save_screen_set_step_6_copy(void) {
    S_142430x *record = &memory_card_state;
    record->f164 = -1;
    save_card_step = 6;
    record->f168 = -1;
}
/* localdecomp:end func_L01_00432180 */
