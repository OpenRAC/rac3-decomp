#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003CC9C8 */

typedef struct {
    vu0_q unk_00;
    vu0_q unk_10;
    s32 unk_20;
    s32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u8 unk_2E;
    u8 unk_2F;
    u8 unk_30;
} TeleportFadeVars;

extern struct Moby *moby_spawn(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_update_bounds(void *);

/* Teleports a moby with a fade, run by a new effect moby (class 0x1B10): turns the target's
   collision off, then fades it out, moves it to pos and rot and fades it in; a hidden target
   only fades in. vanish marks a fade that ends hidden. a4 to a7 are fade frame counts and a8 and
   a9 colors. With no free moby slot the target is moved at once and 0 returned. */
struct Moby *teleport_fade_spawn(struct Moby *target, vu0_q *pos, vu0_q *rot, u8 vanish, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) {
    struct Moby *effect;
    TeleportFadeVars *vars;
    u16 mode;

    effect = moby_spawn(0x1B10, 0x80);
    if (effect != 0) {
        if (vanish != 0) {
            moby_play_sound(0, 0, effect);
        } else {
            moby_play_sound(1, 0, effect);
        }
        target->collision = 0;
        target->mode_flags = (target->mode_flags & 0xEFFF) | 0x42;
        effect->update_dist = 0xFF;
        *(struct Moby **)&effect->parent = target;
        *(u16 *)&effect->draw_dist = 0;
        effect->in_view = 0;
        vars = *(TeleportFadeVars **)&effect->pvar;
        *(vu0_q *)&effect->position = *(vu0_q *)&target->position;
        vars->unk_2E = a4;
        vars->unk_2F = a5;
        vars->unk_2C = a7;
        vars->unk_20 = a8;
        vars->unk_24 = a9;
        if (vanish != 0) {
            vars->unk_30 = 1;
        }
        mode = target->mode_flags;
        if (mode & 1) {
            target->opacity = 0;
            target->mode_flags = mode & 0xFFFE;
            vars->unk_2A = vars->unk_2C;
            *(vu0_q *)&target->position = *pos;
            *(vu0_q *)&target->rotation = *rot;
            vars->unk_28 = 1;
        } else {
            vars->unk_2A = a6;
            vars->unk_00 = *pos;
            vars->unk_10 = *rot;
            vars->unk_28 = 0;
        }
        moby_update_bounds(target);
    } else {
        *(vu0_q *)&target->position = *pos;
        *(vu0_q *)&target->rotation = *rot;
    }
    return effect;
}
/* localdecomp:end func_L01_003CC9C8 */
