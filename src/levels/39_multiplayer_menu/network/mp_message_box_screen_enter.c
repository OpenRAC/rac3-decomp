#include "common.h"
#include "names/levels/level_39.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006979B0.c, which this file was cut from */
extern struct MpMenuManager *mp_menu_manager;

/* localdecomp:start func_L39_006990C0 */
typedef struct S_006990C0_obj S_006990C0_obj;
typedef struct {
    char pad[0x1C];
    void (*unk_1C)(S_006990C0_obj *, s32, s32);
    char pad20[0x4];
    void (*unk_24)(S_006990C0_obj *, void *);
    char pad28[0x40 - 0x28];
    void (*unk_40)(S_006990C0_obj *, s32);
    char pad44[0x4];
    void (*unk_48)(S_006990C0_obj *, s32, s32);
    void (*unk_4C)(S_006990C0_obj *, s32, s32);
} S_006990C0_vt;
struct S_006990C0_obj {
    s32 unk_00;
    s32 unk_04;
    char pad[0x60 - 0x8];
    S_006990C0_vt *unk_60;
};
typedef struct {
    char pad[0x110];
    S_006990C0_obj *unk_110;
    S_006990C0_obj *buttons[6];
} MpMessageBoxScreen;

extern u8 mp_message_box_initial_text[];
s32 mp_menu_slot_push(s32);
void mp_menu_enter(void *);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_menu_select_item(s32, s32, s32);

/*
 * Enters the message box and lights up its first button. Then it highlights the first enabled
 * button of the pairs Yes, OK or Retry, so the safe choice is selected first.
 */
void mp_message_box_screen_enter(MpMessageBoxScreen *menu)
{
    S_006990C0_obj **buttons;
    s32 i;

    mp_menu_slot_push(0x2C0000);
    mp_menu_manager->idle_disabled = 1;
    mp_menu_enter(menu);
    mp_menu_highlight_set(menu, 0, 3, 3, 0.4f, 0.6f, 0.2f, 0.05f, 0.0f, 0.0f);
    menu->unk_110->unk_60->unk_24(menu->unk_110, mp_message_box_initial_text);
    menu->unk_110->unk_60->unk_40(menu->unk_110, 1);
    menu->unk_110->unk_60->unk_1C(menu->unk_110, 1, 0);
    menu->unk_110->unk_60->unk_48(menu->unk_110, 1, 1);
    menu->unk_110->unk_60->unk_4C(menu->unk_110, 0x40, 1);
    buttons = menu->buttons;
    for (i = 5; i >= 0; i--) {
        (*buttons)->unk_60->unk_48(*buttons, 3, 3);
        (*buttons)->unk_60->unk_40(*buttons, 1);
        (*buttons)->unk_60->unk_4C(*buttons, 0x40, 1);
        buttons++;
    }
    if (menu->buttons[1]->unk_04 == 3) {
        mp_menu_select_item((s32)menu, 2, 0);
    }
    if (menu->buttons[3]->unk_04 == 3) {
        mp_menu_select_item((s32)menu, 4, 0);
    }
    if (menu->buttons[5]->unk_04 == 3) {
        mp_menu_select_item((s32)menu, 6, 0);
    }
}
/* localdecomp:end func_L39_006990C0 */
