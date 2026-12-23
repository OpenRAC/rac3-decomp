#include "common.h"

/* localdecomp:start func_L39_006AC1A0 */
typedef struct LocalCreateWidgetMethods {
    char _p0[0x40];
    void (*setFont)(void *, s32);
    char _p44[0x8];
    void (*setFlags)(void *, s32, s32);
} LocalCreateWidgetMethods;
typedef struct LocalCreateWidget {
    char _p0[0x60];
    LocalCreateWidgetMethods *methods;
} LocalCreateWidget;
typedef struct LocalCreateItemsData {
    char _p0[0x110];
    LocalCreateWidget *items[5];
    LocalCreateWidget *mapPreview;
    LocalCreateWidget *mapDetail;
} LocalCreateItemsData;
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern void func_L39_006ACC60(void *);

/* mp_local_create_open: (screen) Screen 21 (local Create Game). Lay out the five actions and
 * synchronize the map previews and mode choices. */
void func_L39_006AC1A0(LocalCreateItemsData *screen)
{
    s32 i;
    LocalCreateWidget *widget;

    f32 left_x, right_x, right_width, bar_width;

    func_L39_0067F100(0x360000);
    left_x = 0.293f;
    right_x = 0.708f;
    func_L39_0068A9B8(0);
    right_width = 0.405f;
    bar_width = 0.39f;
    func_L39_00689BD8(screen, func_00381FF0(0xFE5));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689E58(screen, func_00381FF0(0x132B), 0x706EC8FF, 1.0f, 1.0f);
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_0068A6D0(screen, 0, left_x, 0.5f, 0.41f, 0.725f, 0x332299DE);
    func_L39_0068A6D0(screen, 1, right_x, 0.266f, right_width, 0.255f, 0x332299DE);
    func_L39_0068A6D0(screen, 2, right_x, 0.631f, right_width, 0.461f, 0x332299DE);
    func_L39_0068A4A8(screen, 0, 9, left_x, 0.19685711f, 0.050357163f, bar_width, 0x332299DE);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, bar_width, 0.035f, 0.041f, 0.1f);
    func_L39_0068AAB8(screen);
    for (i = 0; i < 5; i++) {
        widget = screen->items[i];
        widget->methods->setFont(widget, 1);
        widget = screen->items[i];
        widget->methods->setFlags(widget, 0x40, 1);
    }
    screen->mapPreview->methods->setFlags(screen->mapPreview, 0x8000, 1);
    screen->mapDetail->methods->setFlags(screen->mapDetail, 0x8000, 1);
    func_L39_006ACC60(screen);
}
/* localdecomp:end func_L39_006AC1A0 */
