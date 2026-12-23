#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5DE0 (src/levels/shared/L39_005A5C90.c) */
extern s32 card_dialog_flags_mp_us;
typedef struct MpCardCreateRequestView { s32 pad0[4]; s32 x10; s32 pad14[0x4D]; s32 x148; } MpCardCreateRequestView;
extern MpCardCreateRequestView mp_memcard_block_us;
extern s32 D_L39_002431E4;
extern s32 D_L39_002431E8;
extern s32 D_L39_002431EC;
extern s32 D_L39_002431F0_005A4170;
extern s32 D_L39_002431F4;
extern u8 memcard_load_requested_mp_us;
extern u8 save_card_trouble_mp_us;
extern s32 card_dialog_flags_mp_us;

/* localdecomp:start func_L39_005A4170 */
extern s32 D_L39_002431E4;
extern s32 D_L39_002431E8;
extern s32 D_L39_002431EC;
extern s32 D_L39_002431F0_005A4170;
extern s32 D_L39_002431F4;
extern s32 D_L39_002431F8;
extern u8 memcard_load_requested_mp_us;
extern u8 save_card_trouble_mp_us;
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024BF78, 16");
__asm__(".extern D_L39_0024057C, 16");
extern void func_00397238(void);

/* Resets the menu's state: stores the three arguments in globals, zeroes a set of counters, calls
 * func_00397238, and clears flag bits 4, 0x40, 0x10 and 0x4000 while setting bit 2. */
void save_request_save(s32 a, s32 b, s32 c)
{
    D_L39_002431E4 = a;
    D_L39_002431E8 = c;
    D_L39_002431F8 = b;
    mp_memcard_block_us.x148 = 0;
    D_L39_002431EC = 0;
    D_L39_002431F0_005A4170 = 0;
    D_L39_002431F4 = 0;
    save_card_trouble_mp_us = 0;
    memcard_load_requested_mp_us = 0;
    func_00397238();
    mp_memcard_block_us.x10 = 0;
    {
        s32 f = card_dialog_flags_mp_us;
        f &= ~4;
        f |= 2;
        f &= ~0x40;
        f &= ~0x10;
        f &= ~0x4000;
        card_dialog_flags_mp_us = f;
    }
}
/* localdecomp:end func_L39_005A4170 */
