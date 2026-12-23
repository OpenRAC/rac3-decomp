#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_00698F78 (src/levels/39_multiplayer_menu/L39_00698F78.c) */
/* localdecomp:start func_L39_00696868 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

/* Calls `mp_menu_elements_create` with fixed arguments, using scale 1.7 instead of 1.0 when the byte at
 * +0x2B4 is set, and the float at +0x2B0. */
void mp_message_box_screen_create_elements(u8 *arg0)
{
    s32 v[4];

    if (arg0[0x2B4]) {
        mp_menu_elements_create(arg0, v, v, v, v, v, 0.5f, 0.5f, 1.7f, 1.0f, *(f32 *)(arg0 + 0x2B0));
    } else {
        mp_menu_elements_create(arg0, v, v, v, v, v, 0.5f, 0.5f, 1.0f, 1.0f, *(f32 *)(arg0 + 0x2B0));
    }
}
/* localdecomp:end func_L39_00696868 */
