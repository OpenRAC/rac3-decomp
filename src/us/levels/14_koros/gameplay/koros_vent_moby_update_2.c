#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L14_0035DFE0 (src/levels/14_koros/L14_0035DBA8.c): 208 -> 250 */
extern s32 damage_queue_get(void *, s32, s32);

/* localdecomp:start func_L14_0035CF40 */
extern u8 D_L14_001D66B0_0035CF40;
extern s32 damage_queue_get(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_0044ED60(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00426140(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003C2880(void *);

/* When `damage_queue_get` reports a hit, plays a sound, bursts func_L01_0044ED60 (probably
 * crate_debris_spawn) pieces and an effect burst, drops bolts via func_L01_0044EBF8 (probably
 * bolts_drop_level), and finishes the moby with func_003C2880 (a breakable crate). */
void koros_breakable_update_us(u8 *a0) {
    if (damage_queue_get(a0, -1, 0) != 0) {
        func_003A52A0(0, 0, a0);
        func_L01_0044ED60(a0, 0xF, &D_L14_001D66B0_0035CF40, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L02_00426140(a0, a0 + 0x10, 5, 0, &D_L14_001D66B0_0035CF40, 0x463C5028, 0, 0xFA, 4.0f, 8.0f, 1.5f, 2.5f);
        func_L01_0044EBF8(a0, 1, 0.0f);
        func_003C2880(a0);
    }
}
/* localdecomp:end func_L14_0035CF40 */
