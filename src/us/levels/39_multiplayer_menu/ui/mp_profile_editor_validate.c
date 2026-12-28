#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_widgets.h"

/*
 * NTSC-U version of `mp_profile_editor_validate` in
 * src/levels/39_multiplayer_menu/ui/mp_profile_editor_close.c: needs the SN assembler (@ps2as) for
 * its float constants.
 */
extern s32 D_001DDA34_sda;
extern s32 mp_memcard_block_us[];

/* localdecomp:start func_L39_006B4C30 */
typedef struct ProfileEditorNameFieldData {
    char _p0[0x110];
    struct MpWidget *name_field;
    char _p1[0x4];
    struct MpWidget *password_toggle;
    struct MpWidget *password_field;
} ProfileEditorNameFieldData;

__asm__(".extern D_L39_00247A74_006B4C30, 16");
extern s32 *D_L39_00247A74_006B4C30;
extern u8 D_L39_002492B0[];
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);
extern s32 text_get_us(s32);
s32 mp_strlen_us(u8 *);
void mp_menu_select_item_us(void *, s32, s32);
s32 mp_profile_editor_highlight_us(void *);
extern void save_slot_screen_set_mode(s32);

/* Check storage, name and optional password. Return 1 when ready to save or 0 after prompting for
   corrections. */
s32 mp_profile_editor_validate_us(ProfileEditorNameFieldData *arg0) {
    s32 ret = 0;
    u8 *s1;
    u8 *s3;
    s32 r;
    s32 msg;

    if (mp_memcard_block_us[2] != 2) {
        s32 *d;
        level_sound_play_now(5, 0, 0);
        d = D_L39_00247A74_006B4C30;
        mp_menu_message_box(d, text_get_us(BY_VERSION(0x19D, 0x19D, 0x19E)), 0, 4, 0, BY_VERSION(0.4f, 0.4f, 0.0f));
    } else {
        s1 = arg0->name_field->vtable->get_text(arg0->name_field);
        s3 = arg0->password_field->vtable->get_text(arg0->password_field);
        r = arg0->password_toggle->vtable->is_on(arg0->password_toggle);
        if (mp_strlen_us(s1) == 0) {
            mp_menu_select_item_us(arg0, 0, 0);
            mp_profile_editor_highlight_us(arg0);
            msg = text_get_us(0x1B9D);
            mp_menu_message_box(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, BY_VERSION(0.6f, 0.6f, 0.0f));
            arg0->name_field->vtable->input(arg0->name_field, 7);
        } else if (r != 0 && mp_strlen_us(s3) == 0) {
            mp_menu_select_item_us(arg0, 3, 0);
            mp_profile_editor_highlight_us(arg0);
            msg = text_get_us(0x1B9E);
            mp_menu_message_box(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, BY_VERSION(0.6f, 0.6f, 0.0f));
            arg0->password_field->vtable->input(arg0->password_field, 7);
        } else {
            ret = 1;
            level_sound_play_now(4, 0, 0);
            D_001DDA34_sda = 6;
            save_slot_screen_set_mode(10);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_006B4C30 */
