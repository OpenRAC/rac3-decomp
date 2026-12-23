#include "common.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067C948 */
/*
 * Menu update step. Runs func_001959F8, func_L39_0067EC30, func_L01_00478898, func_003B3088(0)
 * and sound_update_mp (func_L39_005F1718). Then picks the current menu object (D_L39_00247914
 * when D_L39_0024D760 is set, after func_L39_006D8B88 on it, else D_001DC204) and, if there is
 * one, calls its virtual method at +0xE8 of the class at +0x60 (the menu's per-frame update).
 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
typedef struct { u8 pad[0xE8]; void (*m)(void *); } V_0067C948;
typedef struct { u8 pad[0x60]; V_0067C948 *vt; } O_0067C948;
extern O_0067C948 *D_L39_00247914 __attribute__((section(".data")));
extern void *D_001DC204_sda;
void func_001959F8(void);
void func_L39_0067EC30(void);
void func_L01_00478898(void);
void func_003B3088(s32);
void func_L39_005F1718(void);
void func_L39_006D8B88(void *);

void func_L39_0067C948(void) {
    O_0067C948 *menu;
    func_001959F8();
    func_L39_0067EC30();
    func_L01_00478898();
    func_003B3088(0);
    func_L39_005F1718();
    if (D_L39_0024D760 != 0) {
        func_L39_006D8B88(D_L39_0024D760);
        menu = D_L39_00247914;
    } else {
        menu = D_001DC204_sda;
    }
    if (menu != 0) {
        menu->vt->m(menu);
    }
}
/* localdecomp:end func_L39_0067C948 */

/* localdecomp:start func_L39_0067C9C0 */
/*
 * Menu draw step. Runs func_00392350(0), func_L39_00587E80, func_003A9440(0x47, 0x33001) and
 * func_L39_00589538(0), then calls the current menu object's virtual method at +0x18 of its
 * class (the draw) when D_L39_00247914 is set, and finishes with func_L01_00478AA0,
 * func_003B3158(0), func_L01_00478AD8, func_00389370 and func_L39_006B7EB0.
 */
void func_00392350(s32);
void func_L39_00587E80(void);
extern void func_003A9440(s32, unsigned long);
void func_L39_00589538(s32);
void func_L01_00478AA0(void);
void func_003B3158(s32);
void func_L01_00478AD8(void);
void func_00389370(void);
void func_L39_006B7EB0(void);

void func_L39_0067C9C0(void) {
    void *menu;
    func_00392350(0);
    func_L39_00587E80();
    func_003A9440(0x47, 0x33001);
    func_L39_00589538(0);
    if (D_L39_00247914 != 0) {
        menu = (void *)D_L39_00247914;
        ((void (*)(void *))(*(void **)((u8 *)(*(void **)((u8 *)menu + 0x60)) + 0x18)))(menu);
    }
    func_L01_00478AA0();
    func_003B3158(0);
    func_L01_00478AD8();
    func_00389370();
    func_L39_006B7EB0();
}
/* localdecomp:end func_L39_0067C9C0 */

/* localdecomp:start func_L39_0067CA48 */
/*
 * Menu frame step: the update steps of func_L39_0067C948 (with D_001E2050 as the menu argument
 * to func_L39_006D8B88), the current menu's update method at +0xE8, and then func_L39_0067C9C0,
 * the draw step.
 */
extern void *D_001E2050_sda;
void func_001959F8(void);
void func_L39_0067EC30(void);
void func_L39_0067C9C0(void);
void func_L01_00478898(void);
void func_003B3088(s32);
void func_L39_005F1718(void);
void func_L39_006D8B88(void *);

void func_L39_0067CA48(void) {
    void *menu_obj = D_001E2050_sda;
    O_0067C948 *menu;
    func_L01_00478898();
    func_003B3088(0);
    func_L39_005F1718();
    func_001959F8();
    func_L39_0067EC30();
    func_L39_006D8B88(menu_obj);
    menu = D_L39_00247914;
    if (menu != 0) {
        menu->vt->m(menu);
    }
    func_L39_0067C9C0();
}
/* localdecomp:end func_L39_0067CA48 */
