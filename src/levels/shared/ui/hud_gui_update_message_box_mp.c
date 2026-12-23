#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006073C8 */
extern void message_box_tick(u8 *);
/* Updates message box i of the GUI. */
void hud_gui_update_message_box_mp(void *hud, s32 index) {
    message_box_tick((u8 *)hud + 17888 + index * 560);
}
/* localdecomp:end func_L39_006073C8 */

/* localdecomp:start func_L39_006073F0 */
extern void front_message_box_draw(u8 *);
/* Draws message box i of the GUI. */
void hud_gui_draw_message_box_mp(u8 *hud, s32 index) {
    front_message_box_draw(hud + (index * 0x230 + 0x45E0));
}
/* localdecomp:end func_L39_006073F0 */
