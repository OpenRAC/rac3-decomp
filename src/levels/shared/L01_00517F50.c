#include "common.h"

/* localdecomp:start func_L01_00517F50 */
typedef struct Obj Obj;
typedef struct {
    void *pad0;
    void *pad4;
    void *pad8;
    void *padC;
    s32 (*check)(Obj *, s32);
} ObjVtbl;

struct Obj {
    u8 pad0[8];
    ObjVtbl *vt;
    u8 padC[0x3E];
    s16 field_4A;
};

extern s32 D_L01_001E15E0[];
extern s32 D_L01_001DC1B0;
extern void *func_003E6C08(void);
extern void *func_003E6DE8(void *);
extern Obj *func_003E6378(void *, s32);
extern void func_003EF1B8(Obj *, s32);

/* Sets a sprite element's sprite and then its halfword at +0x4A. Returns 1 for a sprite element
   (type D_L01_001DC1B0), else 0. */
s32 func_L01_00517F50(s32 element_id, s32 sprite, s32 value) {
    s32 *manager;
    void *ready_manager;
    Obj *element;
    s32 result = 0;

    manager = D_L01_001E15E0;
    if (manager[1] != 0) ready_manager = manager;
    else ready_manager = func_003E6C08();
    element = func_003E6378(func_003E6DE8(ready_manager), element_id);
    if (element == 0 || element->vt->check(element, D_L01_001DC1B0) == 0) element = 0;
    if (element != 0) {
        func_003EF1B8(element, sprite);
        result = 1;
        element->field_4A = value;
    }
    return result;
}
/* localdecomp:end func_L01_00517F50 */

/* localdecomp:start func_L01_00518010 */
extern void func_003EFFA0(void *, u8, s32);
extern s32 D_L01_001DC1E0;

/* Turns shrink-to-fit on or off for a text element: when on, text wider than its width is scaled
   down. Returns 1 for a text element, else 0. */
s32 func_L01_00518010(s32 element_id, s32 on) {
    s32 *manager;
    void *ready_manager;
    Obj *element;
    Obj *text_element;
    s32 result = 0;

    manager = D_L01_001E15E0;
    if (manager[1] != 0) ready_manager = manager;
    else ready_manager = func_003E6C08();
    element = func_003E6378(func_003E6DE8(ready_manager), element_id);
    text_element = (element == 0 || element->vt->check(element, D_L01_001DC1E0) == 0) ? 0 : element;
    if (text_element != 0) {
        result = 1;
        func_003EFFA0(text_element, 1, on);
    }
    return result;
}
/* localdecomp:end func_L01_00518010 */
