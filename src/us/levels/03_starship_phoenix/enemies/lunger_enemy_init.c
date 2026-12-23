#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039F960 (src/levels/03_starship_phoenix/L03_0039E470.c) */
#include "vu0.h"
extern void lunger_enemy_init(u8 *);

/* localdecomp:start func_L03_0039E188 */
void lunger_enemy_reset(void *);
void lunger_enemy_activate(void *);
void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);

void lunger_enemy_init(u8 *arg0) {
    u8 *s;
    if (arg0[0x20] == 0) {
        s = *(u8 **)(arg0 + 0x68);
        s[0x80] = 4;
        s[0xB8] = 255;
        s[0x81] = 9;
        s[0xE8] = 5;
        s[0x82] = 9;
        s[0xEB] = 255;
        s[0xE9] = 5;
        *(f32 *)(s + 0xAC) = 0.15f;
        s[0x86] = 255;
        *(f32 *)(s + 0xA0) = 0.5f;
        *(f32 *)(s + 0xA4) = 0.5f;
        *(f32 *)(s + 0x8C) = 0.25f;
        *(f32 *)(s + 0x90) = 0.01666666753590107f;
        *(f32 *)(s + 0x94) = 0.0069444444961845875f;
        *(f32 *)(s + 0x98) = 0.009722222574055195f;
        *(f32 *)(s + 0x9C) = 0.0005555555690079927f;
        *(f32 *)(s + 0x118) = 0.25f;
        s[0x58] = 20;
        *(f32 *)(s + 0x150) = 0.5f;
        s[0x5A] = 14;
        s[0x39] = 0;
        *(f32 *)(s + 0x40) = 1.0f;
        *(f32 *)(s + 0x160) = 1.5707964f;
        *(s32 *)(s + 0x23C) = 0;
        *(f32 *)(s + 0x180) = 0.2443461f;
        *(f32 *)(s + 0x154) = 0.5f;
        *(f32 *)(s + 0x158) = 0.5f;
        *(f32 *)(s + 0x17C) = 0.16333334147930145f;
        *(f32 *)(s + 0x15C) = 0.5f;
        *(f32 *)(s + 0x184) = 0.5f;
        *(void **)(s + 0x254) = lunger_enemy_activate;
        *(void **)(s + 0x258) = lunger_enemy_reset;
        s[0x26D] = 2;
        walker_set_params(arg0, 0.0008333333535119891f, 0.05000000447034836f, 0.0008726646774448454f, 0.05235988274216652f);
        *(s16 *)(s + 0x26A) = -1;
        lunger_enemy_reset(arg0);
        *(s32 *)(s + 0x450) = 0;
    }
}
/* localdecomp:end func_L03_0039E188 */
