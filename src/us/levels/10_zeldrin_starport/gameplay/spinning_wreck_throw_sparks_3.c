#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_003C8238 (src/levels/10_zeldrin_starport/L10_003C7C28.c) */
#include "vu0.h"
extern f32 func_00389410(f32);
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern u8 hero_position_us[];
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_00388398(void *);
extern void func_L01_0044EBF8(void *, s32, f32);
extern s32 func_0037E1D8(s32);
extern void spinning_wreck_throw_sparks_us(u8 *);
extern f32 func_00389410(f32);

/* localdecomp:start func_L10_003C5DF0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8238;
__asm__(".extern D_L10_001DE96C, 4");
__asm__(".extern D_L10_001DE970, 4");
__asm__(".extern D_L10_001DE974, 4");
extern f32 spinning_wreck_reverse_turn_rate_us;
extern s32 spinning_wreck_reverse_spark_interval_us;
extern s32 spinning_wreck_reverse_spark_chance_us;

/* Per-frame update of a moby with two states: state 0 picks a direction from the hero and a random
 * timer, then enters state 1; state 1 counts the timer down, spawns pieces now and then and turns
 * the moby, then moves to state 2. */
void spinning_wreck_update_reverse_us(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    V4_3C8238 d;
    s32 t;
    f32 r;

    switch (m[0x20]) {
    case 0:
        vec_sub_ba(&d, hero_position_us, m + 0x10);
        if (func_00388730(&d, m + 0xE0) > 0.0f) {
            *(V4_3C8238 *)v = *(V4_3C8238 *)(m + 0xE0);
        } else {
            func_003886E8(v, m + 0xE0, -1.0f);
        }
        t = func_0037E208(200, 400);
        *(s32 *)(v + 0x14) = 0;
        *(s32 *)(v + 0x1C) = t;
        *(s32 *)(v + 0x10) = t;
        *(f32 *)(v + 0x18) = func_0037E250(0.68f, 0.72000003f);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (func_00388398(v + 0x10) != 0) {
            func_L01_0044EBF8(m, 1, 0.0f);
            moby_set_state(m, 2, -1);
        }
        if (func_00388398(v + 0x14) != 0) {
            r = (f32)*(s32 *)(v + 0x10) / (f32)*(s32 *)(v + 0x1C);
            if (*(f32 *)(v + 0x18) < r && func_0037E1D8(spinning_wreck_reverse_spark_chance_us) == 0) {
                *(s32 *)(v + 0x14) = spinning_wreck_reverse_spark_interval_us;
                spinning_wreck_throw_sparks_us(m);
            }
            *(f32 *)(m + 0xF4) = func_00389410(*(f32 *)(m + 0xF4) - spinning_wreck_reverse_turn_rate_us * r);
        }
        break;
    }
    m[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C5DF0 */
