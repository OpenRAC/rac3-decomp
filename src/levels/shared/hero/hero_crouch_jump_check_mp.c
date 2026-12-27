#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00638C28 */


extern u8 hero_value_decode_table[];
extern struct MpPlayerSettings mp_player_settings;
extern s32 hero_push_direction_mp(void *);
extern s32 hero_flip_window(void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 pad_pressed_within(s32, s32, void *, void *);

/* Checks for a jump out of the current state and starts it: state 0xB when R1 is held and jump
   and the second button mask are pressed close together, otherwise state 7 for a recent jump
   press once the state is 6 frames old. Returns 1 if a jump started or +0x320 is set, 0
   otherwise or in state 14. */
s32 hero_crouch_jump_check_mp(struct MpHero *ratchet) {
    s32 side;
    s32 flip_window;
    u8 *q;
    CrouchJumpDecodeBuf buf;
    u32 r;
    u32 x;
    u32 y;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*(s16 *)&ratchet->timer_320 != 0) {
        return 1;
    }
    q = &*(u8 *)&ratchet->state;
    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    if ((r ^ 14) == 0) {
        return 0;
    }
    side = hero_push_direction_mp(ratchet);
    flip_window = hero_flip_window(ratchet);
    if (((*(CrouchJumpPadView **)&ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, *(s32 *)&ratchet->player_index)) != 0) {
        if (flip_window > 0) {
            if (mp_player_settings.time[*(s32 *)&ratchet->player_index] != 2 || (u32)(side - 2) >= 2) {
                if (pad_pressed_together(hero_pad_button_for_mp(0x40, *(s32 *)&ratchet->player_index), 0x1F000, flip_window + 4, flip_window, *(CrouchJumpPadView **)&ratchet->pad) != 0) {
                    (*(CrouchJumpHeroVtable **)&ratchet->vtable)->unk_34(ratchet, 0xB, 1, 0, 1);
                    return 1;
                }
            }
        }
    }
    if (*(s32 *)&ratchet->state_timer >= 6) {
        if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)&ratchet->player_index), 7, 0, *(CrouchJumpPadView **)&ratchet->pad) != 0) {
            (*(CrouchJumpHeroVtable **)&ratchet->vtable)->unk_34(ratchet, 7, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00638C28 */
