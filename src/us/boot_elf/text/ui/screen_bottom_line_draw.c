#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003811E8 (src/boot_elf/text/381080.c): no func_003AB218 call at the end */
/* localdecomp:start func_U_00381228 */
typedef struct { u8 pad[0x84]; s32 f84; } GuiBufferOwner;
extern GuiBufferOwner D_U_00227600;
extern s32 D_U_001D5C78_00381228;
__asm__(".extern D_U_001D5C78_00381228, 16");
extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void *gui_memory_map_construct();

void hud_gui_create_us(void) {
    func_0011A264(D_U_00227600.f84, 0xCD, 0x40000);
    D_U_001D5C78_00381228 = (s32)gui_memory_map_construct(operator_new_placement(0x24F10, D_U_00227600.f84), 0x40000);
}
/* localdecomp:end func_U_00381228 */
