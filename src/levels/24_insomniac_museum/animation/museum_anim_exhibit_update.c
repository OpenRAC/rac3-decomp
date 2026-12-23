#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0032E508 */
__asm__(".extern D_L24_001DF0C0, 4");
extern s32 frame_counter;
extern u8 hero_position[];
extern u8 *hero_pad;
extern u8 anim_menu_label_start_color[];
extern u8 anim_menu_label_divider[];
extern u8 anim_menu_label_red[];
extern u8 anim_menu_label_green[];
extern u8 anim_menu_label_blue[];
extern u8 anim_menu_label_alpha[];
extern u8 anim_menu_label_end_color[];
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern s32 PulseColor(f32, s32, s32);

typedef struct { s32 sequence; f32 radius; u8 *menu; s32 pad; u32 col[2]; u8 c0[2]; u8 c1[2]; u8 c2[2]; u8 c3[2]; } MuseumAnimExhibitVars;

/* Update of an exhibit whose animations can be stepped through: with the hero within the radius
   at pvars+4, triangle moves on to the class's next animation sequence. It also builds a tweak
   menu for its two pulsing glow colors and glows with them. */
void museum_anim_exhibit_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *menu;
    s32 i;
    s32 period;

    switch (moby[0x20]) {
    case 0:
        for (i = 0; i < 2; i++) {
            ((MuseumAnimExhibitVars *)pvars)->col[i] = (((MuseumAnimExhibitVars *)pvars)->c3[i] << 24) | (((MuseumAnimExhibitVars *)pvars)->c2[i] << 16)
                | (((MuseumAnimExhibitVars *)pvars)->c1[i] << 8) | ((MuseumAnimExhibitVars *)pvars)->c0[i];
        }
        *(s32 *)pvars = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, moby + 0x10) <= *(f32 *)(pvars + 4)) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                (*(s32 *)pvars)++;
                if (*(s32 *)pvars >= (*(u8 **)(moby + 0x24))[0xC]) {
                    *(s32 *)pvars = 0;
                }
                if (moby[0x43] != *(s32 *)pvars) {
                    moby_anim_blend(moby, *(s32 *)pvars, 0, 10);
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            *(u8 **)(pvars + 8) = tweak_menu_create(moby);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x18, anim_menu_label_start_color, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x18, anim_menu_label_divider, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x18, anim_menu_label_red, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1A, anim_menu_label_green, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1C, anim_menu_label_blue, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1E, anim_menu_label_alpha, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x19, anim_menu_label_end_color, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x19, anim_menu_label_divider, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x19, anim_menu_label_red, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1B, anim_menu_label_green, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1D, anim_menu_label_blue, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(pvars + 8), pvars + 0x1F, anim_menu_label_alpha, 2, 0, 0xFF);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        menu = *(u8 **)(pvars + 8);
        if (menu == 0 || *(s16 *)(menu + 0xAA) != 0x118A || menu[0x20] == 0xFE || menu[0x20] == 0xFD) {
            for (i = 0; i < 2; i++) {
                ((MuseumAnimExhibitVars *)pvars)->col[i] = (((MuseumAnimExhibitVars *)pvars)->c3[i] << 24) | (((MuseumAnimExhibitVars *)pvars)->c2[i] << 16)
                | (((MuseumAnimExhibitVars *)pvars)->c1[i] << 8) | ((MuseumAnimExhibitVars *)pvars)->c0[i];
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby[0x31] != 0) {
        period = 8;
        *(s32 *)(moby + 0x78) = PulseColor((f32)(frame_counter % period) * 6.2831855f / (f32)period - 3.1415927f,
                                                 *(s32 *)(pvars + 0x10), *(s32 *)(pvars + 0x14));
    }
}
/* localdecomp:end func_L24_0032E508 */
