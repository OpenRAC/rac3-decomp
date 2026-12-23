#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003A4008 (src/levels/23_holostar_studios_clank/L23_003A4008.c) */
typedef struct { u8 pad0[0x1A84]; s32 x1A84; u8 pad1A88[0x10]; s32 x1A98; } FightHudHeroView;

/* localdecomp:start func_L23_003A2850 */
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern FightHudHeroView hero_us;
extern char D_L23_001DE060_003A2850[];
extern char fight_hud_hero_number_text_us[8];
__asm__(".extern D_L23_001E1370, 8");
extern char fight_hud_linked_number_text_us[8];
__asm__(".extern D_L23_001E1380, 8");
extern char fight_hud_counter_number_text_us[8];
__asm__(".extern D_L23_001E1390, 8");
s32 gui_element_set_flags(s32, s32, s32);
extern f32 fight_hud_state2_opacity_us;
__asm__(".extern D_L23_001DE040, 4");
extern s32 gui_model_set_frame(s32, f32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, s32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

void fight_hud_update_us(u8 *self)
{
    u8 *v = *(u8 **)(self + 0x68);
    u8 *m = moby_array_holostar_us + (*(s32 *)(v + 0xC) << 8);
    u8 *mv = *(u8 **)(m + 0x68);
    f32 f;

    gui_model_set_frame(0x730002, 1.0f - *(f32 *)(v + 0x20));
    libc_sprintf(fight_hud_hero_number_text_us, D_L23_001DE060_003A2850, hero_us.x1A84);
    gui_element_set_text(0x730005, (s32)fight_hud_hero_number_text_us);
    f = 1.0f - (f32)hero_us.x1A98 / 180.0f;
    if (1.0f < f)
        f = 1.0f;
    else if (f < 0.0f)
        f = 0.0f;
    gui_model_set_frame(0x730012, f);
    gui_model_set_frame(0x730007, 1.0f - *(f32 *)(v + 0x24));
    libc_sprintf(fight_hud_linked_number_text_us, D_L23_001DE060_003A2850, (s32)*(f32 *)(mv + 0x30));
    gui_element_set_text(0x73000A, (s32)fight_hud_linked_number_text_us);
    if (m[0x20] == 2)
        func_003BEBF8((f32 *)(v + 0x174), fight_hud_state2_opacity_us, 0.0166666675f);
    else
        func_003BEBF8((f32 *)(v + 0x174), 1.0f, 0.0166666675f);
    gui_element_set_colour(0x730006, func_003894A0(0x1465B7, 0x331465B7, *(f32 *)(v + 0x174)));
    gui_element_set_colour(0x730007, func_003894A0(0x66CCFF, 0x8066CCFF, *(f32 *)(v + 0x174)));
    gui_element_set_colour(0x730008, func_003894A0(0x2299DE, 0x332299DE, *(f32 *)(v + 0x174)));
    gui_element_set_colour(0x730009, func_003894A0(0x66CCFF, 0x8066CCFF, *(f32 *)(v + 0x174)));
    gui_element_set_colour(0x73000A, func_003894A0(0x66CCFF, 0x8066CCFF, *(f32 *)(v + 0x174)));
    libc_sprintf(fight_hud_counter_number_text_us, D_L23_001DE060_003A2850, *(s32 *)(mv + 0x388));
    if (*(s32 *)(mv + 0x388) > 0)
        func_003BEBF8((f32 *)(v + 0x170), 1.0f, 0.0166666675f);
    else
        func_003BEBF8((f32 *)(v + 0x170), 0.0f, 0.0166666675f);
    if (*(f32 *)(v + 0x170) <= 0.0f) {
        gui_element_set_flags(0x73000B, 1, 0);
        gui_element_set_flags(0x73000C, 1, 0);
        gui_element_set_flags(0x73000D, 1, 0);
        gui_element_set_flags(0x73000E, 1, 0);
    } else {
        gui_element_set_colour(0x73000B, func_003894A0(0x1465B7, 0x331465B7, *(f32 *)(v + 0x170)));
        gui_element_set_colour(0x73000C, func_003894A0(0x2299DE, 0x332299DE, *(f32 *)(v + 0x170)));
        gui_element_set_colour(0x73000D, func_003894A0(0x66CCFF, 0x8066CCFF, *(f32 *)(v + 0x170)));
        gui_element_set_colour(0x73000E, func_003894A0(0x66CCFF, 0x8066CCFF, *(f32 *)(v + 0x170)));
        gui_element_set_flags(0x73000B, 1, 1);
        gui_element_set_flags(0x73000C, 1, 1);
        gui_element_set_flags(0x73000D, 1, 1);
        gui_element_set_flags(0x73000E, 1, 1);
    }
    gui_element_set_text(0x73000E, (s32)fight_hud_counter_number_text_us);
}
/* localdecomp:end func_L23_003A2850 */
