#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/savegame_reset_to_new_game.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];

/* localdecomp:start func_0039C6E0 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
} NewGameShipReset;
extern struct DiscToc disc_toc;
extern struct MemoryCardState memory_card_state_0039C6E0;
extern NewGameShipReset D_16C580_0039C6E0;
extern u8 display_is_50hz[];
extern s32 level_current;
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void temp_buffer_get();
extern s32 disc_read_update();
extern s32 disc_read();
extern void copy_memory_aligned();
extern void save_data_restore();

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} SavegameResetToNewGameDiscData;

/* Resets progress for a new game: reads the initial save image from disc and unpacks it, keeping
   the 0xBC bytes at `display_is_50hz` (probably the player's settings). Then sets the current level to
   1 and clears assorted state. */
void game_reset_to_new(void) {
    u8 kept_settings[0xBC];
    u8 *disc_data;
    struct SaveRecord *initial_save;
    temp_buffer_get(disc_toc.unk_664 << 11, &disc_data);
    disc_read_update(1);
    disc_read(disc_data, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
    initial_save = disc_data + ((SavegameResetToNewGameDiscData *)disc_data)->unk_10;
    copy_memory_aligned(kept_settings, display_is_50hz, 0xBC);
    save_data_restore(initial_save);
    copy_memory_aligned(display_is_50hz, kept_settings, 0xBC);
    level_current = 1;
    if (memory_card_state_0039C6E0.unk_17C != 0) memory_card_state_0039C6E0.unk_17C = 0;
    if (memory_card_state_0039C6E0.save_slot >= 0) memory_card_state_0039C6E0.save_slot = -1;
    save_screen_flags_0039C6E0 &= ~0x200;
    D_001D4B60_0039C6E0 = -1;
    wrench_current_look = -1;
    clank_texture_state = -1;
    D_16C580_0039C6E0.unk_30 = -1;
    D_16C580_0039C6E0.unk_18 = -1;
}
/* localdecomp:end func_0039C6E0 */
