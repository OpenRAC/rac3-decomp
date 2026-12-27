#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_004B70D0 */

typedef struct {
    u8 pad00[8];
    f32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u8 pad1C[0x24];
    vu0_q unk_40;
    vu0_q unk_50;
} S_004B70D0;

/*
 * Stores the value src into one of seven fields of the object, chosen by which: two 16-byte
 * vectors, a float at +8 and words.
 */
void widget_set_field_by_kind_us(S_004B70D0 *o, u32 which, void *src) {
    switch (which) {
    case 3:
        o->unk_0C = *(s32 *)src;
        break;
    case 0:
        o->unk_40 = *(vu0_q *)src;
        break;
    case 1:
        o->unk_50 = *(vu0_q *)src;
        break;
    case 2:
        o->unk_08 = *(f32 *)src;
        break;
    case 4:
        o->unk_10 = *(s32 *)src;
        break;
    case 5:
        o->unk_14 = (s32)src;
        break;
    case 6:
        o->unk_18 = *(s32 *)src;
        break;
    }
}
/* localdecomp:end func_L04_004B70D0 */
