#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006AB300 */
/* best: 79 diff with --mode N --as ps2as (file flags differ in float-literal mode only, like
 * `mp_local_create_open` in the same file). Control flow and instruction sequence match; what is left
 * is register allocation only: retail has best=$s1, i=$s2 (mine swapped) and ddx=$f2, ddy=$f3
 * (mine swapped). Tried: declaration order, ddx/ddy statement order, block-scoped ddx/ddy (worse),
 * an items pointer local (worse). The dy<0 / dy>0 / else-continue shape of pass 2 was what fixed
 * the branch layout. */
typedef struct KeyboardWidgetMethods {
    char _p0[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
} KeyboardWidgetMethods;
typedef struct KeyboardWidget {
    char _p0[0x60];
    KeyboardWidgetMethods *methods;
} KeyboardWidget;
typedef struct KeyboardScreen {
    char _p0[0x110];
    KeyboardWidget *items[52];
    char _p1e0[0x290 - 0x1E0];
    s32 focus;
} KeyboardScreen;
extern s32 mp_menu_select_item(void *, s32, s32);

/* mp_keyboard_move: (screen, dx, dy) Find the nearest key in the requested direction and move
 * the focus there. */
void mp_keyboard_move(KeyboardScreen *screen, s32 dx, s32 dy)
{
    f32 focus_x, focus_y, x, y, x2, y2;
    f32 ddy, ddx;
    f32 ddy2, ddx2;
    f32 best_x, best_y;
    s32 nearest, i;
    s32 j;

    if ((u32)(screen->focus - 2) >= 50) {
        mp_menu_select_item(screen, 8, 0);
        return;
    }
    if (screen->focus == 0x12 && dx < 0) {
        mp_menu_select_item(screen, 0x1C, 0);
        return;
    }
    nearest = screen->focus;

    screen->items[nearest]->methods->getPosition(screen->items[nearest], &focus_x, &focus_y);
    best_y = 1.0f;
    best_x = 1.0f;
    for (i = 2; i < 52; i++) {
        if (i == screen->focus) {
            continue;
        }
        screen->items[i]->methods->getPosition(screen->items[i], &x, &y);
        ddx = x - focus_x;
        ddy = y - focus_y;
        if (dx < 0) {
            if (-ddy <= best_y && ddy < 0.0f) {
                if (__builtin_fabsf(ddx) < best_x || -ddy < best_y) {
                    best_x = __builtin_fabsf(ddx);
                    best_y = -ddy;
                    nearest = i;
                }
            }
        } else if (dx > 0) {
            if (ddy <= best_y && 0.0f < ddy) {
                if (__builtin_fabsf(ddx) < best_x || ddy < best_y) {
                    best_x = __builtin_fabsf(ddx);
                    best_y = ddy;
                    nearest = i;
                }
            }
        } else if (dy < 0) {
            if (-ddx < best_x && ddx < 0.0f && __builtin_fabsf(ddy) < 0.001f) {
                best_x = -ddx;
                best_y = ddy;
                nearest = i;
            }
        } else if (dy > 0) {
            if (ddx < best_x && 0.0f < ddx && __builtin_fabsf(ddy) < 0.001f) {
                best_x = ddx;
                best_y = ddy;
                nearest = i;
            }
        }
    }
    if (nearest == screen->focus) {
        best_y = 0.0f;
        best_x = 0.0f;
        for (j = 2; j < 52; j++) {
            if (j == screen->focus) {
                continue;
            }
            screen->items[j]->methods->getPosition(screen->items[j], &x2, &y2);
            ddx2 = x2 - focus_x;
            ddy2 = y2;
            ddy2 -= focus_y;
            if (dx < 0) {
                if (best_y <= ddy2) {
                    if (__builtin_fabsf(ddx2) < best_x || best_y < ddy2) {
                        best_x = __builtin_fabsf(ddx2);
                        best_y = ddy2;
                        nearest = j;
                    }
                }
            } else if (dx > 0) {
                if (best_y <= -ddy2) {
                    if (__builtin_fabsf(ddx2) < best_x || best_y < -ddy2) {
                        best_x = __builtin_fabsf(ddx2);
                        best_y = ddy2;
                        nearest = j;
                    }
                }
            } else {
                if (dy < 0) {
                } else if (dy > 0) {
                    ddx2 = -ddx2;
                } else {
                    continue;
                }
                if (best_x < ddx2 && __builtin_fabsf(ddy2) < 0.001f) {
                    best_x = ddx2;
                    best_y = ddy2;
                    nearest = j;
                }
            }
        }
    }
    mp_menu_select_item(screen, nearest, 0);
}
/* localdecomp:end func_L39_006AB300 */
