#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L24_0032DC08 */
__asm__(".extern D_L24_001DF0C0_0032DC08, 4");
extern s32 D_L24_001DF0C0_0032DC08;
extern u8 hero_position_us[];
extern struct Pad *hero_pad_us;
extern u8 D_L24_001DCBD8_0032DC08[];
extern u8 anim_menu_label_divider_us[];
extern u8 anim_menu_label_red_us[];
extern u8 anim_menu_label_green_us[];
extern u8 anim_menu_label_blue_us[];
extern u8 anim_menu_label_alpha_us[];
extern u8 anim_menu_label_end_color_us[];
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern s32 PulseColor(f32, s32, s32);

typedef struct {
    /* 0x00 */ s32 cnt;
    /* 0x04 */ f32 rad;
    /* 0x08 */ u8 *tgt;
    /* 0x0C */ s32 pad;
    /* 0x10 */ u32 col[2];
    /* 0x18 */ u8 c0[2];
    /* 0x1A */ u8 c1[2];
    /* 0x1C */ u8 c2[2];
    /* 0x1E */ u8 c3[2];
} MuseumAnimExhibitVars;

/* Steps a selector moby: packs its colours, then while the hero is within range and the pad button
 * is pressed it cycles an animation index; also adds its entries to a museum tweak menu with
 * MuseumTweakMenuAddItem. */
void museum_anim_exhibit_update_us(struct Moby *obj) {
    struct MuseumAnimExhibitVars *s = obj->pvar;
    struct Moby *t;
    s32 i;
    s32 n;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            (&s->col)[i] = ((s->unk_1E)[i] << 24) | ((s->unk_1C)[i] << 16)
                | ((s->unk_1A)[i] << 8) | (s->unk_18)[i];
        }
        s->counter = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (vec_distance_xy_us(hero_position_us, &obj->position) <= s->unk_04) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (hero_pad_us->pressed & 0x10) {
                (s->counter)++;
                if (s->counter >= obj->pclass->seq_count) {
                    s->counter = 0;
                }
                if (obj->cur_seq != s->counter) {
                    moby_anim_blend_us(obj, s->counter, 0, 10);
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            s->menu = tweak_menu_create(obj);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_18, D_L24_001DCBD8_0032DC08, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_18, anim_menu_label_divider_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_18, anim_menu_label_red_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1A, anim_menu_label_green_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1C, anim_menu_label_blue_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1E, anim_menu_label_alpha_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_19, anim_menu_label_end_color_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_19, anim_menu_label_divider_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_19, anim_menu_label_red_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1B, anim_menu_label_green_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1D, anim_menu_label_blue_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(&s->menu->bsphere, s->unk_1F, anim_menu_label_alpha_us, 2, 0, 0xFF);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        t = &s->menu->bsphere;
        if (t == 0 || t->oclass != 0x118A || t->state == 0xFE || t->state == 0xFD) {
            for (i = 0; i < 2; i++) {
                (&s->col)[i] = ((s->unk_1E)[i] << 24) | ((s->unk_1C)[i] << 16)
                | ((s->unk_1A)[i] << 8) | (s->unk_18)[i];
            }
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    if (obj->in_view != 0) {
        n = 10;
        obj->glow_color = PulseColor((f32)(D_L24_001DF0C0_0032DC08 % n) * 6.2831855f / (f32)n - 3.1415927f,
                                                 s->col, s->unk_14);
    }
}
/* localdecomp:end func_L24_0032DC08 */
