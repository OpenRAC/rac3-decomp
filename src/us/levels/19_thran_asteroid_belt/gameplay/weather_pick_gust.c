#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"

/* localdecomp:start func_L19_003070B8 */
__asm__(".extern D_L19_001DC574, 4");
__asm__(".extern D_L19_001DC578, 4");
extern f32 weather_gust_min_count_us;
extern f32 weather_gust_max_count_us;
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
} S_307350;
__asm__(".extern D_L19_001E0E00_003070B8, 16");
extern S_307350 D_L19_001E0E00_003070B8;
extern f32 D_L19_001E0E10_003070B8;
extern s32 D_L19_001E0E14_003070B8;
extern f32 rand_range_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_length_us(void *);

/* Sets the global random drift vector and speed values for an effect: two modes pick different
 * range constants, two globals can override them, and the vector is scaled by random x/y
 * components. */
void weather_pick_gust_us(s32 mode) {
    f32 v[2];
    f32 f2;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    f32 f24;
    f32 f25;
    f32 r;

    if (mode == 0) {
        f2 = 5.0f;
        f25 = 10.0f;
        f24 = 2.0f;
        f23 = 8.0f;
        f22 = 4.0f;
    } else {
        f2 = 2.5f;
        f25 = 10.0f;
        f24 = 20.0f;
        f23 = 3.0f;
        f22 = 2.0f;
    }
    if (weather_gust_min_count_us >= 0.0f)
        f22 = weather_gust_min_count_us;
    if (weather_gust_max_count_us >= 0.0f)
        f23 = weather_gust_max_count_us;
    f20 = f2 * 0.0166666675f;
    f21 = -f20;
    D_L19_001E0E00_003070B8.unk_00 = rand_range_us(f21, f20);
    D_L19_001E0E00_003070B8.unk_04 = rand_range_us(f21, f20);
    D_L19_001E0E10_003070B8 = rand_range_us(f24, f25);
    v[0] = f20;
    v[1] = f20;
    r = vec_length_xy_us(&D_L19_001E0E00_003070B8);
    r = r / vec_length_us(v);
    D_L19_001E0E14_003070B8 = (s32)(r * (f23 - f22) + f22);
}
/* localdecomp:end func_L19_003070B8 */
