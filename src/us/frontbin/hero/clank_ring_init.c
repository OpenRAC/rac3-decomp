#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"

/* NTSC-U version of `clank_ring_init`: (frontbin): 25 -> 30. */
/* localdecomp:start func_U_003906E8 */
extern s32 D_U_001D9F68[];
extern s32 D_U_001D9F70[];
extern s32 D_U_001D5D38;
extern s32 quick_select_page_frontbin_us;

/*
 * Initializes Clank's ring widget: four slots, the first page, nothing selected (-2), and the same
 * size and timer as the quick-select ring.
 */
void clank_ring_init_frontbin_us(struct ClankRingWidget2 *p) {
    D_U_001D9F68[0] = 4;
    D_U_001D9F70[0] = (s32)&D_U_001D5D38;
    p->unk_58 = 0xD2;
    p->unk_5C = 0xC8;
    p->unk_74 = -2;
    p->unk_48 = 0;
    p->unk_4A = 0;
    p->unk_78 = 0x1E;
    quick_select_page_frontbin_us = 0;
}
/* localdecomp:end func_U_003906E8 */
