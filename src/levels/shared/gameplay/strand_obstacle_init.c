#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003361E0 */
typedef int u128_003361E0 __attribute__((mode(TI)));

extern s32 random_vector_table_frame;
__asm__(".extern D_L19_001DCD20, 4");

/* Fills the strand obstacle's pvars with defaults and colors, and converts its phase times from
   60 to 50 frames a second. */
void strand_obstacle_init(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x94) = 0;
    if (*(s32 *)(pvars + 0x9C) < 0) {
        *(s32 *)(pvars + 0x9C) = 0xE;
    }
    if (*(s32 *)(pvars + 0x80) < 0) {
        *(s32 *)(pvars + 0x80) = 0x10;
    }
    *(s32 *)(pvars + 0xA8) = 0;
    *(f32 *)(pvars + 0xA4) = 1.0f;
    *(f32 *)(pvars + 0xA0) = 0.25f;
    *(s32 *)(pvars + 0x60) = 0x807F0000;
    *(s32 *)(pvars + 0xBC) = 0x80402080;
    *(s32 *)(pvars + 0xC0) = 0x80004880;
    *(s32 *)(pvars + 0x64) = 0x8000007F;
    *(s32 *)(pvars + 0x6C) = 0x8000007F;
    *(s32 *)(pvars + 0x68) = 0x807F0000;
    *(u128_003361E0 *)(pvars + 0xE0) = *(u128_003361E0 *)(moby + 0x10);
    *(s32 *)(pvars + 0xD8) = -1;
    *(s32 *)(pvars + 0xDC) = *(s32 *)(pvars + 0xDC) << 3;
    *(f32 *)(pvars + 0xE8) = *(f32 *)(pvars + 0xE8) + 1.1f;
    *(s32 *)(pvars + 0x18) = (*(s32 *)(pvars + 0x18) * 5 + 2) / 6;
    *(s32 *)(pvars + 0x1C) = (*(s32 *)(pvars + 0x1C) * 5 + 2) / 6;
    *(s32 *)(pvars + 0x20) = (*(s32 *)(pvars + 0x20) * 5 + 2) / 6;
    random_vector_table_frame = 0;
}
/* localdecomp:end func_L19_003361E0 */

LINKER_REMNANT("asm/levels", func_L19_003362F8);
