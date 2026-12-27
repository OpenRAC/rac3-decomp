#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"

/* NTSC-U version of `front_end_gui_memory_init`: no func_003AB218 call at the end. */
/* localdecomp:start func_U_00381228 */
extern GuiBufferOwner D_U_00227600;
extern s32 D_U_001D5C78_00381228;
__asm__(".extern D_U_001D5C78_00381228, 16");
extern s32 mem_set_us(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void *gui_memory_map_construct();

/* Takes 0x40000 bytes for the HUD's GUI and builds its memory map there. */
void hud_gui_create_us(void) {
    mem_set_us(D_U_00227600.unk_84, 0xCD, 0x40000);
    D_U_001D5C78_00381228 = (s32)gui_memory_map_construct(operator_new_placement(0x24F10, D_U_00227600.unk_84), 0x40000);
}
/* localdecomp:end func_U_00381228 */
