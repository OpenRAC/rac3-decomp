#include "common.h"

typedef struct { char pad[0x70]; char *f70; } T;

/* localdecomp:start func_L39_006A1FF8 */
__asm__(".extern D_L39_0024D760, 16");
extern void func_L39_0067F168();
extern void func_L39_0068ADC8(void *p);
extern T *D_L39_0024D760;

/* mp_find_game_close: (screen) Clear the game list flag before popping the GUI slot and closing
 * the screen. */
void func_L39_006A1FF8(void *screen) {
    D_L39_0024D760->f70[0x10] = 0;
    func_L39_0067F168();
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006A1FF8 */

/* localdecomp:start func_L39_006A2038 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(FindGameWidget *, s32, s32);
    u8 pad20[0xB4 - 0x20];
    void (*clearText)(FindGameWidget *);
    void (*setEditText)(FindGameWidget *, s32);
} FindGameWidgetMethods;
struct FindGameWidget { u8 pad[0x60]; FindGameWidgetMethods *methods; };
typedef struct {
    u8 pad0[0x110];
    FindGameWidget *items[13];
    u8 pad144[0x2B4 - 0x144];
    s32 skill;
} FindGameScreen;
extern s32 func_00381FF0(s32);

/* mp_find_game_show_skill: (screen) Light the first zero to four markers according to the
 * selected skill threshold. */
void func_L39_006A2038(FindGameScreen *screen) {
    s32 i;
    if (screen->skill > 0) {
        screen->items[3]->methods->clearText(screen->items[3]);
    } else {
        screen->items[3]->methods->setEditText(screen->items[3], func_00381FF0(0xFBF));
    }
    for (i = 0; i < 4; i++) {
        if (screen->skill < i + 1) {
            FindGameWidget *widget = screen->items[i + 9];
            widget->methods->setState(widget, 0, 0);
        } else {
            FindGameWidget *widget = screen->items[i + 9];
            widget->methods->setState(widget, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A2038 */

/* localdecomp:start func_L39_006A2138 */
void func_L39_006CC8F0(void *, s32, s32, s32);
/* mp_find_game_select_filters: (screen, preset, location) Switch between the three saved
 * filters and seed field 13 with the city or clan id. */
void func_L39_006A2138(u8 *screen, long preset, s32 location) {
    void *filters;
    if (preset == 0) {
        filters = screen + 0x10C4;
        *(void **)(screen + 0x1640) = filters;
        *(s32 *)(screen + 0x2AC) = location;
        func_L39_006CC8F0(filters, 0xD, 2, location);
    } else if (preset == 1) {
        filters = screen + 0x1298;
        *(void **)(screen + 0x1640) = filters;
        *(s32 *)(screen + 0x2AC) = location;
        func_L39_006CC8F0(filters, 0xD, 2, location);
    } else if (preset == 2) {
        filters = screen + 0x146C;
        *(void **)(screen + 0x1640) = filters;
        *(s32 *)(screen + 0x2AC) = location;
        func_L39_006CC8F0(filters, 0xD, 2, location);
    }
}
/* localdecomp:end func_L39_006A2138 */
