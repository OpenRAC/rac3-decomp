#include "common.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 D_001DC3F4_sda;
extern int D_001DC3F4_sda;

/* localdecomp:start func_L39_0068C0E0 */
/*
 * mp_profiles_screen_step: Per-frame step of %s. While a pending-error flag (D_00247A34) is set
 * it counts down (D_00247A30) and then asks for screen 24, returning 1. Otherwise it runs the
 * step of the state machine in D_001DC3F4_sda: 0 func_L39_0068B768, 1 func_L39_0068B828, 2
 * func_L39_0068B8A0, 3 mp_profiles_screen_input (with the event), 4 func_L39_0068B950, 5
 * func_L39_0068BA10, 6 func_L39_0068BA40, 7 func_L39_0068BAB0. Returns 1 when the step used the
 * event. The port hooks this function (rac3MpProfilesScreen).
 */
typedef struct { char pad[0x284]; s32 request; } W_0068C0E0;

extern u8 D_00247A34;
__asm__(".extern D_00247A34, 16");
extern f32 D_00247A30;
__asm__(".extern D_00247A30, 16");
extern W_0068C0E0 *D_001DC204_sda;

extern void func_L39_0068B768(Obj *);
extern void func_L39_0068B828(Obj *);
extern s32 func_L39_0068BAD8(Obj *, s32 *);
extern void func_L39_0068B8A0(void);
extern void func_L39_0068BA10(void);
extern s32 func_L39_0068BAB0(void);

s32 func_L39_0068C0E0(Obj *menu, s32 event) {
    s32 used;

    if (D_00247A34) {
        if (D_00247A30 <= 0.0f) {
            D_001DC204_sda->request = 0x18;
        }
        return 1;
    }
    used = 0;
    switch (D_001DC3F4_sda) {
    case 0:
        func_L39_0068B768(menu);
        break;
    case 1:
        func_L39_0068B828(menu);
        break;
    case 2:
        ((void (*)(Obj *))func_L39_0068B8A0)(menu);
        break;
    case 3:
        used = func_L39_0068BAD8(menu, &event);
        break;
    case 4:
        func_L39_0068B950(menu);
        break;
    case 5:
        ((void (*)(Obj *))func_L39_0068BA10)(menu);
        break;
    case 6:
        func_L39_0068BA40(menu);
        break;
    case 7:
        used = ((s32 (*)(Obj *))func_L39_0068BAB0)(menu);
        break;
    }
    return used;
}
/* localdecomp:end func_L39_0068C0E0 */
