#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039D038 (src/levels/03_starship_phoenix/L03_0039C888.c) */
extern void phoenix_follower_init_us();
extern void phoenix_follower_idle_start_us();

/* localdecomp:start func_L03_0039B908 */
extern f32 func_0037E250(f32, f32);
extern void phoenix_follower_path_start_us(u8 *, u8 *);
extern void phoenix_follower_idle_start_us(void *, void *);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern u8 story_flag_08_us[];
extern u8 *hero_moby[];

/* On first call (byte 0x20 is 0) fills the moby's vars with tuning floats and a random 300 to 600
 * value, then runs `phoenix_follower_path_start_us` or sets up with `nav_goal_set_moby` and `phoenix_follower_idle_start_us`
 * depending on a global flag. */
void phoenix_follower_init_us(u8 *a0) {
    u8 *p;
    f32 r;
    if (a0[0x20] == 0) {
        p = *(u8 **)(a0 + 0x68);
        r = func_0037E250(300.0f, 600.0f);
        *(f32 *)(p + 0x30) = 1.0f;
        *(f32 *)(p + 0x38) = 1.0f;
        *(f32 *)(p + 0x50) = 0.00698131742f;
        *(f32 *)(p + 0x34) = 0.2f;
        *(f32 *)(p + 0x3C) = 1.0f;
        *(f32 *)(p + 0x40) = 1.4835298f;
        *(s32 *)(p + 0x340) = (s32)r;
        *(f32 *)(p + 0x60) = 0.34906584f;
        *(f32 *)(p + 0x5C) = 0.00272222236f;
        *(f32 *)(p + 0x64) = 0.01f;
        *(f32 *)(p + 0x4C) = 0.418879062f;
        *(f32 *)(p + 0x54) = 0.00698131742f;
        if (story_flag_08_us[0] != 0) {
            phoenix_follower_path_start_us(a0, p);
        } else {
            a0[0x30] = 0xFF;
            nav_goal_set_moby(a0, hero_moby[0], p + 0x120);
            phoenix_follower_idle_start_us(a0, p);
        }
    }
}
/* localdecomp:end func_L03_0039B908 */
