#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8278 */
extern void func_L39_00688460(void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32);

/* mp_city_select_frame: (screen) Create the shared frame and highlight elements for City
 * Select. */
void func_L39_006C8278(u8 *screen)
{
    func_L39_00688460(screen, screen + 0x384, screen + 0x390, screen + 0x388, screen + 0x38C, screen + 0x380, 0.5f, 0.5f, 1.0f, 1.0f, 0.1f);
}
/* localdecomp:end func_L39_006C8278 */
