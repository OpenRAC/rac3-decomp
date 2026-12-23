#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A8D48 */
extern s32 hud_object;
typedef struct { s32 a; s32 b; } GePair_L39;
typedef struct { u8 pad[0x24DE0]; GePair_L39 e[3]; } GeBig_L39;
/* Registers a pair of callbacks in slot i (0-2) of the interface object's second callback table
   (+0x24DE0). Returns 1 on success, 0 without the object or for a bad slot. */
s32 hud_gui_set_hook_mp(s32 update_fn, s32 draw_fn, u32 slot) {
    GeBig_L39 *ui = (GeBig_L39 *)hud_object;
    if (ui != 0 && slot < 3) {
        ui->e[slot].a = update_fn;
        ui->e[slot].b = draw_fn;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005A8D48 */

/* localdecomp:start func_L39_005A8D90 */
extern s32 hud_object;
__asm__(".extern D_L01_001D67C8, 4");

typedef struct { s32 a; s32 b; } P8_L39;
typedef struct { u8 pad[0x24DE0]; P8_L39 arr[3]; } Big_L39;

/* Clears callback slot i (0-2) in the interface object's second table (+0x24DE0). */
void hud_gui_clear_hook_mp(u32 slot) {
    if (slot < 3) {
        Big_L39 *ui = (Big_L39 *)hud_object;
        ui->arr[slot].a = 0;
        ui->arr[slot].b = 0;
    }
}
/* localdecomp:end func_L39_005A8D90 */
