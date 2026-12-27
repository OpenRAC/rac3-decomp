#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_0062D7C8 */


extern struct MpPlayerSettings mp_player_settings;
extern u8 hero_value_decode_table[];

extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 hero_flip_window(void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 hero_held_item_mp(void *);
extern s32 hero_push_direction_mp(void *);

/* Starts a jump if the jump button was pressed within the last window ticks: a flip jump (state
   0xB) with R1, or when strafing and pushing sideways or back, otherwise the normal jump (state
   7). Returns 1 if the state changed; with flip_only set it never does the normal jump. */
s32 hero_try_jump_mp(TryJumpHeroView *ratchet, s32 press_frames, s32 flip_only) {
    s32 pressed_at;
    s32 flip_window;

    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), press_frames, &pressed_at, ratchet->unk_2534) == 0) {
        return 0;
    }
    flip_window = hero_flip_window(ratchet);
    if ((ratchet->unk_2534->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) != 0 && flip_window > 0 &&
        (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->lockon_strafe_dir != 3) &&
        pad_pressed_together(hero_pad_button_for_mp(0x40, ratchet->player_index), 0x1F000, press_frames + flip_window, flip_window,
                          ratchet->unk_2534) != 0) {
        ratchet->vt->fn34(ratchet, 0xB, 1, 0, 1);
        return 1;
    }
    if (ratchet->lockon_strafing != 0 ||
        (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
         hero_held_item_mp(ratchet) != 10)) {
        u8 *handle = &ratchet->state;
        u32 value;
        s32 is_state_10;
        if (*handle == 0) {
            value = 0;
        } else {
            TryJumpDecodeBuf buf;
            u32 a;
            u32 b;
            s32 slot;
            s32 rotation;
            s32 column;
            s32 i;
            u8 *out_byte;

            slot = *handle;
            rotation = ((u32)handle - slot) & 7;
            column = slot + 1;
            out_byte = buf.b;
            for (i = 0; i < 40; i += 5) {
                *out_byte++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)handle;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            value = b;
        }
        is_state_10 = value == 0x10;
        if (!is_state_10 && 0.9f < ratchet->stick_mag) {
            s32 direction = hero_push_direction_mp(ratchet);
            if (direction != 2 && !(mp_player_settings.time[ratchet->player_index] == 2 && direction == 3)) {
                ratchet->vt->fn34(ratchet, 0xB, 1, 0, 1);
                return 1;
            }
        }
    }
    if (flip_only != 0) {
        return 0;
    }
    ratchet->vt->fn34(ratchet, 7, 1, 0, 1);
    return 1;
}
/* localdecomp:end func_L39_0062D7C8 */
