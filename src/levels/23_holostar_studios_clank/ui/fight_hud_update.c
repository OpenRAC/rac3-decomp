#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L23_003A4008 */
extern u8 *moby_array;
__asm__(".extern D_L23_001DF15C, 16");
extern struct Hero hero;
extern char fight_hud_number_format[];
extern char fight_hud_hero_text[8];
__asm__(".extern D_L23_001E12F0, 8");
extern char fight_hud_opponent_text[8];
__asm__(".extern D_L23_001E1300, 8");
extern char fight_hud_counter_text[8];
__asm__(".extern D_L23_001E1310, 8");
s32 gui_element_set_flags(s32, s32, s32);
extern f32 fight_hud_defeated_fade_target;
__asm__(".extern D_L23_001DE000, 4");
extern s32 gui_model_set_frame(s32, f32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Per-frame update of the fight HUD: fills the bars and numbers from the hero's and the
   opponent's values, fades the opponent panel, and shows the third counter only while the
   opponent's count at pvars+0x388 is above zero. */
void fight_hud_update(struct Moby *controller)
{
    struct FightHudVars *vars = controller->pvar;
    struct Moby *opponent = moby_array + (vars->moby_index << 8);
    struct FightHudL23Vars *opponent_vars = opponent->pvar;
    f32 fill;

    gui_model_set_frame(0x730002, 1.0f - vars->unk_20);
    libc_sprintf(fight_hud_hero_text, fight_hud_number_format, hero.vehicle_health);
    gui_element_set_text(0x730005, (s32)fight_hud_hero_text);
    fill = 1.0f - (f32)hero.charge_shot_timer / 150.0f;
    if (1.0f < fill)
        fill = 1.0f;
    else if (fill < 0.0f)
        fill = 0.0f;
    gui_model_set_frame(0x730012, fill);
    gui_model_set_frame(0x730007, 1.0f - vars->unk_24);
    libc_sprintf(fight_hud_opponent_text, fight_hud_number_format, (s32)opponent_vars->unk_30);
    gui_element_set_text(0x73000A, (s32)fight_hud_opponent_text);
    if (opponent->state == 2)
        approach_float(&vars->unk_174, fight_hud_defeated_fade_target, 0.01986755f);
    else
        approach_float(&vars->unk_174, 1.0f, 0.01986755f);
    gui_element_set_colour(0x730006, colour_lerp(0x1465B7, 0x331465B7, vars->unk_174));
    gui_element_set_colour(0x730007, colour_lerp(0x66CCFF, 0x8066CCFF, vars->unk_174));
    gui_element_set_colour(0x730008, colour_lerp(0x2299DE, 0x332299DE, vars->unk_174));
    gui_element_set_colour(0x730009, colour_lerp(0x66CCFF, 0x8066CCFF, vars->unk_174));
    gui_element_set_colour(0x73000A, colour_lerp(0x66CCFF, 0x8066CCFF, vars->unk_174));
    libc_sprintf(fight_hud_counter_text, fight_hud_number_format, opponent_vars->unk_388);
    if (opponent_vars->unk_388 > 0)
        approach_float(&vars->unk_170, 1.0f, 0.01986755f);
    else
        approach_float(&vars->unk_170, 0.0f, 0.01986755f);
    if (vars->unk_170 <= 0.0f) {
        gui_element_set_flags(0x73000B, 1, 0);
        gui_element_set_flags(0x73000C, 1, 0);
        gui_element_set_flags(0x73000D, 1, 0);
        gui_element_set_flags(0x73000E, 1, 0);
    } else {
        gui_element_set_colour(0x73000B, colour_lerp(0x1465B7, 0x331465B7, vars->unk_170));
        gui_element_set_colour(0x73000C, colour_lerp(0x2299DE, 0x332299DE, vars->unk_170));
        gui_element_set_colour(0x73000D, colour_lerp(0x66CCFF, 0x8066CCFF, vars->unk_170));
        gui_element_set_colour(0x73000E, colour_lerp(0x66CCFF, 0x8066CCFF, vars->unk_170));
        gui_element_set_flags(0x73000B, 1, 1);
        gui_element_set_flags(0x73000C, 1, 1);
        gui_element_set_flags(0x73000D, 1, 1);
        gui_element_set_flags(0x73000E, 1, 1);
    }
    gui_element_set_text(0x73000E, (s32)fight_hud_counter_text);
}
/* localdecomp:end func_L23_003A4008 */
