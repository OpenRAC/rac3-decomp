#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00696868 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

/*
 * Calls `mp_menu_elements_create` with fixed arguments, using scale 1.7 instead of 1.0 when the
 * byte is set, and the float.
 */
void mp_message_box_screen_create_elements_us(struct MpMessageBoxScreenCreateElementsMenu *menu)
{
    s32 v[4];
#ifdef VERSION_ASIA
    if (menu->unk_2B4) {
        if (menu->shadow_id != 0.6f) {
            mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.45f, 1.7f, 1.0f, menu->shadow_id);
        } else {
            mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.5f, 1.7f, 1.0f, menu->shadow_id);
        }
    } else {
        if (menu->shadow_id != 0.6f) {
            mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.45f, 1.0f, 1.0f, menu->shadow_id);
        } else {
            mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.5f, 1.0f, 1.0f, menu->shadow_id);
        }
    }
#else

    if (menu->unk_2B4) {
        mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.5f, 1.7f, 1.0f, menu->shadow_id);
    } else {
        mp_menu_elements_create(menu, v, v, v, v, v, 0.5f, 0.5f, 1.0f, 1.0f, menu->shadow_id);
    }
#endif
}
/* localdecomp:end func_L39_00696868 */
