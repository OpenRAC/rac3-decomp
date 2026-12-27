#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/vector.h"

/* localdecomp:start func_L39_006A77A0 */
typedef struct KeyboardWidgetMethods {
    u8 pad0[0x28];
    void (*unk_28)(void *, f32, f32);
    void (*unk_2C)(void *, f32, f32);
    u8 pad30[0x10];
    void (*unk_40)(void *, s32);
    void (*unk_44)(void *, s32, f32, f32);
    u8 pad48[4];
    void (*unk_4C)(void *, s32, s32);
} KeyboardWidgetMethods;
typedef struct {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ KeyboardWidgetMethods *vt;
} KeyboardWidget;
typedef struct {
    u8 pad0[0x118];
    KeyboardWidget *items[52];
    u8 pad1E8[0x2AA - 0x1E8];
    u8 unk_2AA;
    u8 unk_2AB;
    s32 unk_2AC, unk_2B0, unk_2B4;
    s16 unk_2B8;
} KeyboardShiftData;
__asm__(".extern D_L39_00248B60, 16");
__asm__(".extern D_L39_00248B64, 16");
__asm__(".extern D_L39_00248B68, 16");
__asm__(".extern D_L39_00248B6C, 16");
__asm__(".extern D_L39_00248B70, 16");
__asm__(".extern D_L39_00248B74, 16");
__asm__(".extern D_L39_00248B78, 16");
__asm__(".extern D_L39_00248B7C, 16");
__asm__(".extern D_L39_00248B80, 16");
__asm__(".extern D_L39_00248B84, 16");
__asm__(".extern D_L39_00248B88, 16");
__asm__(".extern D_L39_00248B8C, 16");
extern const f32 mp_keyboard_row0_x_us, mp_keyboard_row1_x_us, mp_keyboard_row2_x_us, mp_keyboard_row3_x_us, mp_keyboard_row0_y_us, mp_keyboard_row1_y_us, mp_keyboard_row2_y_us, mp_keyboard_row3_y_us, mp_keyboard_row0_spacing_us, mp_keyboard_row1_spacing_us, mp_keyboard_row2_spacing_us, mp_keyboard_row3_spacing_us;

extern u8 mp_menu_language_index_us[];
extern u16 mp_keyboard_chars_restricted_us[][5], D_L39_004B0918_2[][5], mp_keyboard_chars_language_2_us[][5], mp_keyboard_chars_language_3_us[][5], mp_keyboard_chars_language_4_us[][5], mp_keyboard_chars_language_5_us[][5];
extern void mp_keyboard_init_encoding(void);
extern void mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_keyboard_set_modifiers(struct MpKeyboardScreen *p, s32 a1, s32 a2);
extern void mp_keyboard_update_labels(void *);
extern void mp_menu_select_item_us(void *, s32, s32);

/* Screen 19 (keyboard). Select the language or restricted character set, place the keys and focus
   the first entry key. */
void mp_keyboard_open_us(struct MpKeyboardScreen *a0)
{
    KeyboardShiftData *p = a0;
    s32 i;

    mp_keyboard_init_encoding();
    if (p->unk_2AB != 0) {
        p->unk_2B4 = 2;
        func_L39_006A65B8_006A77A0(mp_keyboard_chars_restricted_us, 2);
    } else {
        switch (mp_menu_language_index_us[0]) {
        case 2:
            p->unk_2B4 = 3;
            func_L39_006A65B8_006A77A0(mp_keyboard_chars_language_2_us, 3);
            break;
        case 3:
            p->unk_2B4 = 3;
            func_L39_006A65B8_006A77A0(mp_keyboard_chars_language_3_us, 3);
            break;
        case 4:
            p->unk_2B4 = 3;
            func_L39_006A65B8_006A77A0(mp_keyboard_chars_language_4_us, 3);
            break;
        case 5:
            p->unk_2B4 = 4;
            func_L39_006A65B8_006A77A0(mp_keyboard_chars_language_5_us, 4);
            break;
        case 0:
        case 1:
        default:
            p->unk_2B4 = 2;
            func_L39_006A65B8_006A77A0(D_L39_004B0918_2, 2);
            break;
        }
    }
    mp_menu_slot_push(0x340000);
    mp_menu_enter(p);
    {
    Vec4f v[52] = {
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 0.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 4.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 2.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 2.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 2.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 3.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 4.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 5.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 7.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 6.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 7.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 8.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 6.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 5.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 8.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 9.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 0.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 3.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 1.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 4.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 6.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 3.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 1.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 1.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 5.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 0.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 0.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 1.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 2.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 3.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 4.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 5.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 6.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 7.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 8.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 9.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 7.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 8.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row3_x_us + mp_keyboard_row3_spacing_us * 9.0f, mp_keyboard_row3_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 9.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row2_x_us + mp_keyboard_row2_spacing_us * 10.0f, mp_keyboard_row2_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 10.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row1_x_us + mp_keyboard_row1_spacing_us * 11.0f, mp_keyboard_row1_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 10.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { mp_keyboard_row0_x_us + mp_keyboard_row0_spacing_us * 11.0f, mp_keyboard_row0_y_us, 0.055f, 0.055f },
        { 0.155f, mp_keyboard_row3_y_us, 0.112f, 0.055f },
        { 0.143f, mp_keyboard_row2_y_us, 0.09f, 0.055f },
        { 0.837f, mp_keyboard_row3_y_us, 0.132f, 0.055f },
        { 0.85f, mp_keyboard_row2_y_us, 0.105f, 0.055f },
        { 0.859f, mp_keyboard_row0_y_us, 0.09f, 0.055f },
        { 0.0f, 0.0f, 0.05f, 0.05f },
        { 0.0f, 0.0f, 0.05f, 0.05f },
    };

    for (i = 2; i < 0x36; i++) {
        f32 x = v[i - 2].x;
        f32 y = v[i - 2].y;
        f32 z = v[i - 2].z;
        f32 w = v[i - 2].w;
        s32 f;
        p->items[i - 2]->vt->unk_28(p->items[i - 2], x, y);
        p->items[i - 2]->vt->unk_2C(p->items[i - 2], z, w);
        f = i >= 0x2F;
        p->items[i - 2]->vt->unk_40(p->items[i - 2], f);
        p->items[i - 2]->vt->unk_44(p->items[i - 2], f, z, 0.0f);
        p->items[i - 2]->vt->unk_4C(p->items[i - 2], 0x40, 1);
    }
    }
    mp_keyboard_set_modifiers(a0, 1, 0);
    p->unk_2AC = 1;
    p->unk_2B0 = 1;
    p->unk_2AA = 0;
    p->unk_2B8 = 0;
    mp_keyboard_update_labels(p);
    mp_menu_select_item_us(p, 8, 0);
}
/* localdecomp:end func_L39_006A77A0 */
