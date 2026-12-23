#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00698F78 */
/*
 * mp_message_box_screen_create_elements: Creates the panel elements of the message box screen
 * (screen 11, vtable `mp_message_box_screen_vtable`: the text widget at +0x110 and six buttons at +0x114 to
 * +0x128: Yes, No, OK, Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F)
 * (`mp_menu_elements_create`) at the centre, 1.7 wide when the tall flag (+0x2B4) is set and 1.0
 * otherwise, at a vertical position of 0.45 or 0.5 depending on the size parameter (+0x2B0; 0.6
 * is the short box).
 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

void mp_message_box_screen_create_elements(u8 *menu)
{
    s32 element_ids[4];
    f32 size = *(f32 *)(menu + 0x2B0);

    if (menu[0x2B4]) {
        if (size != 0.6f) {
            mp_menu_elements_create(menu, element_ids, element_ids, element_ids, element_ids, element_ids, 0.5f, 0.45f, 1.7f, 1.0f, size);
        } else {
            mp_menu_elements_create(menu, element_ids, element_ids, element_ids, element_ids, element_ids, 0.5f, 0.5f, 1.7f, 1.0f, size);
        }
    } else {
        if (size != 0.6f) {
            mp_menu_elements_create(menu, element_ids, element_ids, element_ids, element_ids, element_ids, 0.5f, 0.45f, 1.0f, 1.0f, size);
        } else {
            mp_menu_elements_create(menu, element_ids, element_ids, element_ids, element_ids, element_ids, 0.5f, 0.5f, 1.0f, 1.0f, size);
        }
    }
}
/* localdecomp:end func_L39_00698F78 */
