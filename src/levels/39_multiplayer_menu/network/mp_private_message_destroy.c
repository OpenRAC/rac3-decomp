#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B6650 */
extern u8 mp_private_message_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_private_message_destroy: (screen, flags) Restore the Private Message method table and call
 * the base destructor with the supplied flags. */
void mp_private_message_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_private_message_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006B6650 */

/* localdecomp:start func_L39_006B6678 */
/* Same shape as `mp_two_choice_frame` (task 4); constants from the $gp slots 0x111C..0x112C. */
extern f32 D_001DD9CC_sda;
extern f32 D_001DD9D0_sda;
extern f32 D_001DD9D4_sda;
extern f32 D_001DD9D8_sda;
extern f32 D_001DD9DC_sda;
extern void mp_menu_elements_create(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/* mp_private_message_frame: (screen) Create the shared frame and highlight elements for Private
 * Message. */
void mp_private_message_frame(void *screen)
{
    s32 elementIds[4];
    mp_menu_elements_create(screen, D_001DD9CC_sda, D_001DD9D0_sda, D_001DD9D4_sda, D_001DD9D8_sda, D_001DD9DC_sda, elementIds, elementIds, elementIds, elementIds, elementIds);
}
/* localdecomp:end func_L39_006B6678 */
