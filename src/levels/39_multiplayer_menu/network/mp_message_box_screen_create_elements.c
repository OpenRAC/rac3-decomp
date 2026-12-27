#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00698F78 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

/* Makes the GUI elements of the message box, small or tall. */
void mp_message_box_screen_create_elements(struct MpMessageBoxScreenCreateElementsMenu *menu)
{
    s32 element_ids[4];
    f32 size = menu->shadow_id;

    if (menu->unk_2B4) {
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
