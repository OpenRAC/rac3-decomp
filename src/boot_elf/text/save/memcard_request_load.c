#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_request_load.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern struct MemoryCardState memory_card_state;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;

LINKER_REMNANT("asm/boot_elf/remnants", func_0039C298);

/* localdecomp:start func_0039C2A0 */
/* Asks the memory card state machine to load the given save file from the first card: stores the
   number as that card's selected save and queues request 13 unless another request is already
   pending. */
void save_card_read_game(s16 save_file) {
    struct MemoryCardState *card_state = (struct MemoryCardState *)&memory_card_state;
    s32 pending_request = card_state->timer;
    card_state->save_slot = save_file;
    card_state->job_card2 = 0;
    if (pending_request < 0) {
        card_state->job_card = 0;
        card_state->timer = 0xD;
    }
}
/* localdecomp:end func_0039C2A0 */
