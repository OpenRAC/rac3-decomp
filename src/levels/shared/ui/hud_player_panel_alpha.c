#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_player_panel_alpha.h"

/* localdecomp:start func_L01_004D0CB0 */
extern u32 *level_widget_get_color(u8 *);

/* Returns the alpha byte, still in the top 8 bits, of the color of the widget at +0x2BC. */
u32 hud_player_panel_alpha(u8 *panel) {
    return *level_widget_get_color(panel + 700) & 0xFF000000;
}
/* localdecomp:end func_L01_004D0CB0 */
