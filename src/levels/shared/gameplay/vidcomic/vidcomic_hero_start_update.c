#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0031AC60 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern u8 hero[];
extern s32 moby_array;

extern void vidcomic_camera_start(Vec4 *a, Vec4 *b, u8 *moby, f32 f);
extern void hero_set_character_vidcomic(s32 a, s32 b, u8 *moby);
extern void moby_set_state(u8 *moby, s32 a, s32 b);

/* Update function that acts once, in state 0: calls `vidcomic_camera_start` with the up and Y axes and
   a value of 15, starts sound or event 154 (mode 5), records the moby numbered by pvars[0] in
   the hero data at +0x1B00, and moves to state 1. */
void vidcomic_hero_start_update(u8 *moby) {
    Vec4 up_axis;
    Vec4 y_axis;
    s32 *pvars = *(s32 **)(moby + 104);
    u8 *base;
    if (moby[32] != 0) {
        return;
    }
    up_axis.q = 0;
    y_axis.q = 0;
    up_axis.f[2] = 1.0f;
    up_axis.f[3] = 1.0f;
    y_axis.f[1] = 1.0f;
    y_axis.f[3] = 1.0f;
    vidcomic_camera_start(&up_axis, &y_axis, moby, 15.0f);
    hero_set_character_vidcomic(5, 154, moby);
    base = hero;
    *(s32 *)(base + 6912) = moby_array + (pvars[0] << 8);
    *(s32 *)(base + 6916) = 0;
    *(s32 *)(base + 6920) = 0;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L30_0031AC60 */
