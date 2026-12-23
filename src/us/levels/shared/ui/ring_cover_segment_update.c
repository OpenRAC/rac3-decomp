#include "common.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L03_003B7BF8 */
extern s32 D_001DF540_sda;
typedef int Pair133 __attribute__((mode(DI)));
extern s32 PulseColor(s32,s32,f32);

/* Copies a field pair from the moby's parent, clears a flag bit, and sets its colour at +0x78 from
 * PulseColor driven by a 120-frame cycle of the frame counter. */
void ring_cover_segment_update_us(u8 *obj) {
    if (*(u8 **)(obj+0xB8)) {
        *(Pair133 *)(obj+0x38)=*(Pair133 *)(*(u8 **)(obj+0xB8)+0x38);
    }
    { s32 time=D_001DF540_sda;
    s32 period=120;
    *(u16 *)(obj+0x34)&=0xFF7F;
    *(s32 *)(obj+0x78)=PulseColor(0x55200000,0x55100000,(time%period)*6.2831855f/(f32)period-3.1415927f);
    }
}
/* localdecomp:end func_L03_003B7BF8 */
