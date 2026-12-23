#include "common.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* localdecomp:start func_L39_0068B950 */
/*
 * State step of the PROFILES screen: shows a confirm box with the texts 0x8E3, 0x8DF and
 * 0x11E9, shows the message 10, starts a load (func_L39_005BF798(4 ...)), sets the start state
 * to 2, closes the screen (vtable method), frees the frame and moves the state machine to 5.
 */
extern void func_L01_00418C80(void);
extern void func_L01_00415C98(int, int);
extern s32 func_00381FF0(s32);
extern s32 func_L01_00415D40();
extern void func_L01_00517918(int);
extern void func_L39_005BF798(int, int, int, int, int);
extern void func_L39_00689A70(void);
extern s32 D_001DC3F4_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");

void func_L39_0068B950(Obj *menu) {
    s32 first_text;
    s32 second_text;

    func_L01_00418C80();
    func_L01_00415C98(0x20, 0x10);
    first_text = func_00381FF0(0x8E3);
    second_text = func_00381FF0(0x8DF);
    func_L01_00415D40(first_text, second_text, func_00381FF0(0x11E9), 0);
    /* Releases GUI slot 10. */
    func_L01_00517918(10);
    func_L39_005BF798(4, 1, 9, 0, 0);
    D_00241440 = 2;
    menu->vt->fn(menu);
    func_L39_00689A70();
    D_001DC3F4_sda = 5;
}
/* localdecomp:end func_L39_0068B950 */

/* localdecomp:start func_L39_0068BA10 */
/*
 * State step of the PROFILES screen: moves the state machine to 6 when func_L39_0059A1F0
 * returns 2, otherwise to 7.
 */
extern int func_L39_0059A1F0(void);
extern int D_001DC3F4_sda;

void func_L39_0068BA10(void)
{
    switch (func_L39_0059A1F0()) {
    case 2:
        D_001DC3F4_sda = 6;
        break;
    default:
        D_001DC3F4_sda = 7;
    }
}
/* localdecomp:end func_L39_0068BA10 */

/* localdecomp:start func_L39_0068BA40 */
/*
 * State step of the PROFILES screen: registers func_L39_0068B460 as a callback
 * (func_L01_004792D8), starts the load (func_L39_005BF798(0x12 ...)), sets the start state to
 * 2, closes the screen and frees the frame, and moves the state machine to 3.
 */
extern s32 D_001DC3F4_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern void func_L39_0068B460(void);
extern void func_L01_004792D8(void (*)(void));
extern void func_L39_005BF798(int, int, int, int, int);
extern void func_L39_00689A70(void);

void func_L39_0068BA40(Obj *menu)
{
    VT *vtable;
    func_L01_004792D8(func_L39_0068B460);
    func_L39_005BF798(0x12, 1, 1, 0, 0);
    vtable = menu->vt;
    D_00241440 = 2;
    vtable->fn(menu);
    func_L39_00689A70();
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068BA40 */

/* localdecomp:start func_L39_0068BAB0 */
/*
 * State step of the PROFILES screen: runs func_L39_0067CE08 and moves the state machine to 3.
 * Returns 1.
 */
void func_L39_0067CE08();
extern s32 D_001DC3F4_sda;

s32 func_L39_0068BAB0(void) {
    func_L39_0067CE08();
    D_001DC3F4_sda = 3;
    return 1;
}
/* localdecomp:end func_L39_0068BAB0 */
