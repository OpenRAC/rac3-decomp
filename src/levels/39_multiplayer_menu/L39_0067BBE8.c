#include "common.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067BBE8 */
/*
 * mp_name_field_init: Clears the 0x20-byte name field at +0x2D of the record arg0 and its word
 * at +0x28. When a stored name exists (pointer D_L39_00240504, length byte at D_L39_00240508)
 * the length goes to +0x2C and the name is copied into the field.
 */
extern void *D_L39_00240504 __attribute__((section(".data")));
extern u8 *D_L39_00240508 __attribute__((section(".data")));
void func_0011D534(void *, s32, s32);
void func_0011D380(void *, void *, s32);

void func_L39_0067BBE8(u8 *rec) {
    u8 *name = rec + 0x2D;
    func_0011D534(name, 0, 0x20);
    *(s32 *)(rec + 0x28) = 0;
    if (D_L39_00240504 != 0) {
        rec[0x2C] = *D_L39_00240508;
        func_0011D380(name, D_L39_00240504, rec[0x2C]);
    }
}
/* localdecomp:end func_L39_0067BBE8 */
