#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5E98 (src/levels/shared/L39_005A5E98.c) */
/* localdecomp:start func_L39_005A4228 */
typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x148 - 0x14];
    s32 f148;
} MpCardLoadRequestView;
extern MpCardLoadRequestView mp_memcard_block_us;
extern s32 D_001D795C_sda;
extern s32 D_001D7960_sda;
extern s32 D_001D7968_sda;
extern s32 D_001D7954_sda;
extern s32 D_001D7958_sda;
extern s32 D_001D7964_sda;
extern u8 D_L39_0024BF78_005A4228 __attribute__((section(".sdata")));
extern u8 memcard_load_requested_mp_us;
__asm__(".extern D_L39_0024BF70, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern void func_00397238(void);

/* Resets the menu state: stores the three arguments in globals, clears several counters and fields,
 * calls func_00397238, and sets and clears flag bits in the screen flags word. */
void save_request_load(s32 a0, s32 a1, s32 a2) {
    D_001D795C_sda = a0;
    D_001D7960_sda = a2;
    mp_memcard_block_us.f148 = 0;
    mp_memcard_block_us.f10 = 0;
    D_001D7968_sda = a1;
    D_001D7954_sda = 0;
    D_001D7958_sda = 0;
    D_001D7964_sda = 0;
    D_L39_0024BF78_005A4228 = 0;
    func_00397238();
    card_dialog_flags_mp_us |= 4;
    card_dialog_flags_mp_us &= ~2;
    card_dialog_flags_mp_us &= ~0x40;
    card_dialog_flags_mp_us &= ~0x10;
    memcard_load_requested_mp_us = 1;
    card_dialog_flags_mp_us &= ~0x4000;
}
/* localdecomp:end func_L39_005A4228 */
