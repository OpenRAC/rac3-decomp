#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069C738 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
/* mp_rules_frame: (screen) Create the shared frame and highlight elements for extra game
 * options. */
void mp_rules_frame(void *screen)
{
    s32 value[4];
    mp_menu_elements_create(screen, value, value, value, value, value, 0.6f, 0.6f, 1.0f, 1.0f, 1.5f);
}
/* localdecomp:end func_L39_0069C738 */
