#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_004C8A80 */
extern int screen_height_us_l01;
extern float D_L01_001E1224;
extern float D_L01_001E1228;

/* Stores whether the picture is wide and sets the two screen scale factors that go with it. */
void gui_set_aspect_mode_l01_us(int a0)
{
    float value;

    screen_height_us_l01 = a0;
    value = 1.076923f;
    if (a0 == 0)
        value = 1.0f;
    D_L01_001E1224 = value;
    value = 0.9f;
    if (a0 == 0)
        value = 1.0f;
    D_L01_001E1228 = value;
}
/* localdecomp:end func_L01_004C8A80 */
