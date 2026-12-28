#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_answer_no.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_card_clear_answers(void);
extern void save_card_clear_requests(void);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u32 unk_00:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveScreenFlags;
extern SaveScreenFlags save_screen_flags_f;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern s32 save_screen_flags[];
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;

/* localdecomp:start func_0039C3B8 */
/* Sets bit 5 of the flags `save_screen_flags`, probably the memory card menu's request to leave the
   current screen. */
void save_card_answer_no(void) {
    save_screen_flags_f.b5 = 1;
}
/* localdecomp:end func_0039C3B8 */

/* localdecomp:start func_0039C3D0 */
/* Clears bits 1, 2, 3, 4 and 12 of the memory card menu flags `save_screen_flags`. */
void save_card_clear_requests(void) {
    save_screen_flags_f.b1 = 0;
    save_screen_flags_f.b2 = 0;
    save_screen_flags_f.b12 = 0;
    save_screen_flags_f.b3 = 0;
    save_screen_flags_f.b4 = 0;
}
/* localdecomp:end func_0039C3D0 */

/* localdecomp:start func_0039C408 */
/* Clears bits 5 and 13 of the memory card menu flags `save_screen_flags`. */
void save_card_clear_answers(void) {
    save_screen_flags_f.b5 = 0;
    save_screen_flags_f.b13 = 0;
}
/* localdecomp:end func_0039C408 */

/* localdecomp:start func_0039C428 */
/* Returns bit 6 of the memory card menu flags `save_screen_flags` as 0 or 1. */
s32 save_card_message_active(void) {
    return (save_screen_flags[0] >> 6) & 1;
}
/* localdecomp:end func_0039C428 */

/* localdecomp:start func_0039C440 */
/* Clears bit 6 of the memory card menu flags `save_screen_flags`. */
void save_card_dismiss_message(void) {
    save_screen_flags_f.b6 = 0;
}
/* localdecomp:end func_0039C440 */
