#include "common.h"

/* localdecomp:start func_L39_0069E740 */
extern u8 D_L39_0047D310[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_two_choice_destroy: (screen, flags) Restore the two-choice popup method table and call the
 * base destructor with the supplied flags. */
void func_L39_0069E740(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047D310;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_0069E740 */

/* localdecomp:start func_L39_0069E768 */
extern f32 D_001DCCA4_sda;
extern f32 D_001DCCA8_sda;
extern f32 D_001DCCAC_sda;
extern f32 D_001DCCB0_sda;
extern f32 D_001DCCB4_sda;
extern void func_L39_00688460(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/* mp_two_choice_frame: (screen) Create the shared frame and highlight elements for two-choice
 * popup. */
void func_L39_0069E768(void *screen)
{
    s32 elementIds[4];
    func_L39_00688460(screen, D_001DCCA4_sda, D_001DCCA8_sda, D_001DCCAC_sda, D_001DCCB0_sda, D_001DCCB4_sda, elementIds, elementIds, elementIds, elementIds, elementIds);
}
/* localdecomp:end func_L39_0069E768 */

/* localdecomp:start func_L39_0069E7A8 */
extern f32 D_001DCCB8_sda;
extern f32 D_001DCCBC_sda;
extern f32 D_001DCCC0_sda;
extern f32 D_001DCCC4_sda;
extern f32 D_001DCCC8_sda;
extern f32 D_001DCCCC_sda;
extern f32 D_001DCCD0_sda;
extern f32 D_001DCCD4_sda;
extern f32 D_001DCCD8_sda;
void func_L39_0067F100(s32);
void func_L39_0068AAB8(void *);
void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);
void func_L39_00689F00(void *, s32, s32, f32, f32, f32, f32, f32, f32, s32);
void func_L39_0068B2F8(void *, s32, s32);

typedef struct TwoChoiceWidgetMethods TwoChoiceWidgetMethods;
typedef struct TwoChoiceWidget {
    u8 pad[0x60];
    TwoChoiceWidgetMethods *methods;
} TwoChoiceWidget;
struct TwoChoiceWidgetMethods {
    u8 pad[0x1C];
    void (*setState)(TwoChoiceWidget *, s32, s32);
    u8 pad20[0x20];
    void (*setFont)(TwoChoiceWidget *, s32);
    void (*setTextOffset)(TwoChoiceWidget *, s32, f32, f32);
    u8 pad48[4];
    void (*setFlags)(TwoChoiceWidget *, s32, s32);
};

/* mp_two_choice_open: (screen) Screen 41 (two-choice popup). Focus the first action and leave
 * the result at -1 until a choice is made. */
void func_L39_0069E7A8(u8 *screen) {
    TwoChoiceWidget **items;
    s32 i;
    f32 width;
    f32 left;
    f32 right;

    i = 1;
    func_L39_0067F100(0x2E0000);
    items = (TwoChoiceWidget **)(screen + 0x110);
    func_L39_0068AAB8(screen);
    width = D_001DCCC4_sda - D_001DCCC8_sda;
    left = D_001DCCBC_sda + width * 0.0f * 0.5f;
    right = D_001DCCBC_sda + width * 0.5f;
    func_L39_0068A4A8(screen, 0, 1, 0x332299DE, D_001DCCB8_sda, left + D_001DCCCC_sda, right - left, D_001DCCC0_sda - D_001DCCC8_sda);
    func_L39_00689F00(screen, 0, 3, 1.5f, 1.5f, D_001DCCC0_sda - D_001DCCC8_sda, D_001DCCD0_sda, D_001DCCD4_sda, D_001DCCD8_sda, 3);
    do {
        (*items)->methods->setFont(*items, 0);
        (*items)->methods->setFlags(*items, 0x40, 1);
        (*items)->methods->setTextOffset(*items, 1, D_001DCCC0_sda - (D_001DCCC8_sda + D_001DCCC8_sda), 0.0f);
        (*items)->methods->setState(*items, 3, 0);
        items++;
    } while (--i >= 0);
    *(s32 *)(screen + 0x2A8) = -1;
    func_L39_0068B2F8(screen, 0, 0);
}
/* localdecomp:end func_L39_0069E7A8 */

/* localdecomp:start func_L39_0069E920 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_0069E920(void *);

extern void func_L39_0067F168();
/* mp_two_choice_close: (screen) Pop the GUI slot and close the two-choice popup widgets. */
void func_L39_0069E920(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_0069E920 */

/* localdecomp:start func_L39_0069E950 */
__asm__(".extern D_L39_00247914, 16");
extern u8 *D_L39_00247914;
extern s32 D_001A43E8[];
extern f32 D_001DCCDC_sda;
extern f32 D_001DCCB8_sda;
void func_L39_006B7E90(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_L39_00688340(s32, s32, s32);
s32 func_L39_0068AEF8(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

typedef struct TwoChoiceWidgetMethods4 TwoChoiceWidgetMethods4;
typedef struct TwoChoiceWidget3 {
    u8 pad[0x60];
    TwoChoiceWidgetMethods4 *methods;
} TwoChoiceWidget3;
struct TwoChoiceWidgetMethods4 {
    u8 pad[0x30];
    void (*getPosition)(TwoChoiceWidget3 *, s32 *, f32 *);
};

typedef struct TwoChoiceScreen {
    u8 pad0[0x110];
    TwoChoiceWidget3 *items[0x60];
    s32 focus;
    u8 pad294[0x14];
    s32 result;
    u8 monitorCard;
} TwoChoiceScreen;

/* mp_two_choice_input: (screen, event) Accept the highlighted action or return result 3 if the
 * monitored memory card stops being ready. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_0069E950(TwoChoiceScreen *screen, s32 event) {
    s32 x;
    f32 y;
    s32 index;
    s32 arrowMask;

    func_L39_006B7E90(1, 0, 0x190, 0, 0x82);
    if (event == 7) {
        screen->result = screen->focus;
        *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
        return 1;
    }
    if ((u32)(event - 3) < 2) {
        func_L39_00688340(3, 0, 0);
    }
    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }
    if (screen->monitorCard && D_001A43E8[0] != 2) {
        screen->result = 3;
        *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
        return 1;
    }
    index = screen->focus;
    if (index >= 0) {
        TwoChoiceWidget3 *widget = screen->items[index];
        widget->methods->getPosition(widget, &x, &y);
        arrowMask = screen->focus == 0 ? 2 : 0;
        if (screen->focus == 1) {
            arrowMask |= 1;
        }
        func_L39_0068A2D0(screen, arrowMask, 3, 3, D_001DCCB8_sda, y + D_001DCCDC_sda);
    }
    return 0;
}
/* localdecomp:end func_L39_0069E950 */
