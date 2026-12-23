#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067BBE8 */
/*
 * mp_name_field_init: Clears the 0x20-byte name field at +0x2D of the record arg0 and its word
 * at +0x28. When a stored name exists (pointer `mp_name_field_source`, length byte at `mp_name_field_source_length`)
 * the length goes to +0x2C and the name is copied into the field.
 */
extern void *mp_name_field_source __attribute__((section(".data")));
extern u8 *mp_name_field_source_length __attribute__((section(".data")));
void mp_memset(void *, s32, s32);
void mp_memcpy(void *, void *, s32);

void mp_name_field_init(u8 *rec) {
    u8 *name = rec + 0x2D;
    mp_memset(name, 0, 0x20);
    *(s32 *)(rec + 0x28) = 0;
    if (mp_name_field_source != 0) {
        rec[0x2C] = *mp_name_field_source_length;
        mp_memcpy(name, mp_name_field_source, rec[0x2C]);
    }
}
/* localdecomp:end func_L39_0067BBE8 */
