#include "common.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} VT_006AEF20;
typedef struct {
    u8 pad0[0x60];
    VT_006AEF20 *vt;
} OBJ_006AEF20;

/* localdecomp:start func_L39_006AF570 */
typedef struct {
    u8 pad0[0xC0];
    void (*setContent)(void *, s32);
} LicenseWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LicenseWidgetMethods *methods;
} LicenseWidget;
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
} B_006AF570;
typedef struct {
    u8 pad0[0x30];
    B_006AF570 *f30;
    u8 pad34[0x54 - 0x34];
    void *f54;
} G_006AF570;
__asm__(".extern D_L39_0024D760, 16");
extern G_006AF570 *D_L39_0024D760;
extern s32 func_L39_0067F168(void *);
extern void func_L39_006DDDE8(void *);
extern void func_L39_0068ADC8(void *);
extern void func_L01_0040FDE0(s32);

/* mp_license_close: (screen) Release the license text, pop the screen and restore the saved
 * display mode. */
void func_L39_006AF570(u8 *screen) {
    LicenseWidget *widget;
    func_L39_0067F168(screen);
    widget = *(LicenseWidget **)(screen + 0x114);
    widget->methods->setContent(widget, 0);
    if (D_L39_0024D760->f30->f2C == 0) {
        func_L39_006DDDE8(D_L39_0024D760->f54);
    }
    func_L39_0068ADC8(screen);
    func_L01_0040FDE0(1);
}
/* localdecomp:end func_L39_006AF570 */
