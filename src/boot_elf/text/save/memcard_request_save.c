#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_request_save.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern u16 save_card_request_slot;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;

/* localdecomp:start func_0039C2D0 */
__asm__(".extern D_001D6308, 2");
extern struct MemoryCardState memory_card_state_0039C2D0[];
extern s32 level_current;
extern s32 memcard_save_clock;
extern u8 map_record_buffers[];
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 level;
} MemcardRequestSaveCardState;

/* Packs the current game into save_buffer and queues a full save of it (request 0x13) to the
   selected save file. The level shown for that file is level, or the current level when level is
   -1. Also refreshes `memcard_save_clock`, probably the clock time of the save. */
void save_card_write_game(s32 save_buffer, s32 level) {
    struct MemoryCardState *card_state = memory_card_state_0039C2D0;
    boot_sce_cd_read_clock(&memcard_save_clock);
    sce_scf_get_local_time_from_rtc(&memcard_save_clock);
    map_mask_store(map_record_buffers + (level_current << 11));
    save_data_build(save_buffer);
    card_state->io_buffer = save_buffer;
    card_state->save_slot = save_card_request_slot;
    card_state->job_card2 = 0;
    if (level == -1) {
        ((MemcardRequestSaveCardState *)((u8 *)card_state + *(s32 *)&save_card_request_slot * 0x1C))->level = level_current;
    } else {
        ((MemcardRequestSaveCardState *)((u8 *)card_state + *(s32 *)&save_card_request_slot * 0x1C))->level = level;
    }
    if (memory_card_state_0039C2D0->timer < 0) {
        memory_card_state_0039C2D0->job_card = 0;
        memory_card_state_0039C2D0->timer = 0x13;
    }
}
/* localdecomp:end func_0039C2D0 */
