#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00636000 */

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;


extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 pad_buttons_latest_mp(void *);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_set_loop_mp(void *, s32, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void vec_clamp_length_us(void *, f32);
extern s32 hero_walk_start_keyframe_mp_us;

/* Probably handles a player's state tick: runs `hero_stick_move_mp`, and depending on pad bits, timers
 * and flags calls its virtual action handlers or starts another action, returning early when it
 * does. */
void hero_ground_state_choose_mp_us(struct MpHero *g) {
    g->camera_request = 0;
    hero_stick_move_mp(g, 0, 1.0f);
    if ((((MpGroundStatePad *)g->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, g->player_index)) &&
        !(pad_buttons_latest_mp(g->pad) & 0x10)) {
        ((MpGroundStateHeroVTable *)g->vtable)->unk_34(g, 4, 0, 0, 1);
        hero_anim_set_mp(g, 0xD, 2, 0, -2.0f);
        hero_anim_set_loop_mp(g, 3, 0x12);
        return;
    }
    if (g->stick_mag > 0.3f && g->timer_320 == 0) {
        if (g->on_ice_ground != 0 || g->firing_held != 0) {
            ((MpGroundStateHeroVTable *)g->vtable)->unk_34(g, 2, 1, 0, 1);
            return;
        }
        if (((MpGroundStateHeroVTable *)g->vtable)->unk_34(g, 2, 0, 0, 1) != 0) {
            u8 *q = g->substate;
            u8 *hk = q;
            s32 n;
            MpProtectedByteBuffer buf;
            u32 key;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            if (*q == 0) {
                *q = ++hero_value_decode_table_us[0];
            } else {
                s32 t = *q;
                *q = hero_value_spare_handle_us[0];
                hero_value_spare_handle_us[0] = t;
            }
            key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
            k = ((u32)q - *q) & 7;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = 1 ^ key;
            m = *q + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
            }
            n = g->landed_frames >= 6 ? 0xe : 8;
            hero_anim_set_mp(g, 4, hero_walk_start_keyframe_mp_us, 0, n);
            g->run_start_blending = 1;
        }
        return;
    }
    if ((g->unk_1A8 > 0.050000004f && g->landed_frames >= 4) || ({
            u8 *q = &g->state;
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
                    *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                r = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = r;
            }
            r == 0x10;
        })) {
        if (((MpGroundStateHeroVTable *)g->vtable)->unk_34(g, 3, 0, 0, 1) != 0) {
            hero_anim_set_mp(g, 5, 0, 0, -1.0f);
            vec_clamp_length_us(&g->momentum, 0.083333336f);
        }
        return;
    }
    if ((g->landed_frames >= 0xd || (g->anim_flags & 2)) && ((MpGroundStateHeroVTable *)g->vtable)->unk_34(g, 0, 0, 0, 1) != 0 &&
        (g->anim_flags & 2)) {
        hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -2.0f);
    }
}
/* localdecomp:end func_L39_00636000 */
