#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00638C28 */
/* Log: 00638C28 first draft differed only by xori vs compare: written as (Dec ^ 14) == 0 (same idiom as `wrench_sync_anim_mp`). */
typedef union CrouchJumpDecodeBuf {
    u8 b[8];
    u32 w[2];
} CrouchJumpDecodeBuf;

typedef struct CrouchJumpHeroVtable {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} CrouchJumpHeroVtable;

typedef struct CrouchJumpPadView {
    u8 pad0[0x1A0];
    s32 w1A0;
} CrouchJumpPadView;

typedef struct CrouchJumpHeroView {
    u8 pad0[0x14];
    CrouchJumpHeroVtable *vt;
    u8 pad18[0x2F0 - 0x18];
    s32 s2F0;
    u8 pad2F4[0x320 - 0x2F4];
    s16 h320;
    u8 pad322[0x19E4 - 0x322];
    u8 b19E4;
    u8 pad19E5[0x2534 - 0x19E5];
    CrouchJumpPadView *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 s2544;
} CrouchJumpHeroView;

typedef struct CrouchJumpCameraTable {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} CrouchJumpCameraTable;

extern u8 hero_value_decode_table[];
extern CrouchJumpCameraTable mp_player_settings;
extern s32 hero_push_direction_mp(void *);
extern s32 hero_flip_window(void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 pad_pressed_within(s32, s32, void *, void *);

/* Checks for a jump out of the current state and starts it: state 0xB when R1 is held and jump
   and the second button mask are pressed close together, otherwise state 7 for a recent jump
   press once the state is 6 frames old. Returns 1 if a jump started or +0x320 is set, 0
   otherwise or in state 14. */
s32 hero_crouch_jump_check_mp(CrouchJumpHeroView *ratchet) {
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

    if (ratchet->h320 != 0) {
        return 1;
    }
    q = &ratchet->b19E4;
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
    if ((ratchet->p2534->w1A0 & hero_pad_button_for_mp(8, ratchet->s2544)) != 0) {
        if (flip_window > 0) {
            if (mp_player_settings.bA4[ratchet->s2544] != 2 || (u32)(side - 2) >= 2) {
                if (pad_pressed_together(hero_pad_button_for_mp(0x40, ratchet->s2544), 0x1F000, flip_window + 4, flip_window, ratchet->p2534) != 0) {
                    ratchet->vt->f34(ratchet, 0xB, 1, 0, 1);
                    return 1;
                }
            }
        }
    }
    if (ratchet->s2F0 >= 6) {
        if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->s2544), 7, 0, ratchet->p2534) != 0) {
            ratchet->vt->f34(ratchet, 7, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00638C28 */
