#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00638848 */

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;


extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 pad_buttons_latest_mp(void *);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_set_loop_mp(void *, s32, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void vec_clamp_length(void *, f32);
extern s32 hero_walk_start_keyframe_mp;

/* Picks the multiplayer hero's next ground state from the pad and his motion: R1 (state 4), a
   stick push (state 2, rewriting the protected byte +0x19E5 and starting its animation), sliding
   to a halt (state 3), or back to idle (state 0). */
void hero_ground_state_choose_mp(struct MpHero *ratchet) {
    ratchet->camera_request = 0;
    hero_stick_move_mp(ratchet, 0, 1.0f);
    if ((((MpGroundStatePad *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
        !(pad_buttons_latest_mp(ratchet->pad) & 0x10)) {
        ((MpGroundStateHeroVTable *)ratchet->vtable)->unk_34(ratchet, 4, 0, 0, 1);
        hero_anim_set_mp(ratchet, 0xD, 2, 0, -2.0f);
        hero_anim_set_loop_mp(ratchet, 3, 0x12);
        return;
    }
    if (ratchet->stick_mag > 0.3f && ratchet->timer_320 == 0) {
        if (ratchet->on_ice_ground != 0 || ratchet->firing_held != 0) {
            ((MpGroundStateHeroVTable *)ratchet->vtable)->unk_34(ratchet, 2, 1, 0, 1);
            return;
        }
        if (((MpGroundStateHeroVTable *)ratchet->vtable)->unk_34(ratchet, 2, 0, 0, 1) != 0) {
            u8 *q = ratchet->substate;
            u8 *hk = q;
            s32 n;
            MpProtectedByteBuffer buf;
            u32 key;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            if (*q == 0) {
                *q = ++hero_value_decode_table[0];
            } else {
                s32 t = *q;
                *q = hero_value_spare_handle[0];
                hero_value_spare_handle[0] = t;
            }
            key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
            k = ((u32)q - *q) & 7;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = 1 ^ key;
            m = *q + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
            }
            n = ratchet->landed_frames >= 5 ? 0xC : 7;
            hero_anim_set_mp(ratchet, 4, hero_walk_start_keyframe_mp, 0, n);
            ratchet->run_start_blending = 1;
        }
        return;
    }
    if ((ratchet->unk_1A8 > 0.060000002f && ratchet->landed_frames >= 3) || ({
            u8 *q = &ratchet->state;
            u32 r;

            if (*q == 0) {
                r = 0;
            } else {
                MpProtectedByteBuffer buf;
                u32 a;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;

                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                r = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = r;
            }
            r == 0x10;
        })) {
        if (((MpGroundStateHeroVTable *)ratchet->vtable)->unk_34(ratchet, 3, 0, 0, 1) != 0) {
            hero_anim_set_mp(ratchet, 5, 0, 0, -1.0f);
            vec_clamp_length(&ratchet->momentum, 0.10000001f);
        }
        return;
    }
    if ((ratchet->landed_frames >= 0xB || (ratchet->anim_flags & 2)) && ((MpGroundStateHeroVTable *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1) != 0 &&
        (ratchet->anim_flags & 2)) {
        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
    }
}
/* localdecomp:end func_L39_00638848 */
