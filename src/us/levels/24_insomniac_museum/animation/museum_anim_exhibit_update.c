#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_0032E508 (src/levels/24_insomniac_museum/L24_0032E508.c) */
/* localdecomp:start func_L24_0032DC08 */
__asm__(".extern D_L24_001DF0C0_0032DC08, 4");
extern s32 D_L24_001DF0C0_0032DC08;
extern u8 hero_position_us[];
extern u8 *hero_pad_us;
extern u8 D_L24_001DCBD8_0032DC08[];
extern u8 anim_menu_label_divider_us[];
extern u8 anim_menu_label_red_us[];
extern u8 anim_menu_label_green_us[];
extern u8 anim_menu_label_blue_us[];
extern u8 anim_menu_label_alpha_us[];
extern u8 anim_menu_label_end_color_us[];
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern s32 PulseColor(f32, s32, s32);

typedef struct { s32 cnt; f32 rad; u8 *tgt; s32 pad; u32 col[2]; u8 c0[2]; u8 c1[2]; u8 c2[2]; u8 c3[2]; } MuseumAnimExhibitVars;

/* Steps a selector moby: packs its colours, then while the hero is within range and the pad button
 * is pressed it cycles an animation index; also adds its entries to a museum tweak menu with
 * MuseumTweakMenuAddItem. */
void museum_anim_exhibit_update_us(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
    u8 *t;
    s32 i;
    s32 n;

    switch (obj[0x20]) {
    case 0:
        for (i = 0; i < 2; i++) {
            ((MuseumAnimExhibitVars *)s)->col[i] = (((MuseumAnimExhibitVars *)s)->c3[i] << 24) | (((MuseumAnimExhibitVars *)s)->c2[i] << 16)
                | (((MuseumAnimExhibitVars *)s)->c1[i] << 8) | ((MuseumAnimExhibitVars *)s)->c0[i];
        }
        *(s32 *)s = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (func_00388800(hero_position_us, obj + 0x10) <= *(f32 *)(s + 4)) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                (*(s32 *)s)++;
                if (*(s32 *)s >= (*(u8 **)(obj + 0x24))[0xC]) {
                    *(s32 *)s = 0;
                }
                if (obj[0x43] != *(s32 *)s) {
                    func_003BE4F0(obj, *(s32 *)s, 0, 10);
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            *(u8 **)(s + 8) = tweak_menu_create(obj);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x18, D_L24_001DCBD8_0032DC08, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x18, anim_menu_label_divider_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x18, anim_menu_label_red_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1A, anim_menu_label_green_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1C, anim_menu_label_blue_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1E, anim_menu_label_alpha_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x19, anim_menu_label_end_color_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x19, anim_menu_label_divider_us, 4, -1000, 1000);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x19, anim_menu_label_red_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1B, anim_menu_label_green_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1D, anim_menu_label_blue_us, 2, 0, 0xFF);
            MuseumTweakMenuAddItem(*(u8 **)(s + 8), s + 0x1F, anim_menu_label_alpha_us, 2, 0, 0xFF);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        t = *(u8 **)(s + 8);
        if (t == 0 || *(s16 *)(t + 0xAA) != 0x118A || t[0x20] == 0xFE || t[0x20] == 0xFD) {
            for (i = 0; i < 2; i++) {
                ((MuseumAnimExhibitVars *)s)->col[i] = (((MuseumAnimExhibitVars *)s)->c3[i] << 24) | (((MuseumAnimExhibitVars *)s)->c2[i] << 16)
                | (((MuseumAnimExhibitVars *)s)->c1[i] << 8) | ((MuseumAnimExhibitVars *)s)->c0[i];
            }
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    if (obj[0x31] != 0) {
        n = 10;
        *(s32 *)(obj + 0x78) = PulseColor((f32)(D_L24_001DF0C0_0032DC08 % n) * 6.2831855f / (f32)n - 3.1415927f,
                                                 *(s32 *)(s + 0x10), *(s32 *)(s + 0x14));
    }
}
/* localdecomp:end func_L24_0032DC08 */
