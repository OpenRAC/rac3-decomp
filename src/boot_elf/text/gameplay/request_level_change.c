#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/request_level_change.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern struct MemoryCardState memory_card_state[];
extern s32 boot_front_end_done;
extern s32 level_pending;
extern s32 level_current;
extern s32 level_change_source_level;
extern s32 save_screen_flags;
extern void autosave_request(s32, s32);
/* localdecomp:start func_003931D0 */
/* the copy of `request_level_change` */
/* from the US decomp's func_0038E5B8 (rac3-uya-decomp); the types and externs are the file's */
__asm__(".extern D_001D5B74, 4");
__asm__(".extern D_001D9D04, 4");
extern void temp_buffer_flag_clear(void);
/* Requests a change to the given level, after remapping it. A level of -1 also clears some state
   in `memory_card_state` and `save_screen_flags`. With save set, it calls `temp_buffer_flag_clear` and then records the level
   (the current one when the request was 0x18). */
void request_level_change(s32 level, s32 save) {
    s32 requested = level;
    s32 next_level;
    struct MemoryCardState *p;
    level_remap(&requested);
    next_level = requested;
    boot_front_end_done = 1;
    level_change_source_level = level_current;
    level_pending = next_level;
    if (next_level == -1) {
        p = memory_card_state;
        if (p->unk_17C != 0) p->unk_17C = 0;
        if (p->save_slot >= 0) p->save_slot = next_level;
        save_screen_flags &= ~0x200;
    }
    if (save != 0) {
        temp_buffer_flag_clear();
        if (requested != 0x18) autosave_request(0, level_pending);
        else autosave_request(0, level_change_source_level);
    }
}
/* localdecomp:end func_003931D0 */
