#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *gui_manager_init();
/* --- end of declarations from other files --- */

void fill_words(void *, s32, s32);
extern CardScreenRecheckGuiManager gui_manager[];
extern u8 gui_manager_static_data[];
/* localdecomp:start func_003E6FC0 */
/* Initializes the GUI manager: points it at its static data block, clears the context table,
   heap slots, object table and both callback lists, and returns the manager. */
void *gui_manager_init() {
    gui_manager->unk_04 = gui_manager_static_data;
    fill_words(gui_manager_static_data + 0x18, 0, 8);
    fill_words(gui_manager->unk_04, 0, 0x14);
    fill_words(gui_manager->unk_04 + 0x20, 0, 0x30);
    fill_words(gui_manager->unk_04 + 0x50, 0, 0x10);
    fill_words(gui_manager->unk_04 + 0x64, 0, 0x10);
    (((struct GuiManagerRecord *)gui_manager->unk_04)->unk_60) = 0;
    (((struct GuiManagerRecord *)gui_manager->unk_04)->unk_74) = 0;
    (((struct GuiManagerRecord *)gui_manager->unk_04)->unk_14) = 0;
    return gui_manager;
}
/* localdecomp:end func_003E6FC0 */
