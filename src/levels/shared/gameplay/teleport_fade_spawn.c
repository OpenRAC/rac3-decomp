#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003CC9C8 */
typedef int q128_3CC9C8 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    q128_3CC9C8 q10;
    u8 pad20[3];
    u8 b23;
    u8 pad24[0xC];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[0x62];
    s32 w98;
    u8 pad9C[0x54];
    q128_3CC9C8 qF0;
} TeleportFadeTarget;
typedef struct {
    q128_3CC9C8 q0;
    q128_3CC9C8 q10;
    s32 w20;
    s32 w24;
    u16 h28;
    u16 h2A;
    u16 h2C;
    u8 b2E;
    u8 b2F;
    u8 b30;
} TeleportFadeVars;
typedef struct {
    u8 pad0[0x10];
    q128_3CC9C8 q10;
    u8 pad20[0x10];
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[0x34];
    TeleportFadeVars *w68;
    u8 pad6C[0x4C];
    TeleportFadeTarget *wB8;
} TeleportFadeMoby;

extern TeleportFadeMoby *moby_spawn(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_update_bounds(void *);

/* Teleports a moby with a fade, run by a new effect moby (class 0x1B10): turns the target's
   collision off, then fades it out, moves it to pos and rot and fades it in; a hidden target
   only fades in. vanish marks a fade that ends hidden. a4 to a7 are fade frame counts and a8 and
   a9 colors. With no free moby slot the target is moved at once and 0 returned. */
TeleportFadeMoby *teleport_fade_spawn(TeleportFadeTarget *target, q128_3CC9C8 *pos, q128_3CC9C8 *rot, u8 vanish, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) {
    TeleportFadeMoby *effect;
    TeleportFadeVars *vars;
    u16 mode;

    effect = moby_spawn(0x1B10, 0x80);
    if (effect != 0) {
        if (vanish != 0) {
            moby_play_sound(0, 0, effect);
        } else {
            moby_play_sound(1, 0, effect);
        }
        target->w98 = 0;
        target->h34 = (target->h34 & 0xEFFF) | 0x42;
        effect->b30 = 0xFF;
        effect->wB8 = target;
        effect->h32 = 0;
        effect->b31 = 0;
        vars = effect->w68;
        effect->q10 = target->q10;
        vars->b2E = a4;
        vars->b2F = a5;
        vars->h2C = a7;
        vars->w20 = a8;
        vars->w24 = a9;
        if ((u8)vanish != 0) {
            vars->b30 = 1;
        }
        mode = target->h34;
        if (mode & 1) {
            target->b23 = 0;
            target->h34 = mode & 0xFFFE;
            vars->h2A = vars->h2C;
            target->q10 = *pos;
            target->qF0 = *rot;
            vars->h28 = 1;
        } else {
            vars->h2A = a6;
            vars->q0 = *pos;
            vars->q10 = *rot;
            vars->h28 = 0;
        }
        moby_update_bounds(target);
    } else {
        target->q10 = *pos;
        target->qF0 = *rot;
    }
    return effect;
}
/* localdecomp:end func_L01_003CC9C8 */
