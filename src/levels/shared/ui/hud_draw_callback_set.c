#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0041CE48 */
typedef struct {
    /* 0x00 */ s32 a,b;
} HudDrawSlot;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DF0];
    /* 0x24DF0 */ HudDrawSlot rows[4];
} HudDrawSlotTable;
extern HudDrawSlotTable *hud_object;
__asm__(".extern D_L24_001D67C8, 16");
/*
 * Stores the pair (arg, callback) in slot 0 to 3 of the table of the HUD object. Returns 1, or 0
 * when there is no HUD object or the slot number is out of range.
 */
s32 hud_draw_callback_set(s32 arg,s32 callback,u32 slot) {
    HudDrawSlotTable *hud=hud_object;
    if(hud && slot<4) {hud->rows[slot].a=arg;hud->rows[slot].b=callback;return 1;}
    return 0;
}
/* localdecomp:end func_L24_0041CE48 */
