#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B7658 (src/levels/39_multiplayer_menu/L39_006B6A80.c): needs the SN assembler (@ps2as) for its float constants */
extern s32 D_001DDA34_sda;
extern s32 D_001DDA34_sda;
extern s32 mp_memcard_block_us[];
extern s32 D_001DDA34_sda;

/* localdecomp:start func_L39_006B4C30 */
typedef struct ProfileEditorWidgetMethods9 {
    char _p0[0x14];
    void (*f14)(void *, s32);
    char _p1[0x4C];
    s32 (*f64)(void *);
    char _p2[0x5C];
    u8 *(*fC4)(void *);
} ProfileEditorWidgetMethods9;
typedef struct ProfileEditorWidget10 {
    char _p0[0x60];
    ProfileEditorWidgetMethods9 *f60;
} ProfileEditorWidget10;
typedef struct ProfileEditorNameFieldData {
    char _p0[0x110];
    ProfileEditorWidget10 *f110;
    char _p1[0x4];
    ProfileEditorWidget10 *f118;
    ProfileEditorWidget10 *f11C;
} ProfileEditorNameFieldData;

extern s32 mp_memcard_block_us[];
extern s32 D_001DDA34_sda;
__asm__(".extern D_L39_00247A74_006B4C30, 16");
extern s32 *D_L39_00247A74_006B4C30;
extern u8 D_L39_002492B0[];
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);
extern s32 func_0037DF98(s32);
s32 func_00120884(u8 *);
void mp_menu_select_item_us(void *, s32, s32);
s32 mp_profile_editor_highlight_us(void *);
extern void save_slot_screen_set_mode(s32);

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
        mp_menu_message_box(d, func_0037DF98(0x19D), 0, 4, 0, 0.4f);
    } else {
        s1 = arg0->f110->f60->fC4(arg0->f110);
        s3 = arg0->f11C->f60->fC4(arg0->f11C);
        r = arg0->f118->f60->f64(arg0->f118);
        if (func_00120884(s1) == 0) {
            mp_menu_select_item_us(arg0, 0, 0);
            mp_profile_editor_highlight_us(arg0);
            msg = func_0037DF98(0x1B9D);
            mp_menu_message_box(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, 0.6f);
            arg0->f110->f60->f14(arg0->f110, 7);
        } else if (r != 0 && func_00120884(s3) == 0) {
            mp_menu_select_item_us(arg0, 3, 0);
            mp_profile_editor_highlight_us(arg0);
            msg = func_0037DF98(0x1B9E);
            mp_menu_message_box(D_L39_00247A74_006B4C30, (s32)D_L39_002492B0, msg, 4, 0, 0.6f);
            arg0->f11C->f60->f14(arg0->f11C, 7);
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
