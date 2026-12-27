#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_gui_create_mp.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005A9310 */
void gui_set_aspect_mode(s32);
extern s32 mp_player_settings[];

/* Sets the GUI aspect scaling flag from the first word of `mp_player_settings` (probably the PAL video
   flag). */
void hud_gui_apply_aspect_mp(void) {
    gui_set_aspect_mode(mp_player_settings[0] != 0);
}
/* localdecomp:end func_L39_005A9310 */

/* localdecomp:start func_L39_005A9338 */
extern struct MemorySlotsMp memory_slots_mp[];
extern HudGuiCreatePadViewMp mp_controllers[];
extern s32 mp_hud_gui;
__asm__(".extern D_L39_002412DC, 16");
extern s32 current_level_mp;
extern void *mp_memset(void *, s32, s32);
extern s32 placement_new(s32, s32);
extern void *gui_memory_map_construct_mp(s32, s32);
extern void func_L01_003F1F08_005A9338(void);
extern void func_L01_003F1F10_005A9338(void);
extern void hud_panel_draw(void);
extern void hud_panel_update(void);
extern void hud_gui_apply_aspect_mp(void);

/* Creates the interface object: clears pad 0's button words, applies the GUI aspect flag,
   allocates and constructs the 0x24EE0-byte object and installs its two main hooks (a different
   pair when `current_level_mp` is 0x1F5). */
void hud_gui_create_mp(void) {
    s32 ui;

    mp_memset((void *)memory_slots_mp->memory, 0xCD, 0x40000);
    mp_controllers->unk_1A0 = 0;
    mp_controllers->unk_1A4 = 0;
    mp_controllers->unk_1A8 = 0;
    mp_controllers->unk_1AC = 0;
    mp_controllers->unk_1B0 = 0;
    mp_controllers->unk_1B4 = 0;
    mp_controllers->unk_1B8 = 0;
    mp_controllers->unk_1BC = 0;
    mp_controllers->unk_1C0 = 0;
    mp_controllers->unk_1C4 = 0;
    mp_controllers->unk_1C8 = 0;
    mp_controllers->unk_1CC = 0;
    ((void (*)(s32))hud_gui_apply_aspect_mp)(mp_player_settings[0]);
    ui = gui_memory_map_construct_mp(placement_new(0x24EE0, memory_slots_mp->memory), 0x40000);
    mp_hud_gui = ui;
    if (current_level_mp == 0x1F5) {
        ((struct MpHudGui *) ui)->unk_24D9C = (s32) func_L01_003F1F08_005A9338;
        ((struct MpHudGui *) ui)->unk_24DA0 = (s32) func_L01_003F1F10_005A9338;
    } else {
        ((struct MpHudGui *) ui)->unk_24D9C = (s32) hud_panel_draw;
        ((struct MpHudGui *) ui)->unk_24DA0 = (s32) hud_panel_update;
    }
}
/* localdecomp:end func_L39_005A9338 */
