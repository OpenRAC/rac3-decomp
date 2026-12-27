#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_take_trouble_flag.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;

/* localdecomp:start func_0039C288 */
extern u8 save_card_trouble;
/* Returns the card trouble flag and clears it. */
u8 save_card_take_trouble_flag(void) {
    u8 trouble = save_card_trouble;
    save_card_trouble = 0;
    return trouble;
}
/* localdecomp:end func_0039C288 */
