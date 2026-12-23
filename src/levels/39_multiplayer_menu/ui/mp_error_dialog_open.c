#include "common.h"

/* localdecomp:start func_L39_006A0AC0 */
typedef struct W_006A0AC0 W_006A0AC0;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(W_006A0AC0 *, s32, s32);
    u8 pad20[4];
    void (*f24)(W_006A0AC0 *, void *);
} VT_006A0AC0;
struct W_006A0AC0 {
    u8 pad0[0x60];
    VT_006A0AC0 *vt;
};
typedef struct {
    u8 pad0[4];
    s32 state;
} T_006A0AC0;
typedef struct {
    u8 pad0[0x110];
    W_006A0AC0 *w110;
    W_006A0AC0 *w114;
    u8 pad118[4];
    T_006A0AC0 *t11C;
    u8 pad120[4];
    T_006A0AC0 *t124;
    T_006A0AC0 *t128;
} S_006A0AC0;
extern u8 D_00248568[];
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068AAB8(S_006A0AC0 *);
extern s32 func_L39_0068B2F8(S_006A0AC0 *, s32, s32);
/* mp_error_dialog_open: (screen) Screen 14 (error dialog). Clear the text widgets and give
 * focus to an enabled default button. */
void func_L39_006A0AC0(S_006A0AC0 *screen)
{
    func_L39_0067F100(0x2F0000);
    func_L39_0068AAB8(screen);
    screen->w110->vt->f24(screen->w110, D_00248568);
    screen->w110->vt->f1C(screen->w110, 2, 0);
    screen->w114->vt->f24(screen->w114, D_00248568);
    screen->w114->vt->f1C(screen->w114, 2, 0);
    if (screen->t11C->state == 3) func_L39_0068B2F8(screen, 3, 0);
    if (screen->t124->state == 3) func_L39_0068B2F8(screen, 5, 0);
    if (screen->t128->state == 3) func_L39_0068B2F8(screen, 6, 0);
}
/* localdecomp:end func_L39_006A0AC0 */

/* localdecomp:start func_L39_006A0BC8 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006A0BC8(void *);

extern s32 func_L39_0067F168();
/* mp_error_dialog_close: (screen) Pop the GUI slot and close the error dialog widgets. */
void func_L39_006A0BC8(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006A0BC8 */
