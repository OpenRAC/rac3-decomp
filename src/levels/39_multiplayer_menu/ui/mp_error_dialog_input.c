#include "common.h"

/* declared by functions of L39_006A0AC0.c, which this file was cut from */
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
extern void func_L39_0068B2F8(S_006A0AC0 *, s32, s32);

/* localdecomp:start func_L39_006A0BF8 */
typedef struct {
    u8 pad0[0x284];
    s32 nextScreen;
} ErrorDialogMenuStack;

typedef struct {
    u8 pad0[0x290];
    s32 focus;
    u8 pad294[0x14];
    s32 result;
    s32 buttonCount;
    u8 pad2B0[0x14];
    s32 highlight;
    u8 pad2C8[0x4];
    u8 monitorCard;
} ErrorDialogScreen;

extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L39_0068B1E0(void *, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern s32 D_001A43E8[];
extern ErrorDialogMenuStack *D_L39_00247914;

/* mp_error_dialog_input: (screen, event) Track the focused button. Store its bit on
 * confirmation or 0x40 if the monitored memory card stops being ready. Return 1 for a handled
 * event, 0 otherwise. */
s32 func_L39_006A0BF8(ErrorDialogScreen *screen, s32 event)
{
    s32 accepted;
    s32 focus;

    switch (screen->focus) {
    case 6:
        func_L01_00516470(screen->highlight, 0.36f, 0.6f);
        func_L01_00517538(screen->highlight, 0.16f, 0.05f);
        break;
    case 2:
        func_L01_00516470(screen->highlight, 0.4f, 0.6f);
        break;
    case 4:
        func_L01_00516470(screen->highlight, 0.5f, 0.6f);
        break;
    case 3:
    case 5:
    case 7:
        func_L01_00516470(screen->highlight, 0.6f, 0.6f);
        func_L01_00517538(screen->highlight, 0.25f, 0.05f);
        break;
    }
    if (event >= 1 && event <= 4) {
        if (event == 3 || event == 4) {
            func_L39_0068B2F8((S_006A0AC0 *)screen, func_L39_0068B1E0(screen, -1), event);
        }
        return 1;
    }
    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }
    if (screen->monitorCard != 0 && D_001A43E8[0] != 2) {
        screen->result = 0x40;
        D_L39_00247914->nextScreen = 0x2C;
        return 1;
    }
    /* Buttons 2 through 7 map to the low six result bits. */
    if (event == 7) {
        accepted = 0;
        focus = screen->focus;
        if (focus == 2) {
            screen->result = 1;
            accepted = 1;
        } else if (focus == 3) {
            screen->result = 2;
            accepted = 1;
        } else if (focus == 4) {
            screen->result = 4;
            accepted = 1;
        } else if (focus == 5) {
            screen->result = 8;
            accepted = 1;
        } else if (focus == 6) {
            screen->result = 0x10;
            accepted = 1;
        } else if (focus == 7) {
            screen->result = 0x20;
            accepted = 1;
        }
        if (accepted == 1) {
            D_L39_00247914->nextScreen = 0x2C;
            return 1;
        }
        return 0;
    }
    if (event == 5 && screen->buttonCount >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006A0BF8 */
