#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C84E8 */
typedef struct CitySelectWidget CitySelectWidget;
typedef struct {
    u8 pad[0x78];
    s32 (*choiceCount)(CitySelectWidget *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*getSelection)(CitySelectWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(CitySelectWidget *, f32 *, f32 *);
    s32 (*getRowSize)(CitySelectWidget *, f32 *, f32 *);
} CitySelectWidgetMethods;
struct CitySelectWidget { u8 pad[0x60]; CitySelectWidgetMethods *methods; };
typedef struct {
    u8 pad[0x110];
    CitySelectWidget *items[0x60];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 result;
    u8 pad2AC[0x2B8 - 0x2AC];
    s32 cityIds[0x3C];
    s32 mode;
} CitySelectScreen;
__asm__(".extern D_L39_00247914, 16");
extern u8 *D_L39_00247914;
__asm__(".extern D_L39_00249874, 16");
extern f32 D_L39_00249874;
void func_L39_006C89D8(CitySelectScreen *);
void func_L39_006C87E8(CitySelectScreen *);
s32 func_L39_0068AEF8(CitySelectScreen *, s32);
void func_L39_00688340(s32, s32, s32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

/* mp_city_select_input: (screen, event) Refresh the list, draw scroll arrows and return the
 * chosen city id through the screen. Back dismisses without a selection. Return 1 for a handled
 * event, 0 otherwise. */
s32 func_L39_006C84E8(CitySelectScreen *screen, s32 event) {
    f32 x, y, width, height;
    s32 current;
    s32 row;
    s32 choice;
    s32 arrows;
    s32 last;
    s32 cityId;
    CitySelectWidget *list;

    if ((u32)(screen->mode - 2) < 2) {
        func_L39_006C89D8(screen);
    } else {
        func_L39_006C87E8(screen);
    }
    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }
    if (event == 7) {
        if (screen->focus == 1) {
            list = screen->items[1];
            choice = list->methods->getSelection(list);
            if (choice >= 0) {
                cityId = screen->cityIds[choice];
                if (screen->mode == 0 || screen->mode == 3 || screen->mode == 2) *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
                else *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
                screen->result = cityId;
                func_L39_00688340(4, 0, 0);
            }
            return 1;
        }
    } else if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
        return 1;
    } else {
        current = screen->focus;
        if (current == 1) {
            list = screen->items[1];
            list->methods->getRowPosition(list, &x, &y);
            list = screen->items[screen->focus];
            list->methods->getRowSize(list, &width, &height);
            if (x == 0.0f || y == 0.0f) {
                return 0;
            }
            y = y + 0.003f;
            func_L39_00689F00(screen, 0, 3, 3, x + 0.0f, y, D_L39_00249874, height * 0.65f, 0.04f, 1.0f);
            arrows = 3;
            row = screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]);
            last = screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1;
            if (row == 0) {
                arrows = 2;
                if (last == 0) {
                    arrows = 0;
                }
            } else if (row == screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
                arrows = 1;
            }
            func_L39_0068A2D0(screen, arrows, 3, 3, x, y);
            goto end;
        }
    }
    func_L39_0068A2D0(screen, 0, 3, 3, 2.0f, 2.0f);
end:
    return 0;
}
/* localdecomp:end func_L39_006C84E8 */
