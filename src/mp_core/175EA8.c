#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x74];
    void *field74;
    u8 pad78[0x18];
    void *field90;
    void *field94;
    u8 pad98[0x24];
    void *fieldBC;
    u8 padC0[0x14];
    void *fieldD4;
} Object;
extern s32 func_00152150(void *, unsigned long);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00175EA8 */
void *func_00175EA8(void) {
    Object *obj = 0;

    func_00152150(&obj, sizeof(Object));
    if (obj != 0) {
        func_0011D534(obj, 0, sizeof(Object));
        obj->field90 = 0;
        obj->field94 = 0;
        obj->fieldBC = 0;
        obj->fieldD4 = 0;
        obj->field74 = 0;
    }
    return obj;
}
/* localdecomp:end func_00175EA8 */
