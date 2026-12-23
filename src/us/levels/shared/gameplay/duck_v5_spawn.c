#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DB680 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u128_t position;
    u8 pad_10[0x20 - 0x10];
    s32 active;
    u8 pad_24[0x28 - 0x24];
    f32 phase;
    u8 pad_2C[0x30 - 0x2C];
} DuckV5Slot;
extern DuckV5Slot duck_v5_slots_us[];
extern DuckV5Slot duck_v5_slots_us[64];

/* localdecomp:start func_L01_003D9AB0 */
void duck_v5_spawn_us(void) {
    extern f32 func_0037E250(f32, f32);
    DuckV5Slot *p = duck_v5_slots_us;
    DuckV5Slot *end = (DuckV5Slot *)((u8 *)p + 0xC00);
    do {
        if (!p->active) {
            p->active = 1;
            *(f32 *)((u8 *)p + 0x10) = func_0037E250(-0.65f, 0.65f);
            *(f32 *)((u8 *)p + 0x14) = func_0037E250(-0.65f, 0.65f);
            *(f32 *)((u8 *)p + 0x18) = func_0037E250(0.3f, 1.0f);
            *(f32 *)((u8 *)p + 0x1C) = 1.0f;
            *(f32 *)((u8 *)p + 0x24) = func_0037E250(0.0872664675f, 0.159988523f);
            break;
        }
        p++;
    } while ((s32)p < (s32)end);
}
/* localdecomp:end func_L01_003D9AB0 */
