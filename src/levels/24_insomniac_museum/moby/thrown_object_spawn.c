#include "common.h"

/* localdecomp:start func_L24_0034E250 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);
extern s32 func_L01_00445F40(u8 *, s32);
extern u8 *D_001A71A0[];

/* Spawns a thrown object for the owner with the given velocity, position, rotation, class,
   gravity and damage. Returns the moby, or 0 if none was free. */
u8 *func_L24_0034E250(s32 owner, void *velocity, void *position, void *rotation, s32 moby_class, f32 gravity, f32 damage) {
    u8 *moby = func_003C24B0(0x15AF, 0x80);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        *(long *)(moby + 0x38) = *(long *)(D_001A71A0[0] + 0x38);
        *(u128_t *)(moby + 0x10) = *(u128_t *)position;
        *(u128_t *)(moby + 0xF0) = *(u128_t *)rotation;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(s32 *)(pvars + 0x10) = owner;
        *(f32 *)(pvars + 0xC) = gravity;
        *(f32 *)(pvars + 0x14) = damage;
        *(f32 *)(pvars + 0x20) = 0.15f;
        *(s32 *)(pvars + 0x2C) = 0x10001;
        *(s32 *)(pvars + 0x24) = 0;
        func_003C7C38(moby);
    }
    func_L01_00445F40(moby, moby_class);
    func_003C7C38(moby);
    *(s32 *)(moby + 0x98) = 0;
    return moby;
}
/* localdecomp:end func_L24_0034E250 */

/* localdecomp:start func_L24_0034E370 */
typedef struct { s32 a, b; } P8_34E370;
typedef struct { u8 pad[0x19E0]; u8 *vehicle; u8 pad2[8]; f32 health; f32 max_health; } S_34E370;
extern S_34E370 D_001A4BE0;
__asm__(".extern D_L24_001DD4E8, 4");
__asm__(".extern D_L24_001DD4EC, 4");
__asm__(".extern D_L24_001DD4F0, 4");
__asm__(".extern D_L24_001DD4F4, 4");
__asm__(".extern D_L24_001DD4F8, 4");
__asm__(".extern D_L24_001DD4FC, 4");
extern f32 D_L24_001DD4E8;
extern f32 D_L24_001DD4EC;
extern f32 D_L24_001DD4F0;
extern f32 D_L24_001DD4F4;
extern s32 D_L24_001DD4F8;
extern s32 D_L24_001DD4FC;
extern P8_34E370 D_L24_001DD500[];
extern s32 D_L24_001E06A0;
extern f32 D_L24_001E06A4;
extern s32 D_001D4BC4;
extern s32 func_L24_0041CE48(s32, s32, s32);
extern s32 func_L24_00402798(void);
extern void func_L24_00402808(void);
extern int func_L24_004027C8(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038C310(s32, s32, s32, s32, s32, void *);

/* Scales a vertical screen measure by D_L24_001E06A4 and rounds it, adding the offset o when
   D_L24_001E06A0 is 1 (probably the video mode). */
static inline s32 sy_34E370(f32 value, f32 offset) {
    return (s32)(value * D_L24_001E06A4 + 0.5f + (D_L24_001E06A0 == 1 ? offset : 0.0f));
}

/* HUD callback drawing the health bar of the vehicle the hero is riding; the shown value eases
   toward the real one. Removes itself and returns 0 when there is no vehicle, else returns 1. */
s32 func_L24_0034E370(void) {
    S_34E370 *hero = &D_001A4BE0;
    u8 *pvars;
    f32 step;
    f32 fraction;
    s32 empty_color;
    s32 full_color;

    if (hero->vehicle == 0) {
        func_L24_0041CE48(0, 0, 1);
        return 0;
    }
    pvars = *(u8 **)(hero->vehicle + 0x68);
    func_L24_00402798();
    func_L24_00402808();
    step = (hero->health - *(f32 *)(pvars + 0x16C)) * 0.2f;
    if (__builtin_fabsf(step) > 1.0f) {
        step = step / __builtin_fabsf(step);
    }
    empty_color = D_L24_001DD4F8;
    full_color = D_L24_001DD4FC;
    *(f32 *)(pvars + 0x16C) += step;
    fraction = *(f32 *)(pvars + 0x16C) / hero->max_health;
    {
    P8_34E370 col;
    P8_34E370 c0 = { empty_color, full_color };
    col = c0;
    c0 = D_L24_001DD500[0];
    col.b = func_0038DBD8(empty_color, full_color, fraction);
    func_0038C310((s32)D_L24_001DD4E8, D_001D4BC4 - sy_34E370(D_L24_001DD4EC, -4.0f),
                  (s32)(D_L24_001DD4E8 + D_L24_001DD4F0),
                  D_001D4BC4 - sy_34E370(D_L24_001DD4EC, -4.0f) + sy_34E370(D_L24_001DD4F4, 0.0f),
                  0xFFFFF1, &c0);
    func_0038C310((s32)D_L24_001DD4E8, D_001D4BC4 - sy_34E370(D_L24_001DD4EC, -4.0f),
                  (s32)(D_L24_001DD4E8 + D_L24_001DD4F0 * fraction),
                  D_001D4BC4 - sy_34E370(D_L24_001DD4EC, -4.0f) + sy_34E370(D_L24_001DD4F4, 0.0f),
                  0xFFFFF1, &col);
    }
    func_L24_004027C8();
    return 1;
}
/* localdecomp:end func_L24_0034E370 */

/* localdecomp:start func_L24_0034E6B0 */
extern void func_L01_004C70A8(char *, char *, unsigned int *, float, int);
/* Draw callback of the hover vehicle: draws the green landing marker while a landing point for
   its lobbed shot is known. */
void func_L24_0034E6B0(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    unsigned int color;
    if (((unsigned char *)pvars)[0x1A4] != 0) {
        color = 0x80008000;
        func_L01_004C70A8(pvars + 0x170, pvars + 0x180, &color, 1.0f, 1);
    }
}
/* localdecomp:end func_L24_0034E6B0 */
