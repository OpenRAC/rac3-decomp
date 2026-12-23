#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_00381FF0();
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E8E38(s32, s32, s32);
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E81F0(s32, f32, f32);
extern void func_003B5858();
extern s32 func_003E7928(s32, s32, s32);

typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fC; f32 f10; f32 f14; f32 f18; f32 f1C;
    u32 f20; s32 f24; f32 f28; u32 f2C;
} E_3B02A0;
extern void func_003E9450();
extern s32 func_003E8D58(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E7680(s32, f32);
extern s32 func_003E7590(s32, f32, f32);
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E8E38(s32, s32, s32);
extern s32 func_003E7928(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
/* localdecomp:start func_003B5858 */
typedef struct {
    s32 element_id; s32 parent_id; s32 kind; s32 color; f32 x; f32 y; f32 width; f32 height;
    u32 align_flags; s32 f24; f32 f28; u32 flags;
} E_003B5858;
extern void func_003E9450();
extern s32 func_003E8D58(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E7680(s32, f32);
extern s32 func_003E7590(s32, f32, f32);
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E8E38(s32, s32, s32);
extern s32 func_003E7928(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_00381FF0();
/* Creates the GUI elements described by a table that ends with a zero id. Each row gives the
   kind of element, its place, size and color, its alignment and the container it goes in. */
void func_003B5858(E_003B5858 *table) {
    s32 i;
    s32 h_align = 3;
    s32 v_align = 3;
    for (i = 0; table[i].element_id != 0; i++) {
        E_003B5858 *e = &table[i];
        u32 f;
        /* Kinds: 0 an existing element, 1 a model, 2 a sprite, 3 func_003E9270's element, 4 and
           5 text; flag 4 means the value at +0x24 is a text id. */
        switch (e->kind) {
        case 0:
            ((s32 (*)())func_003E9450)(e->element_id);
            if (e->flags & 1) {
                func_003E8D58(e->element_id, 1, 1);
                func_003E73B8(e->element_id, e->x, e->y);
                func_003E81F0(e->element_id, e->width, e->height);
            }
            break;
        case 1:
            func_003E8EF0(e->element_id, e->f24, e->color, e->x, e->y, e->width, e->height, 0.0f);
            break;
        case 2:
            ((s32 (*)(s32, s32, f32, f32, f32, f32, s32))func_003E9138)(e->element_id, e->color, e->x, e->y, e->width, e->height, e->f24);
            break;
        case 3:
            func_003E9270(e->element_id, e->color, e->x, e->y, e->width, e->height, e->f28, e->f28);
            break;
        case 4: {
            s32 id;
            if (e->flags & 4) id = func_00381FF0(e->f24);
            else id = e->f24;
            func_003E90B8(e->element_id, id, e->color, e->x, e->y, e->width, e->height, 0.005f, 0.005f);
            break;
        }
        case 5: {
            s32 id;
            if (e->flags & 4) id = func_00381FF0(e->f24);
            else id = e->f24;
            func_003E9358(e->element_id, id, e->color, e->x, e->y, e->width, e->height, 1.0f);
            func_003E7680(e->element_id, e->f28);
            func_003E7590(e->element_id, e->f28 * 0.005f, e->f28 * 0.005f);
            func_003E7838(e->element_id, 0x40, 1);
            if (e->flags & 8) func_003E8E38(e->element_id, 1, 1);
            break;
        }
        }
        f = e->align_flags;
        if (f != 0) {
            if (f & 1) h_align = 1;
            else if (f & 2) h_align = 2;
            if (f & 8) v_align = 1;
            else if (f & 0x10) v_align = 2;
            func_003E7928(e->element_id, h_align, v_align);
        }
        if (e->flags & 2) func_003E7838(e->element_id, 1, 0);
        if (e->parent_id) func_003E8630(e->parent_id, e->element_id);
    }
}
/* localdecomp:end func_003B5858 */
