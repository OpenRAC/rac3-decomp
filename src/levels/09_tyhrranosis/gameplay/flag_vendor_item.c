#include "common.h"
#include "names/levels/level_09.h"

/* localdecomp:start func_L09_00405450 */
typedef struct {
    u8 unk_00[0x1C];
    u8 *unk_1C;
} E_00405450;
extern u8 *D_001E2BD0[];
extern E_00405450 *D_001DF884;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} DataView2View2View2View2View;

__asm__(".extern D_001DF884, 16");

/*
 * Sets byte +0x39 in the data of entry i of D_001DF884 when the halfword of the record D_001E2BD0
 * points at is 0x13.
 */
void flag_vendor_item(s32 i) {
    u8 *data = D_001DF884[i].unk_1C;

    if (((DataView2View2View2View2View *)D_001E2BD0[0])->unk_86 == 0x13) {
        data[0x39] = 1;
    }
}
/* localdecomp:end func_L09_00405450 */
