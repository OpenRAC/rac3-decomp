#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"

extern s32 text_get_us(s32);
extern void mp_profile_editor_transfer_us(void *, s32);

/* localdecomp:start func_L39_006B5AE0 */
extern s32 mp_memcmp_us(void *, void *, s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 D_001DDA10_sda;
extern s32 D_001DDA04_sda;
extern u8 mp_profile_working_copy_us[];
extern u8 mp_player_profiles_us_l39[];
extern u8 D_L39_00249450_006B5AE0[];
extern s32 mp_first_card_type_us[];

/* Synchronize edits, preview the chosen skin and update the save prompt and password control. */
void mp_profile_editor_refresh_us(struct MpProfileEditorScreen *p) {
    u8 buf[32];
    struct Moby *obj;
    s32 s;

    obj = p->selector;
    D_001DDA10_sda = (*(s32 (**)(void *))(*(u8 **)&obj->anim_flags + 0x8C))(obj);
    mp_profile_editor_transfer_us(p, 1);
    if (mp_memcmp_us(mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0, mp_player_profiles_us_l39 + D_001DDA04_sda * 0x1F0, 0x1F0)) {
        mp_sprintf_us(buf, D_L39_00249450_006B5AE0, text_get_us(0x1256));
        p->unk_2A8 = 1;
    } else {
        mp_sprintf_us(buf, D_L39_00249450_006B5AE0, text_get_us(0x100));
        p->unk_2A8 = 1;
    }
    s = text_get_us(0x1CAB);
    if (mp_first_card_type_us[0] != 2) {
        mp_menu_footer_centre_set(p, s, 0x80404040, 1.0f, 1.0f);
    } else {
        mp_menu_footer_centre_set(p, s, 0x706EC8FF, 1.0f, 1.0f);
    }
    mp_menu_set_footer_right(p, text_get_us(0x100));
    obj = p->item_110;
    (*(void (**)(void *, s32, s32))(*(u8 **)&obj->anim_flags + 0x1C))(obj, 3, 0);
    obj = p->item_118;
    if ((*(s32 (**)(void *))(*(u8 **)&obj->anim_flags + 0x64))(obj) != 0) {
        obj = p->item_11C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&obj->anim_flags + 0x1C))(obj, 3, 0);
    } else {
        obj = p->item_11C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&obj->anim_flags + 0x1C))(obj, 2, 0);
    }
    mp_profile_editor_set_preview_clip(1, 0x123, 0x1CC, 0, 0x1A0);
    obj = p->item_130;
    (*(void (**)(void *, u32))(*(u8 **)&obj->anim_flags + 0x50))(obj, 0x80CCCCCC);
}
/* localdecomp:end func_L39_006B5AE0 */
