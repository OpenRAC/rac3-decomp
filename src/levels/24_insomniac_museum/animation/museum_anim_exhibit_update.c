#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L24_0032E508 */
__asm__(".extern D_L24_001DF0C0, 4");
extern s32 frame_counter;
extern u8 hero_position[];
extern struct Pad *hero_pad;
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

typedef struct {
    /* 0x00 */ s32 sequence;
    /* 0x04 */ f32 radius;
    /* 0x08 */ u8 *menu;
    /* 0x0C */ s32 pad;
    /* 0x10 */ u32 col[2];
    /* 0x18 */ u8 c0[2];
    /* 0x1A */ u8 c1[2];
    /* 0x1C */ u8 c2[2];
    /* 0x1E */ u8 c3[2];
} MuseumAnimExhibitVars;

/* Update of an exhibit whose animations can be stepped through: with the hero within the radius
   at pvars+4, triangle moves on to the class's next animation sequence. It also builds a tweak
   menu for its two pulsing glow colors and glows with them. */
void museum_anim_exhibit_update(struct Moby *moby) {
    struct MuseumAnimExhibitVars *pvars = moby->pvar;
    struct Moby *menu;
    s32 i;
    s32 period;

    switch (moby->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            (&pvars->col)[i] = ((pvars->unk_1E)[i] << 24) | ((pvars->unk_1C)[i] << 16)
                | ((pvars->unk_1A)[i] << 8) | (pvars->unk_18)[i];
        }
        pvars->counter = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, &moby->position) <= pvars->unk_04) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                (pvars->counter)++;
                if (pvars->counter >= moby->pclass->seq_count) {
                    pvars->counter = 0;
                }
                if (moby->cur_seq != pvars->counter) {
                    moby_anim_blend(moby, pvars->counter, 0, 10);
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->menu = tweak_menu_create(moby);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_18, anim_menu_label_start_color, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_18, anim_menu_label_divider, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_18, anim_menu_label_red, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1A, anim_menu_label_green, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1C, anim_menu_label_blue, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1E, anim_menu_label_alpha, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_19, anim_menu_label_end_color, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_19, anim_menu_label_divider, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_19, anim_menu_label_red, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1B, anim_menu_label_green, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1D, anim_menu_label_blue, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&pvars->menu->bsphere, pvars->unk_1F, anim_menu_label_alpha, 2, 0, 0xFF);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        menu = &pvars->menu->bsphere;
        if (menu == 0 || menu->oclass != 0x118A || menu->state == 0xFE || menu->state == 0xFD) {
            for (i = 0; i < 2; i++) {
                (&pvars->col)[i] = ((pvars->unk_1E)[i] << 24) | ((pvars->unk_1C)[i] << 16)
                | ((pvars->unk_1A)[i] << 8) | (pvars->unk_18)[i];
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->in_view != 0) {
        period = 8;
        moby->glow_color = PulseColor((f32)(frame_counter % period) * 6.2831855f / (f32)period - 3.1415927f,
                                                 pvars->col, pvars->unk_14);
    }
}
/* localdecomp:end func_L24_0032E508 */
