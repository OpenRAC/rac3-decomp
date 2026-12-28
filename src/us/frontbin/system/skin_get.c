#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"


/* localdecomp:start func_U_0037D1A8 */
typedef struct {
    u8 pad[0x84];
    void *buffer;
} GuiBufferOwner;

extern GuiBufferOwner D_U_00227600;

extern void *mem_set_us(void *dest, s32 value, u32 size);
extern void *operator_new_placement(u32 size, void *buffer);
extern void *gui_memory_map_construct(void *object, u32 size);

/* Takes 0x40000 bytes for the HUD's GUI and builds its memory map there. */
void hud_gui_create_us(void)
{
    void *object;

    mem_set_us(D_U_00227600.buffer, 0xCD, 0x40000);
    object = operator_new_placement(0x24F10, D_U_00227600.buffer);
    *(void **)LEVEL_ADDRESS(0x001D5C78) = gui_memory_map_construct(object, 0x40000);
}
/* localdecomp:end func_U_0037D1A8 */
