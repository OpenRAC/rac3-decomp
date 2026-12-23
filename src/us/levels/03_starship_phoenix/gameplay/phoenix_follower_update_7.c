#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039D578 (src/levels/03_starship_phoenix/L03_0039C888.c): 0.00251327 -> 0.00174533; 0.06 -> 0.05; 0.125664 -> 0.10472 */
typedef int u128_t __attribute__((mode(TI)));
extern void func_003C3A10();
extern void moby_set_state();
extern void phoenix_follower_path_start_us(u8 *, u8 *);
extern void phoenix_follower_path_start_us();
extern void func_003C3A10();
extern void moby_set_state();
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L03_0039BE18 */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *map_path_table_phoenix_us[];
extern s32 D_00142C14[];
extern s32 D_001DE3D0_sda;
__asm__(".extern D_001DE3D0_sda, 4");

/* Initialises a moby: copies its position from a table entry, sets move parameters (+0x4C..+0x58)
 * and flags, plays animation 1 and calls moby_set_state 6, or position/animation 7 and state 12
 * when a global flag 0x200000 is set. */
void phoenix_follower_path_start_us(u8 *a0, u8 *a1) {
    *(u128_t *)(a0 + 0x10) = *(u128_t *)(map_path_table_phoenix_us[*(s32 *)(a1 + 0x314)] + 0x10);
    if (a0[0x43] != 1) func_003C3A10(a0, 1, 0, 0);
    *(f32 *)(a1 + 0x58) = 0.0500000045f;
    *(f32 *)(a1 + 0x4C) = 0.104719765f;
    *(f32 *)(a1 + 0x50) = 0.00174532935f;
    *(f32 *)(a1 + 0x54) = 0.00174532935f;
    a1[0x344] = 0xFF;
    *(s16 *)(a1 + 0x338) = 1;
    *(s16 *)(a1 + 0x33A) = 1;
    moby_set_state(a0, 6, -1);
    a0[0x30] = 0x40;
    if (D_00142C14[0] & 0x200000) {
        *(u128_t *)(a0 + 0x10) = *(u128_t *)&D_001DE3D0_sda;
        *(f32 *)(a0 + 0xF8) = 1.5707964f;
        if (a0[0x43] != 7) func_003C3A10(a0, 7, 0, 0);
        moby_set_state(a0, 12, -1);
    }
}
/* localdecomp:end func_L03_0039BE18 */
