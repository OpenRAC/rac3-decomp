#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5D48 (src/levels/shared/L39_005A5C90.c) */
extern s32 card_dialog_flags_mp_us;

/* localdecomp:start func_L39_005A40D8 */
typedef struct MpCardCreateRequestView { s32 pad0[4]; s32 x10; s32 pad14[0x4D]; s32 x148; } MpCardCreateRequestView;
extern MpCardCreateRequestView mp_memcard_block_us;
extern s32 D_L39_002431E4;
extern s32 D_L39_002431E8;
extern s32 D_L39_002431EC;
extern s32 D_L39_002431F0_005A40D8;
extern s32 D_L39_002431F4;
extern s32 D_L39_0024057C_005A40D8;
extern u8 memcard_load_requested_mp_us;
extern u8 save_card_trouble_mp_us;
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024BF78, 16");
__asm__(".extern D_L39_0024057C, 16");
extern s32 func_00397058();
extern void func_00397238(void);

/* Calls func_00397058 with a and, when it returns nonzero, resets a block of level globals (flags,
 * counters, D_L39_002431F4 = b) and calls func_00397238. Returns the result of func_00397058. */
s32 save_request_create(s32 a, s32 b)
{
    s32 r = func_00397058(a);
    if (r != 0) {
        s32 f = D_L39_0024057C_005A40D8;
        f |= 0x10;
        f &= ~4;
        f &= ~2;
        D_L39_002431F4 = b;
        mp_memcard_block_us.x148 = 0;
        card_dialog_flags_mp_us = f & ~0x40;
        mp_memcard_block_us.x10 = 0;
        D_L39_002431E4 = 0;
        D_L39_002431E8 = 0;
        D_L39_002431EC = 0;
        D_L39_002431F0_005A40D8 = 0;
        save_card_trouble_mp_us = 0;
        memcard_load_requested_mp_us = 0;
        func_00397238();
    }
    return r;
}
/* localdecomp:end func_L39_005A40D8 */
