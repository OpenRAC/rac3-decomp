#include "common.h"

/* localdecomp:start func_L35_003A2C40 */
extern u8 D_001A4BE0[];
extern f32 D_L35_001DE9CC;
extern s32 D_L35_001DE9E0;
extern s32 D_L35_001DE9C8;
extern s32 D_L35_001DE9E4;
extern void func_L35_003A29A8(u8 *, u8 *, s32, s32, f32, f32);
extern void func_0038CE20(s32, s32, f32);
__asm__(".extern D_L35_001DE9E0, 4");
__asm__(".extern D_L35_001DE9C8, 4");
__asm__(".extern D_L35_001DE9E4, 4");

/* Sprays sparks from a hit breakable block in both directions along an axis of the hero's
   weapon, more weakly when the hit did not come from that weapon. */
void func_L35_003A2C40(u8 *moby, u8 *hit) {
    u8 *hero = D_001A4BE0;
    u8 *weapon = *(u8 **)(hero + 0x25C0);
    u8 *attacker = *(u8 **)(hit + 0x20);
    f32 speed = D_L35_001DE9CC;
    f32 reverse[4];

    if (*(s16 *)(attacker + 0xAA) != *(s16 *)(weapon + 0xAA)) {
        speed = speed * 0.3f;
    }
    func_L35_003A29A8(moby + 0x10, weapon + ((D_L35_001DE9E0 << 4) + 0xC0), D_L35_001DE9C8, D_L35_001DE9E4, speed, 1.0f);
    func_0038CE20((s32)reverse, (s32)(*(u8 **)(hero + 0x25C0) + ((D_L35_001DE9E0 << 4) + 0xC0)), -1.0f);
    func_L35_003A29A8(moby + 0x10, (u8 *)reverse, (s32)((f32)D_L35_001DE9C8 * 0.5f), D_L35_001DE9E4, speed * 0.5f, 0.6f);
}
/* localdecomp:end func_L35_003A2C40 */
