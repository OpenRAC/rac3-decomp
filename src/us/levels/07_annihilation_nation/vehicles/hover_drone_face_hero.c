#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U-only function (flags of its neighbours: @ps2as) */
/* localdecomp:start func_L07_003E1158 */
typedef struct {
    u8 pad_00[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
} HeroPositionView;

extern HeroPositionView hero_us;
__asm__(".extern D_001A4BE0, 16");
extern void walker_step(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_00388800(void *, void *);

/* Per-step hover and aim update of a moby: bobs its height with a sine of a spinning angle, then
 * turns toward the hero by atan2 (angle_approach) and stores the pitch to the hero in vars at
 * 0x184. */
void hover_drone_face_hero_us(u8 *obj) {
    u8 *sub = *(u8 **)(obj + 0x68);
    u8 *ang = obj + 0xF8;
    f32 r;

    *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) - *(f32 *)(sub + 0x274);
    walker_step(*(f32 *)(obj + 0xF8));
    r = func_00389380(*(f32 *)(sub + 0x270), *(f32 *)(sub + 0x278));
    *(f32 *)(sub + 0x270) = r;
    *(f32 *)(sub + 0x274) = func_00388978(r) * *(f32 *)(sub + 0x27C);
    *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) + *(f32 *)(sub + 0x274);
    r = func_00388A28(hero_us.f80 - *(f32 *)(obj + 0x10), hero_us.f84 - *(f32 *)(obj + 0x14));
    angle_approach(ang, sub + 0xE4, 0, r, 3.1415927f / 1800.0f, 3.1415927f / 1800.0f, 3.1415927f * 0.033333335f);
    r = func_00388800(obj + 0x10, &hero_us.f80);
    *(f32 *)(sub + 0x184) = -func_00388A28(r, hero_us.f88 - *(f32 *)(obj + 0x18));
}
/* localdecomp:end func_L07_003E1158 */
