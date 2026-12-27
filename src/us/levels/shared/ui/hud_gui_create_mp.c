#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/globals_ui.h"

extern s32 mp_player_settings_us[];

/* localdecomp:start func_L39_005A7520 */
typedef struct {
    /* 0x00 */ u8 pad0[0x84];
    /* 0x84 */ s32 memory;
} G_005A9338;
extern G_005A9338 D_L39_0025F780_005A7520[];
extern HudGuiCreatePadViewMp D_L39_00225900[];
extern s32 mp_hud_gui_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 current_level_mp_us;
extern void *mp_memset_us(void *, s32, s32);
extern s32 placement_new(s32, s32);
extern s32 gui_memory_map_construct_mp(s32, s32);
extern void func_L01_003EFFC8_005A7520(void);
extern void func_L01_003EFFD0_005A7520(void);
extern void func_L01_00433568_005A7520(void);
extern void func_L01_00433538_005A7520(void);
extern void hud_gui_apply_aspect_mp_us(void);

/*
 * Takes 0x40000 bytes for the multiplayer HUD's GUI, builds its memory map there and sets the text
 * functions of the level.
 */
void mp_hud_gui_init_us(void) {
    s32 base;

    mp_memset_us((void *)D_L39_0025F780_005A7520->memory, 0xCD, 0x40000);
    D_L39_00225900->unk_1A0 = 0;
    D_L39_00225900->unk_1A4 = 0;
    D_L39_00225900->unk_1A8 = 0;
    D_L39_00225900->unk_1AC = 0;
    D_L39_00225900->unk_1B0 = 0;
    D_L39_00225900->unk_1B4 = 0;
    D_L39_00225900->unk_1B8 = 0;
    D_L39_00225900->unk_1BC = 0;
    D_L39_00225900->unk_1C0 = 0;
    D_L39_00225900->unk_1C4 = 0;
    D_L39_00225900->unk_1C8 = 0;
    D_L39_00225900->unk_1CC = 0;
    ((void (*)(s32))hud_gui_apply_aspect_mp_us)(mp_player_settings_us[0]);
    base = gui_memory_map_construct_mp(placement_new(0x24EE0, D_L39_0025F780_005A7520->memory), 0x40000);
    mp_hud_gui_us = base;
    if (current_level_mp_us == 0x1F5) {
        ((struct MpHudGui *) base)->unk_24D9C = (s32) func_L01_003EFFC8_005A7520;
        ((struct MpHudGui *) base)->unk_24DA0 = (s32) func_L01_003EFFD0_005A7520;
    } else {
        ((struct MpHudGui *) base)->unk_24D9C = (s32) func_L01_00433568_005A7520;
        ((struct MpHudGui *) base)->unk_24DA0 = (s32) func_L01_00433538_005A7520;
    }
}
/* localdecomp:end func_L39_005A7520 */
