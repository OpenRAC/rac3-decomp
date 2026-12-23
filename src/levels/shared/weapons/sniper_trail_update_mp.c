#include "common.h"

/* declared by functions of L39_00550D48.c, which this file was cut from */
extern s32 func_L39_00551918(u8 *);

/* localdecomp:start func_L39_00551918 */
extern u8 D_L39_003C13E0[];
extern f32 func_0038DAB8(f32, f32);
extern void func_L39_005517C8(u8 *rec, s32 index);
extern s32 func_0038CB00(void *p);

/* Spins every point of the shot's trail by its own rate and scrolls the trail texture, wrapping
   within 4 units. Returns nonzero while the trail's timer has not run out. */
s32 func_L39_00551918(u8 *moby) {
    u8 *shot = *(u8 **)(moby + 0x68);
    u8 *trail = D_L39_003C13E0 + shot[0x3A] * 0x12C0;
    s32 count = *(s16 *)(shot + 0x30);
    s32 i = 0;
    u8 *rec;
    f32 scroll;
    if (count > 0) {
        rec = trail;
        do {
            *(f32 *)(rec + 0x20) = func_0038DAB8(*(f32 *)(rec + 0x20), *(f32 *)(rec + 0x28));
            func_L39_005517C8(trail, i);
            rec += 0x30;
            i++;
        } while (i < count);
    }
    scroll = *(f32 *)(shot + 0x48);
    if (scroll > 7.0f) {
        *(f32 *)(shot + 0x48) = 0.0f;
    } else if (scroll < -7.0f) {
        *(f32 *)(shot + 0x48) = 0.0f;
    }
    scroll = *(f32 *)(shot + 0x48) - 0.07500000298f;
    *(f32 *)(shot + 0x48) = scroll;
    if (scroll <= -4.0f)
        *(f32 *)(shot + 0x48) = scroll + 4.0f;
    return func_0038CB00(shot + 0x32) == 0;
}
/* localdecomp:end func_L39_00551918 */
