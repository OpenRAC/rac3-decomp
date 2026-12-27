#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L23_003A2850 */
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern struct Hero hero_us;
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
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Per-frame update of the fight HUD: fills the bars and numbers from the hero's and the
   opponent's values, fades the opponent panel, and shows the third counter only while the
   opponent's count at pvars+0x388 is above zero. */
void fight_hud_update_us(struct Moby *self)
{
    struct FightHudVars *v = self->pvar;
    struct Moby *m = moby_array_holostar_us + (v->moby_index << 8);
    struct FightHudL23Vars *mv = m->pvar;
    f32 f;

    gui_model_set_frame(0x730002, 1.0f - v->unk_20);
    libc_sprintf(fight_hud_hero_number_text_us, D_L23_001DE060_003A2850, hero_us.vehicle_health);
    gui_element_set_text(0x730005, (s32)fight_hud_hero_number_text_us);
    f = 1.0f - (f32)hero_us.charge_shot_timer / 180.0f;
    if (1.0f < f)
        f = 1.0f;
    else if (f < 0.0f)
        f = 0.0f;
    gui_model_set_frame(0x730012, f);
    gui_model_set_frame(0x730007, 1.0f - v->unk_24);
    libc_sprintf(fight_hud_linked_number_text_us, D_L23_001DE060_003A2850, (s32)mv->unk_30);
    gui_element_set_text(0x73000A, (s32)fight_hud_linked_number_text_us);
    if (m->state == 2)
        approach_float_us(&v->unk_174, fight_hud_state2_opacity_us, 0.0166666675f);
    else
        approach_float_us(&v->unk_174, 1.0f, 0.0166666675f);
    gui_element_set_colour(0x730006, colour_lerp_us(0x1465B7, 0x331465B7, v->unk_174));
    gui_element_set_colour(0x730007, colour_lerp_us(0x66CCFF, 0x8066CCFF, v->unk_174));
    gui_element_set_colour(0x730008, colour_lerp_us(0x2299DE, 0x332299DE, v->unk_174));
    gui_element_set_colour(0x730009, colour_lerp_us(0x66CCFF, 0x8066CCFF, v->unk_174));
    gui_element_set_colour(0x73000A, colour_lerp_us(0x66CCFF, 0x8066CCFF, v->unk_174));
    libc_sprintf(fight_hud_counter_number_text_us, D_L23_001DE060_003A2850, mv->unk_388);
    if (mv->unk_388 > 0)
        approach_float_us(&v->unk_170, 1.0f, 0.0166666675f);
    else
        approach_float_us(&v->unk_170, 0.0f, 0.0166666675f);
    if (v->unk_170 <= 0.0f) {
        gui_element_set_flags(0x73000B, 1, 0);
        gui_element_set_flags(0x73000C, 1, 0);
        gui_element_set_flags(0x73000D, 1, 0);
        gui_element_set_flags(0x73000E, 1, 0);
    } else {
        gui_element_set_colour(0x73000B, colour_lerp_us(0x1465B7, 0x331465B7, v->unk_170));
        gui_element_set_colour(0x73000C, colour_lerp_us(0x2299DE, 0x332299DE, v->unk_170));
        gui_element_set_colour(0x73000D, colour_lerp_us(0x66CCFF, 0x8066CCFF, v->unk_170));
        gui_element_set_colour(0x73000E, colour_lerp_us(0x66CCFF, 0x8066CCFF, v->unk_170));
        gui_element_set_flags(0x73000B, 1, 1);
        gui_element_set_flags(0x73000C, 1, 1);
        gui_element_set_flags(0x73000D, 1, 1);
        gui_element_set_flags(0x73000E, 1, 1);
    }
    gui_element_set_text(0x73000E, (s32)fight_hud_counter_number_text_us);
}
/* localdecomp:end func_L23_003A2850 */
