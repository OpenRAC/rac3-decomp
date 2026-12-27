#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/hero_gear_invalidate.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hero_gear_invalidate();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look_0039C6E0, clank_texture_state_0039C6E0;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
s32 save_checksum(void *, s32);

/* localdecomp:start func_0039F2B8 */
extern s32 D_001D4B60[];
extern s32 wrench_current_look[];
extern s32 clank_texture_state[];
extern u8 D_0016C580[];
/* Sets the words at D_001D4B60 (probably the current armor), `wrench_current_look`, `clank_texture_state` and +0x18
   and +0x30 of D_0016C580 to -1. Called by the memory card code, probably so that equipment is
   applied afresh after a load. */
void hero_gear_invalidate(void)
{
  u8 *base;
 do { base = D_0016C580; D_001D4B60[0] = -1; ((struct MpTransitionState *) base)->first_slot = -1; wrench_current_look[0] = -1; clank_texture_state[0] = -1; } while (0);
  ((struct MpTransitionState *) base)->second_slot = -1;
}
/* localdecomp:end func_0039F2B8 */
