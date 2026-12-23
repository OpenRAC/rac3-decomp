#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;

/* localdecomp:start func_L23_00309798 */
extern u8 *moby_spawn(s32, s32);
extern s32 light_add(void *, s32, f32, f32);
extern u8 *charge_shot_hero_moby_slot;
extern u8 D_L23_001D6160;
extern s32 D_L23_001D6164;
extern long D_L23_001D6168;
extern u8 charge_shot_screen_tint;
extern s32 D_L23_001D6174;
extern long D_L23_001D6178;
__asm__(".extern D_L23_001DC5F4, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6164, 16");
__asm__(".extern D_L23_001D6168, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001D6174, 16");
__asm__(".extern D_L23_001D6178, 16");
/* Spawns the single moby of class 0x5F3 (probably a chargeable shot) for owner at pos, with a
   light, and records it in `charge_shot_hero_moby_slot`. Returns the new moby, or 0 if none could be spawned;
   a moby spawned while the slot was already taken is returned uninitialized. */
u8 *charge_shot_spawn(u8 *owner, u128_t *pos) {
    u8 *moby = moby_spawn(0x5F3, 0x80);
    u8 *vars;
    if (moby != 0 && charge_shot_hero_moby_slot == 0) {
        *(u8 **)(moby + 0xB8) = owner;
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(u128_t *)(moby + 0x10) = *pos;
        D_L23_001D6164 = 0xFF;
        D_L23_001D6174 = 0xFFFFFF;
        D_L23_001D6178 = 0x1F00000042L;
        charge_shot_hero_moby_slot = moby;
        D_L23_001D6168 = 0;
        D_L23_001D6160 = 0;
        charge_shot_screen_tint = 0;
        *(s32 *)(vars + 0x10) = 0;
        *(s16 *)(vars + 0x2C) = light_add(pos, 0, 0.0f, 0.0f);
    }
    return moby;
}
/* localdecomp:end func_L23_00309798 */

/* localdecomp:start func_L23_00309888 */
__asm__(".extern D_L23_001DC5F4, 4");

/* Spawns the shot if there is none, storing variant in its pvars, then moves it to pos and marks
   it as still being charged this frame. */
void charge_shot_hold(u8 *owner, V4 pos, s32 variant) {
    u8 *moby;
    u8 *vars;
    if (charge_shot_hero_moby_slot == 0) {
        charge_shot_spawn(owner, (u128_t *)&pos);
        if (charge_shot_hero_moby_slot == 0) {
            return;
        }
        moby = charge_shot_hero_moby_slot;
        vars = *(u8 **)(moby + 0x68);
        if (*(s16 *)(moby + 0xAA) != 0x5F3) {
            return;
        }
        *(s16 *)(vars + 0x40) = variant;
    }
    moby = charge_shot_hero_moby_slot;
    vars = *(u8 **)(moby + 0x68);
    *(V4 *)(moby + 0x10) = pos;
    *(s16 *)(vars + 0x2E) = 1;
}
/* localdecomp:end func_L23_00309888 */
