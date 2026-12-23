#include "common.h"
#include "vu0.h"

extern s32 D_L16_001D6C48;
__asm__(".extern D_L16_001D6C48, 4");

/* localdecomp:start func_L16_00434938 */
typedef int u128_t __attribute__((mode(TI)));

void func_L01_0040C7A0(void *, s32 *);
void func_003C4C18(void *, f32);
extern u8 D_L16_001EF3D0[];
extern u8 D_L16_001EFAB0[];

/* Initializes ten lightning arcs with their colors and wobble and, if a moby is given, scatters
   nine target points widely around it. */
void func_L16_00434938(void *moby) {
    void *arc;
    void *point;
    s32 points_left;
    u8 *tmp;

    arc = D_L16_001EF3D0;
    do {
        *(s32 *)((u8 *)arc + 0x20) = 0x7F7F2000;
        *(s32 *)((u8 *)arc + 0x24) = 0x7F7F2000;
        *(s32 *)((u8 *)arc + 0x28) = 0x7F505000;
        *(s32 *)((u8 *)arc + 0x2C) = 0x7F505000;
        func_L01_0040C7A0(arc, &D_L16_001D6C48);
        arc = (u8 *)arc + 0xB0;
    } while ((s32) arc < (s32) (D_L16_001EF3D0 + 0x6E0));

    if (moby != 0) {
        tmp = D_L16_001EFAB0;
        point = tmp + 0x10;
        points_left = 8;
        do {
            u128_t tmp = *(u128_t *)((u8 *)moby + 0x10);
            points_left = points_left - 1;
            *(u128_t *)point = tmp;
            func_003C4C18(point, 50.0f);
            point = (u8 *)point + 0x10;
        } while (points_left >= 0);
    }
}
/* localdecomp:end func_L16_00434938 */

/* localdecomp:start func_L16_00434A00 */
void func_L01_0040C948(s32, void *);
extern u8 D_L16_001EF3D0[];

/* Draw callback that draws the ten lightning arcs. */
void func_L16_00434A00(void) {
    void *arc;

    arc = D_L16_001EF3D0;
    do {
        func_L01_0040C948((s32) arc, &D_L16_001D6C48);
        arc += 0xB0;
    } while ((s32) arc < (s32) (D_L16_001EF3D0 + 0x6E0));
}
/* localdecomp:end func_L16_00434A00 */

/* localdecomp:start func_L16_00434A50 */
extern u8 D_L16_001EFAB0[];
__asm__(".extern D_L16_001EFAB0, 16");

/* Sets the first arc point to the moby's position plus an offset. */
void func_L16_00434A50(void *moby, void *offset) {
    vu0_q tmp;

    tmp = *(vu0_q *)offset;
    vec_add_ab(D_L16_001EFAB0, (u8 *)moby + 0x10, &tmp);
}
/* localdecomp:end func_L16_00434A50 */

/* localdecomp:start func_L16_00434A78 */
#include "vu0.h"
typedef struct { vu0_v4 a; vu0_v4 b; } T_434A78;
extern void func_L01_0040C8A0(void *, s32);

/* Sets one lightning arc's ends (the first relative to the moby, if given, the second absolute),
   sets its colors and moves its handles with func_L01_0040C8A0. */
void func_L16_00434A78(u8 *moby, vu0_v4 *start_offset, vu0_v4 *end, u8 *arc, s32 params) {
    T_434A78 t;

    t.a = *start_offset;
    t.b = *end;
    if (moby != 0) {
        vec_add_ab(arc, moby + 0x10, &t.a);
    }
    *(vu0_v4 *)(arc + 0x10) = t.b;
    *(s32 *)(arc + 0x24) = 0x7F7F2000;
    *(s32 *)(arc + 0x20) = 0x7F7F2000;
    *(s32 *)(arc + 0x2C) = 0x7F505000;
    *(s32 *)(arc + 0x28) = 0x7F505000;
    func_L01_0040C8A0(arc, params);
}
/* localdecomp:end func_L16_00434A78 */
