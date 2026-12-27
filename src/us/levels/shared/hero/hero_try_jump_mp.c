#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0062AFF0 */


extern struct MpPlayerSettings mp_player_settings_us;
extern u8 hero_value_decode_table_us[];

extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 hero_flip_window_us(void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 hero_held_item_mp(void *);
extern s32 hero_push_direction_mp(void *);

/* Decides whether the hero's state object should start a buffered action: checks a pad press in a
 * time window, the flip window and state flags, and calls its state-change handler with 0xB or,
 * when a2 is 0, with 7; returns 1 if it did, else 0. */
s32 hero_try_jump_mp_us(TryJumpHeroView *s, s32 a1, s32 a2) {
    s32 out;
    s32 window;

    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), a1, &out, s->unk_2534) == 0) {
        return 0;
    }
    window = hero_flip_window_us(s);
    if ((s->unk_2534->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) != 0 && window > 0 &&
        (mp_player_settings_us.time[s->player_index] != 2 || s->lockon_strafe_dir != 3) &&
        pad_pressed_together(hero_pad_button_for_mp_us(0x40, s->player_index), 0x1F000, a1 + window, window,
                          s->unk_2534) != 0) {
        s->vt->fn34(s, 0xB, 1, 0, 1);
        return 1;
    }
    if (s->lockon_strafing != 0 ||
        (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
         hero_held_item_mp(s) != 10)) {
        u8 *q = &s->state;
        u32 dec;
        s32 eq;
        if (*q == 0) {
            dec = 0;
        } else {
            TryJumpDecodeBuf buf;
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
        eq = dec == 0x10;
        if (!eq && 0.9f < s->stick_mag) {
            s32 r = hero_push_direction_mp(s);
            if (r != 2 && !(mp_player_settings_us.time[s->player_index] == 2 && r == 3)) {
                s->vt->fn34(s, 0xB, 1, 0, 1);
                return 1;
            }
        }
    }
    if (a2 != 0) {
        return 0;
    }
    s->vt->fn34(s, 7, 1, 0, 1);
    return 1;
}
/* localdecomp:end func_L39_0062AFF0 */
