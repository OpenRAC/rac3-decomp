#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct HudWidget HudWidget;
typedef struct {
    u8 pad[8];
    void (*fn8)(HudWidget *);
} HudWidgetMethods;
struct HudWidget {
    u8 pad[36];
    HudWidgetMethods *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D23E8 */
extern void hud_message_box_update(void *p, s32 i);
extern s32 level_current[];
extern void quick_select_update(u8 *, s32);
extern void message_box_tick(u8 *);

/* Unless the level number is -2, updates the player's part of the HUD (one player here) and its
   message box, then the message box at +0x4ED0 of the HUD. */
void hud_update(u8 *hud) {
    s32 i;

    if (level_current[0] != -2) {
        for (i = 0; i < 1; i++) {
            quick_select_update(hud + 6304 + i * 2896, i);
            ((void (*)(u8 *, s32))hud_message_box_update)(hud, i);
        }
        message_box_tick(hud + 20176);
    }
}
/* localdecomp:end func_L01_004D23E8 */

/* localdecomp:start func_L01_004D2470 */
extern void message_box_tick(u8 *);
/* Updates player i's message box (0x230 bytes each from +0x4610 of the HUD). */
void hud_message_box_update(void *hud, s32 player) {
    message_box_tick((u8 *)hud + 17936 + player * 560);
}
/* localdecomp:end func_L01_004D2470 */

/* localdecomp:start func_L01_004D2498 */
extern void front_message_box_draw(u8 *);
/* Draws player i's message box (0x230 bytes each from +0x4610 of the HUD). */
void hud_message_box_draw(u8 *hud, s32 player) {
    front_message_box_draw(hud + (player * 0x230 + 0x4610));
}
/* localdecomp:end func_L01_004D2498 */
