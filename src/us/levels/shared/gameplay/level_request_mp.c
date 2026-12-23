#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0059A578 (src/levels/shared/L39_0059A578.c) */
/* localdecomp:start func_L39_005992A8 */
typedef struct {
    u8 pad00[0x18];
    s16 f18;
    u8 pad1A[0x17C - 0x1A];
    s32 f17C;
} S_0059A578;
extern S_0059A578 mp_memcard_block_us;
extern s32 D_001D71E4_sda_005992A8;
extern s32 requested_level_mp_us __attribute__((section(".sdata")));
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 mp_previous_level_mp_us;
__asm__(".extern D_L39_00240580, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern void func_L01_003D31A0_005992A8(s32 *);

/* Calls func_L01_003D31A0_005992A8 on a0, stores the result in `requested_level_mp_us` and, when it is -1,
 * clears two fields of `mp_memcard_block_us` and a flag bit (0x200) in `card_dialog_flags_mp_us`. */
void level_request_mp(s32 a0) {
    s32 v = a0;
    s32 w;
    func_L01_003D31A0_005992A8(&v);
    w = v;
    D_001D71E4_sda_005992A8 = 1;
    mp_previous_level_mp_us = current_level_mp_us;
    requested_level_mp_us = w;
    if (w == -1) {
        if (mp_memcard_block_us.f17C != 0) {
            mp_memcard_block_us.f17C = 0;
        }
        if (mp_memcard_block_us.f18 >= 0) {
            mp_memcard_block_us.f18 = w;
        }
        card_dialog_flags_mp_us &= ~0x200;
    }
}
/* localdecomp:end func_L39_005992A8 */
