#include "common.h"

typedef struct Obj_004CE458 Obj_004CE458;
typedef struct {
    u8 pad[8];
    void (*fn8)(Obj_004CE458 *);
} Vt_004CE458;
struct Obj_004CE458 {
    u8 pad[36];
    Vt_004CE458 *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D2110 */
/* Does nothing; any arguments callers pass are ignored. */
void func_L01_004D2110(void) {

}
/* localdecomp:end func_L01_004D2110 */

/* localdecomp:start func_L01_004D2118 */

extern f32 *func_L01_004CC748_004D2118(Obj_004CE458 *);
extern void func_L01_004CCE00(Obj_004CE458 *, s32, s32);
extern void func_L01_004CCE40(Obj_004CE458 *, s32, s32);
extern void func_L01_004CD640(Obj_004CE458 *, s32);

/* Places widget `index` of row `row` (26 widgets a row): sets its position to (x, y) and its
   corner and tint alpha to `alpha`, then calls the method at +8 of its vtable (probably draw). */
void func_L01_004D2118(Obj_004CE458 (*widgets)[26], s32 row, s32 index, s32 x, s32 y, s32 alpha) {
    Obj_004CE458 *widget = &widgets[row][index];

    func_L01_004CC748_004D2118(widget)[0] = x;
    func_L01_004CC748_004D2118(widget)[1] = y;
    func_L01_004CCE00(widget, alpha, alpha);
    func_L01_004CCE40(widget, alpha, alpha);
    func_L01_004CD640(widget, alpha << 24);
    widget->vt->fn8(widget);
}
/* localdecomp:end func_L01_004D2118 */
