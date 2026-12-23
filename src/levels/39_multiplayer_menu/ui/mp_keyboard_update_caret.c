#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006ABA80 */
extern void mp_memset(void *, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);

typedef struct KeyboardWidgetMethods KeyboardWidgetMethods;
typedef struct KeyboardWidget {
    u8 pad[0x60];
    KeyboardWidgetMethods *methods;
} KeyboardWidget;
struct KeyboardWidgetMethods {
    u8 pad[0x58];
    s32 (*measureText)(KeyboardWidget *, f32 *);
};

typedef struct KeyboardLengthData {
    u8 pad0[0x114];
    KeyboardWidget *obj;
    u8 pad118[0x1B0];
    u8 buf[0xC8];
    s32 length;
    u8 pad394[4];
    s32 timer;
    u8 pad39C[0x10];
    s32 text;
} KeyboardLengthData;

/* mp_keyboard_update_caret: (screen) Use the measured text bounds and blink timer to position
 * and color the caret. */
void mp_keyboard_update_caret(KeyboardLengthData *screen) {
    f32 bounds[4];
    f32 x;
    f32 y;
    s32 color;

    if (screen->length < 199 && screen->text >= 0) {
        color = 0x8066CCFF;
        if (screen->timer % 37 >= 18) {
            color = 0x66CCFF;
        }
        mp_memset(bounds, 0, 16);
        if (screen->obj->methods->measureText(screen->obj, bounds)) {
            x = bounds[2] + 0.01f;
            y = (bounds[1] + bounds[3]) * 0.5f;
            if (screen->length > 0 && screen->buf[screen->length - 1] == ' ') {
                x += 0.02f;
            }
        } else {
            x = 0.2f;
            y = 0.555f;
        }
        gui_element_set_position(screen->text, x, y);
        gui_element_set_size(screen->text, 0.005f, 0.034f);
        gui_element_set_colour(screen->text, color);
    }
}
/* localdecomp:end func_L39_006ABA80 */
