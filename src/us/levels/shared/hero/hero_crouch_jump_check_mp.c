#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `hero_crouch_jump_check_mp`. Constants changed from PAL to NTSC-U: 4 -> 5; 6
 * -> 7; 7 -> 9.
 */
/* localdecomp:start func_L39_006363E0 */


extern u8 hero_value_decode_table_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern s32 hero_push_direction_mp(void *);
extern s32 hero_flip_window_us(void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 pad_pressed_within(s32, s32, void *, void *);

/* Checks hero attack options: returns 0 when the state is 14, else tests two button combinations
 * against the hero's pad and, on a match, starts state 0xB or 7 through the vtable and returns 1;
 * else 0. */
s32 hero_crouch_jump_check_mp_us(struct MpHero *s) {
    s32 a;
    s32 b;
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

    if (*(s16 *)&s->timer_320 != 0) {
        return 1;
    }
    q = &*(u8 *)&s->state;
    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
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
    a = hero_push_direction_mp(s);
    b = hero_flip_window_us(s);
    if (((*(CrouchJumpPadView **)&s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, *(s32 *)&s->player_index)) != 0) {
        if (b > 0) {
            if (mp_player_settings_us.time[*(s32 *)&s->player_index] != 2 || (u32)(a - 2) >= 2) {
                if (pad_pressed_together(hero_pad_button_for_mp_us(0x40, *(s32 *)&s->player_index), 0x1F000, b + 5, b, *(CrouchJumpPadView **)&s->pad) != 0) {
                    (*(CrouchJumpHeroVtable **)&s->vtable)->unk_34(s, 0xB, 1, 0, 1);
                    return 1;
                }
            }
        }
    }
    if (*(s32 *)&s->state_timer >= 7) {
        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, *(s32 *)&s->player_index), 9, 0, *(CrouchJumpPadView **)&s->pad) != 0) {
            (*(CrouchJumpHeroVtable **)&s->vtable)->unk_34(s, 7, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006363E0 */
