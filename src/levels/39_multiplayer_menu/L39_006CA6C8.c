#include "common.h"

/* declared by functions of L39_006C99F0.c, which this file was cut from */
s32 func_L39_00688340(s32, s32, s32);
extern s32 *D_L39_0024D760;
extern u8 *D_L39_00247914;

/* localdecomp:start func_L39_006CA6C8 */
extern u8 D_L39_0047EDC0[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_titled_list_destroy: (screen, flags) Restore the Titled List method table and call the
 * base destructor with the supplied flags. */
void func_L39_006CA6C8(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047EDC0;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006CA6C8 */

/* localdecomp:start func_L39_006CA6F0 */
/* Same shape as func_L39_0069E768 (task 4); constants from the $gp slots 0x196C..0x197C. */
extern f32 D_001DE21C_sda;
extern f32 D_001DE220_sda;
extern f32 D_001DE224_sda;
extern f32 D_001DE228_sda;
extern f32 D_001DE22C_sda;
extern void func_L39_00688460(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/* mp_titled_list_frame: (screen) Create the shared frame and highlight elements for Titled
 * List. */
void func_L39_006CA6F0(void *screen)
{
    s32 scratch[4];
    func_L39_00688460(screen, D_001DE21C_sda, D_001DE220_sda, D_001DE224_sda, D_001DE228_sda, D_001DE22C_sda, scratch, scratch, scratch, scratch, scratch);
}
/* localdecomp:end func_L39_006CA6F0 */

/* localdecomp:start func_L39_006CA730 */
extern f32 D_001DE230_sda;
extern f32 D_001DE234_sda;
extern f32 D_001DE238_sda;
extern f32 D_001DE23C_sda;
extern f32 D_001DE240_sda;
extern f32 D_001DE244_sda;
extern f32 D_001DE248_sda;
extern f32 D_001DE24C_sda;
extern f32 D_001DE250_sda;
void func_L39_0067F100(s32);
void func_L39_0068AAB8(void *);
void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void func_L39_006CAAE8(void *, s32);

typedef struct TitledListWidgetMethods {
    u8 pad[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x40 - 0x24];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, void *, f32, f32);
    void (*setAlignment)(void *, s32, s32);
    void (*setFlags)(void *, s32, s32);
} TitledListWidgetMethods;

typedef struct TitledListWidget {
    u8 pad[0x60];
    TitledListWidgetMethods *methods;
} TitledListWidget;

typedef struct TitledListScreen {
    u8 pad[0x110];
    TitledListWidget *items[7];
    u8 pad12C[0x6B0 - 0x12C];
    s32 selection;
    u8 cancelled;
} TitledListScreen;

/* mp_titled_list_open: (screen) Screen 37 (Titled List). Style six rows, clear the cancel flag
 * and display the initial selection. */
void func_L39_006CA730(TitledListScreen *screen)
{
    TitledListWidget **row;
    f32 top;
    s32 i;

    func_L39_0067F100(0x2E0000);
    func_L39_0068AAB8(screen);
    top = D_001DE234_sda + ((D_001DE23C_sda - D_001DE240_sda) * -2.5f) / 7.0f;
    func_L39_0068A4A8(screen, 0, 6, 0x332299DE, D_001DE230_sda, top + D_001DE244_sda,
                      (D_001DE234_sda + ((D_001DE23C_sda - D_001DE240_sda) * -1.5f) / 7.0f) - top, D_001DE238_sda - D_001DE240_sda);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, D_001DE238_sda - D_001DE240_sda, D_001DE248_sda, D_001DE24C_sda, D_001DE250_sda);
    screen->items[0]->methods->setFlags(screen->items[0], 0x40, 1);
    screen->items[0]->methods->changeState(screen->items[0], 1, 0);
    screen->items[0]->methods->setTextOffset(screen->items[0], 1, screen->items[0], D_001DE238_sda - D_001DE240_sda, 0.0f);
    row = &screen->items[1];
    for (i = 5; i >= 0; i--) {
        (*row)->methods->setFont(*row, 1);
        (*row)->methods->setAlignment(*row, 1, 3);
        row++;
    }
    screen->cancelled = 0;
    func_L39_006CAAE8(screen, screen->selection);
}
/* localdecomp:end func_L39_006CA730 */

/* localdecomp:start func_L39_006CA8C8 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006CA8C8(void *);

extern void func_L39_0067F168();
/* mp_titled_list_close: (screen) Pop the GUI slot and close the Titled List widgets. */
void func_L39_006CA8C8(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006CA8C8 */

/* localdecomp:start func_L39_006CA8F8 */
__asm__(".extern D_L39_00247914, 16");
extern u8 *D_L39_00247914;
extern f32 D_001DE254_sda;
extern f32 D_001DE230_sda;
void func_L39_006B7E90(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_L39_00688340(s32, s32, s32);
void func_L39_006CAD88(void *);
void func_L39_006CAC48(void *);
s32 func_L39_0068AEF8(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

typedef struct { u8 pad[0x110]; u8 *items[0x60]; s32 focus; } TitledListScreen4;

/* mp_titled_list_input: (screen, event) Scroll through the choices. Accept closes the dialog
 * and Back records cancellation before normal input handling. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006CA8F8(u8 *screen, s32 event)
{
    f32 position[2];
    u8 *widget;
    s32 arrows;

    func_L39_006B7E90(1, 0, 0x190, 0, 0x82);
    if (event == 1) {
        func_L39_00688340(3, 0, 0);
        func_L39_006CAD88(screen);
        return 1;
    }
    if (event == 2) {
        func_L39_00688340(3, 0, 0);
        func_L39_006CAC48(screen);
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
        return 1;
    }
    if (event == 5) {
        screen[0x6B4] = 1;
    }
    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }
    widget = ((TitledListScreen4 *)screen)->items[((TitledListScreen4 *)screen)->focus];
    (*(void (**)(void *, void *, void *))(*(u8 **)(widget + 0x60) + 0x30))(widget, &position[0], &position[1]);
    arrows = 0;
    if (*(s32 *)(screen + 0x6B0) > 0) {
        arrows |= 1;
    }
    if (*(s32 *)(screen + 0x6B0) < *(s32 *)(screen + 0x6A8) - 1) {
        arrows |= 2;
    }
    func_L39_0068A2D0(screen, arrows, 3, 3, D_001DE230_sda, position[1] + D_001DE254_sda);
    return 0;
}
/* localdecomp:end func_L39_006CA8F8 */
