#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00638848 (src/levels/shared/L39_00638848.c) */
/* localdecomp:start func_L39_00636000 */
typedef union MpProtectedByteBuffer {
    u8 b[8];
    u32 w[2];
} MpProtectedByteBuffer;

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;

typedef struct MpGroundStateHeroVTable {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} MpGroundStateHeroVTable;

typedef struct MpGroundStatePad {
    u8 pad0[0x1A0];
    s32 w1A0;
} MpGroundStatePad;

extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 pad_buttons_latest_mp(void *);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_set_loop_mp(void *, s32, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void func_003BF640(void *, f32);
extern s32 hero_walk_start_keyframe_mp_us;

/* Probably handles a player's state tick: runs `hero_stick_move_mp`, and depending on pad bits, timers
 * and flags calls its virtual action handlers or starts another action, returning early when it
 * does. */
void hero_ground_state_choose_mp_us(u8 *g) {
    *(s32 *)(g + 0x2450) = 0;
    hero_stick_move_mp(g, 0, 1.0f);
    if (((*(MpGroundStatePad **)(g + 0x2534))->w1A0 & hero_pad_button_for_mp_us(8, *(s32 *)(g + 0x2544))) &&
        !(pad_buttons_latest_mp(*(MpGroundStatePad **)(g + 0x2534)) & 0x10)) {
        (*(MpGroundStateHeroVTable **)(g + 0x14))->f34(g, 4, 0, 0, 1);
        hero_anim_set_mp(g, 0xD, 2, 0, -2.0f);
        hero_anim_set_loop_mp(g, 3, 0x12);
        return;
    }
    if (*(f32 *)(g + 0x2468) > 0.3f && *(s16 *)(g + 0x320) == 0) {
        if (g[0x372] != 0 || g[0x1A09] != 0) {
            (*(MpGroundStateHeroVTable **)(g + 0x14))->f34(g, 2, 1, 0, 1);
            return;
        }
        if ((*(MpGroundStateHeroVTable **)(g + 0x14))->f34(g, 2, 0, 0, 1) != 0) {
            u8 *q = g + 0x19E5;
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
            n = g[0x14AC] >= 6 ? 0xe : 8;
            hero_anim_set_mp(g, 4, hero_walk_start_keyframe_mp_us, 0, n);
            g[0x142E] = 1;
        }
        return;
    }
    if ((*(f32 *)(g + 0x1A8) > 0.050000004f && g[0x14AC] >= 4) || ({
            u8 *q = g + 0x19E4;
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
        if ((*(MpGroundStateHeroVTable **)(g + 0x14))->f34(g, 3, 0, 0, 1) != 0) {
            hero_anim_set_mp(g, 5, 0, 0, -1.0f);
            func_003BF640(g + 0x190, 0.083333336f);
        }
        return;
    }
    if ((g[0x14AC] >= 0xd || (*(s32 *)(g + 0x618) & 2)) && (*(MpGroundStateHeroVTable **)(g + 0x14))->f34(g, 0, 0, 0, 1) != 0 &&
        (*(s32 *)(g + 0x618) & 2)) {
        hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -2.0f);
    }
}
/* localdecomp:end func_L39_00636000 */
