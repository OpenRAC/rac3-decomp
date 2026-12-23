#include "common.h"

/* localdecomp:start func_L01_0047F220 */
extern u8 D_L01_001D82C0;
extern s32 func_00381FF0(s32);
extern s32 func_003B9700(s32, s32, s32, s32, s32);
extern s32 func_003B97B0(void);
extern s32 func_L01_00498110_0047F220(void);
extern void *func_L01_0043B548(s32, s32);
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern s32 func_L01_0047FE28(void);
extern void func_L01_00516090_0047F220(s32);
extern s32 func_L01_00516D60(s32, s32);

/* Runs the confirmation popup of a pause menu option. Returns 1 while it is busy. Result 1
   (probably confirm) calls a hook if one is found, leaves the menu and shows elements 0xD000B
   and 0xD0025 again; result 2 only shows them. */
s32 func_L01_0047F220(void) {
    s32 left_label;
    s32 right_label;
    s32 body_text;
    s32 result;
    void **hook;

    switch (D_L01_001D82C0) {
    case 0:
        return 0;
    case 1:
        left_label = func_00381FF0(2274);
        right_label = func_00381FF0(2271);
        body_text = func_00381FF0(4145);
        func_003B9700(0, left_label, right_label, body_text, 0);
        D_L01_001D82C0 = 2;
        return 1;
    case 2:
        if (func_003B97B0() != 0) {
            return 1;
        }
        result = func_L01_00498110_0047F220();
        if (result == 1) {
            hook = func_L01_0043B548(6747, 4);
            if (hook != 0) {
                ((void (*)(void))*hook)();
            }
            func_L01_00517748(func_L01_0047EBE0());
            func_L01_00516090_0047F220(func_L01_0047FE28());
            D_L01_001D82C0 = 0;
            func_L01_00516D60(0xD000B, 1);
            func_L01_00516D60(0xD0025, 1);
            return 1;
        }
        if (result == 2) {
            D_L01_001D82C0 = 0;
            func_L01_00516D60(0xD000B, 1);
            func_L01_00516D60(0xD0025, 1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0047F220 */

/* localdecomp:start func_L01_0047F370 */
extern u8 D_L01_001D82C0;
extern s32 func_L01_00516D60(s32, s32);

/* Starts the confirmation popup run by func_L01_0047F220 and hides elements 0xD000B and 0xD0025. */
void func_L01_0047F370(void) {
    D_L01_001D82C0 = 1;
    func_L01_00516D60(0xD000B, 0);
    func_L01_00516D60(0xD0025, 0);
}
/* localdecomp:end func_L01_0047F370 */

/* localdecomp:start func_L01_0047F3B0 */
extern s32 func_L01_00486980_0047F3B0(void);
extern void func_L01_00517748_0047F3B0(s32);

/* Menu action: queues the weapon menu screen. */
void func_L01_0047F3B0(void) {
    func_L01_00517748_0047F3B0(func_L01_00486980_0047F3B0());
}
/* localdecomp:end func_L01_0047F3B0 */

/* localdecomp:start func_L01_0047F3D8 */
extern s32 func_L01_00487EB0_0047F3D8(void);
extern void func_L01_00517748_0047F3D8(s32);

/* Menu action: queues the screen of func_L01_00487EB0. */
void func_L01_0047F3D8(void) {
    func_L01_00517748_0047F3D8(func_L01_00487EB0_0047F3D8());
}
/* localdecomp:end func_L01_0047F3D8 */

/* localdecomp:start func_L01_0047F400 */
extern s32 func_L01_0048EE70_0047F400(void);

/* Menu action: queues the screen of func_L01_0048EE70. */
void func_L01_0047F400(void) {
    func_L01_00517748(func_L01_0048EE70_0047F400());
}
/* localdecomp:end func_L01_0047F400 */

/* localdecomp:start func_L01_0047F428 */
extern s32 func_L01_00489FD0_0047F428(void);

/* Menu action: queues the screen of func_L01_00489FD0. */
void func_L01_0047F428(void) {
    func_L01_00517748(func_L01_00489FD0_0047F428());
}
/* localdecomp:end func_L01_0047F428 */

/* localdecomp:start func_L01_0047F450 */
extern s32 func_L01_0048D8D8_0047F450(void);

/* Menu action: queues the screen of func_L01_0048D8D8. */
void func_L01_0047F450(void) {
    func_L01_00517748(func_L01_0048D8D8_0047F450());
}
/* localdecomp:end func_L01_0047F450 */

/* localdecomp:start func_L01_0047F478 */
extern void func_L01_00516090_0047F478(s32);
extern s32 func_L01_0047FE28(void);
extern void func_L01_00517748(s32);

extern s32 func_L01_00492870(void);
/* no prototype: func_0047C878 passes an arg */

/* Menu action: queues the screen of func_L01_00492870 and resets the main menu screen. */
void func_L01_0047F478(void) {
    ((s32 (*)())func_L01_00517748)(func_L01_00492870());
    ((void (*)(void *p))func_L01_00516090_0047F478)(((void * (*)())func_L01_0047FE28)());
}
/* localdecomp:end func_L01_0047F478 */

/* localdecomp:start func_L01_0047F4B0 */
extern void func_L01_00516090_0047F4B0(s32);
extern s32 func_L01_0047FE28(void);
extern void func_L01_00517748(s32);

extern s32 func_L01_004A1128(void);
/* no prototype: func_0047C878 passes an arg */

/* Menu action: queues the screen of func_L01_004A1128 and resets the main menu screen. */
void func_L01_0047F4B0(void) {
    ((s32 (*)())func_L01_00517748)(func_L01_004A1128());
    ((void (*)(void *p))func_L01_00516090_0047F4B0)(((void * (*)())func_L01_0047FE28)());
}
/* localdecomp:end func_L01_0047F4B0 */

/* localdecomp:start func_L01_0047F4E8 */
extern s32 func_L01_004914D0(s32);
extern void func_L01_00517748(s32);
extern s32 func_L01_0047FE28(void);
extern void func_L01_00516090_0047F4E8(s32);
/* Menu action: queues screen 0 of func_L01_004914D0 and resets the main menu screen. */
void func_L01_0047F4E8(void) {
    func_L01_00517748(func_L01_004914D0(0));
    func_L01_00516090_0047F4E8(func_L01_0047FE28());
}
/* localdecomp:end func_L01_0047F4E8 */
