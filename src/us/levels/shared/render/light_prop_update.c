#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L41_0041B308 (src/levels/shared/L41_0041B308.c) */
/* localdecomp:start func_L41_0041ACB0 */
__asm__(".extern D_001DCB3C_sda, 4");
extern s32 *local_player_count_ptr_us;
extern f32 D_001DCB3C_sda;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0041ACB0(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *debris_spawn_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);

/* When fewer than 3 are active, spawns one debris moby at a0 with a random launch speed scaled by
 * scale and random angles, and scales its field +0x2C by a random factor between lo and hi. */
void debris_chunk_spawn(u8 *a0, f32 scale, f32 lo, f32 hi) {
    u8 *p;
    s32 s1;
    f32 f20;
    f32 f21;
    f32 vec[4];

    if (*local_player_count_ptr_us < 3) {
        s1 = 0;
        f20 = rand_range_mp_us(10.0f, 20.0f) * 0.016666668f * scale;
        f21 = func_L39_005B25C8_0041ACB0();
        func_0037E4B8(vec, f20, f21, rand_range_mp_us(0.4363323152065277f, 0.7853981852531433f));
        if (rand_below_mp_us(3) != 0) {
            if (D_001DCB3C_sda < 0.8f) {
                s1 = 1;
            }
        }
        p = debris_spawn_us(a0, vec, rand_int_mp_us(0x78, 0x96), 3, s1, 0x80808080, 0, 1, 0x32, 0x78, 1.0f, 14.6f);
        if (p != 0) {
            *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) * rand_range_mp_us(lo, hi);
        }
    }
}
/* localdecomp:end func_L41_0041ACB0 */
