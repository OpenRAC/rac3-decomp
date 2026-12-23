#include "common.h"
#include "names/levels/shared.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionDrawMoby;


/* localdecomp:start func_L01_003113E8 */
/* Rounds `value` up to the next multiple of 16. */
s32 align_up_16(s32 value) {
    s32 alignment = 16;
    if (value % alignment) {
        value = ((s32)((f32)value / (f32)alignment) + 1) << 4;
    }
    return value;
}
/* localdecomp:end func_L01_003113E8 */
